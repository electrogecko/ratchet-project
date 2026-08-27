/* Moby attitude limit evaluation and turn animation (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void mobyAttitudeRefreshGroundContact_Metropolis(Moby *m, void *ctl, float t);
extern void mobyAttitudeLoadCachedMobyPosition_Metropolis(Moby *m, void *ctl);
extern int mobyAttitudeCheckPathToIndexedTarget_Metropolis(Moby *m);
extern int mobyAttitudeShouldEmitLimitEffect_Metropolis(Moby *m, void *ctl);
extern void *mobyGetLinkedStateObjectValue_Metropolis(Moby *m);
extern void mobyAnimBlendToSequence_Metropolis(Moby *m, int sequence, int frame,
                                               int durationFrames);
extern void mobyColorPulseQueuePushDefault_Metropolis(Moby *m, int a, int b,
                                                      const float *pos, float scale);
extern float vaFastArcTan_Metropolis(float dy, float dx);
extern float vecLength3_Metropolis(const float *v);
extern float vecDistance_Metropolis(const float *a, const float *b);
extern float vecDistance3_Metropolis(const float *a, const float *b);

/* The attitude controller. Offsets used here, on top of those
 * `mobyAttitudeUpdateController` already documents (+0x94, +0x98, +0x9c, +0xbc):
 *
 *   +0x08 f  how far below the reference height counts as fallen
 *   +0x0c f  how far above counts as risen
 *   +0x10 f  pitch limit, radians
 *   +0x28 f  fallback divisor for the animation speed
 *   +0x34 f  proximity threshold
 *   +0x38 w  configuration flags
 *   +0x50 v  the controller's direction vector, x/y/z at +0x50/+0x54/+0x58
 *   +0x90 f  reference (ground) height
 *   +0x94 w  result flags, the function's whole product
 *   +0x9c w  state bits: 0 = path check pending, 1 = turning
 *   +0xa8 f  snap tolerance
 *   +0xb0 f  animation speed numerator
 *   +0xb4 f  signed turn amount
 *   +0xc0 h  consecutive grounded frames
 *   +0xc2 h  consecutive airborne frames
 *   +0xcc f  distance from the moby to the caller's point
 *   +0xd0 f  animation speed divisor; 0 means use +0x28
 *   +0xd4 f  animation speed clamp, used at both ends
 *   +0xd8 w  bit index into the linked object's mask, -1 = no test
 *   +0xe6 b  sequence for a positive turn      +0xe7 b  for a negative turn
 *   +0xe8 b  base sequence A                   +0xe9 b  base sequence B
 *   +0xea b  sequence to return to, 0xFF = none
 */
#define CTL_FALL_MARGIN 0x08
#define CTL_RISE_MARGIN 0x0C
#define CTL_PITCH_LIMIT 0x10
#define CTL_SPEED_ALT   0x28
#define CTL_NEAR_DIST   0x34
#define CTL_CONFIG      0x38
#define CTL_DIR         0x50
#define CTL_DIR_Z       0x58
#define CTL_GROUND_Z    0x90
#define CTL_RESULT      0x94
#define CTL_STATE       0x9C
#define CTL_SNAP_TOL    0xA8
#define CTL_SPEED_NUM   0xB0
#define CTL_TURN        0xB4
#define CTL_GROUNDED    0xC0
#define CTL_AIRBORNE    0xC2
#define CTL_DISTANCE    0xCC
#define CTL_SPEED_DIV   0xD0
#define CTL_SPEED_CLAMP 0xD4
#define CTL_LINK_BIT    0xD8
#define CTL_SEQ_TURN_P  0xE6
#define CTL_SEQ_TURN_N  0xE7
#define CTL_SEQ_BASE_A  0xE8
#define CTL_SEQ_BASE_B  0xE9
#define CTL_SEQ_RETURN  0xEA

/* Configuration bits in +0x38. Bit 8 belongs to the caller. */
#define CFG_NO_RISE_TEST  0x001
#define CFG_TURN_ANIM     0x040
#define CFG_ANIM_SPEED    0x080
#define CFG_LIMIT_EFFECT  0x200
#define CFG_DIST_2D       0x400

/* Result bits written into +0x94. */
#define RESULT_RISEN      0x001
#define RESULT_FALLEN     0x002
#define RESULT_PITCHED    0x004
#define RESULT_NEAR       0x080
#define RESULT_PATH_BLOCK 0x100
#define RESULT_LINK_BIT   0x200

#define STATE_PATH_PENDING 0x1
#define STATE_TURNING      0x2

#define AIRBORNE_RISE_WINDOW 5
#define TURN_BLEND_FRAMES    10

/* mobyAttitudeEvaluateLimitsAndAnimation  265 instructions
 * contract : (Moby *m, void *ctl, const float *point) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks     : none
 *
 * The attitude pipeline's fourth stage, and the one that decides things: it turns
 * the geometry the earlier stages computed into the result bits at `+0x94`, keeps
 * the grounded/airborne run counters, and drives the moby's animation speed and
 * turn sequences.
 *
 * ## Ground contact is refreshed twice, and the second time is the point
 *
 * The function opens with `mobyAttitudeRefreshGroundContact(m, ctl, 0)` and, if any
 * limit tripped, calls it again after re-loading the cached position. So a moby that
 * has been pushed outside its limits gets its ground contact recomputed against the
 * corrected position within the same call, rather than being one frame stale. The
 * caller already refreshes contact on the stale path; this is a different refresh
 * for a different reason.
 *
 * ## The three limit tests, and the one that is time-gated
 *
 * All three use the moby's `+0x18` (its Z, the up axis here) against the reference
 * height at `+0x90`:
 *
 *   - below `ground - 0x08` sets `RESULT_FALLEN`, unconditionally
 *   - above `ground + 0x0c` sets `RESULT_RISEN`, but only when config bit 0 is
 *     clear **and** the airborne counter is under 5
 *   - pitch above `+0x10` sets `RESULT_PITCHED`, only while the grounded counter is
 *     non-zero
 *
 * The airborne window is the interesting one: after five consecutive frames off the
 * ground the "risen" bit stops being reported. So the bit means *just left the
 * ground*, not *is in the air* -- a distinction nothing in the field name carries,
 * and one that a reconstruction dropping the counter test would silently invert for
 * long falls.
 *
 * ## The pitch is a 2D-over-1D arctangent
 *
 * `vaFastArcTan(dir.z, vecLength3(dir))`. Despite its name `vecLength3` sums only
 * **two** of the three squares it computes -- `vmul.xyz` then `vaddy.x`, so
 * `sqrt(x*x + y*y)` -- making it a horizontal length. That is what makes the ratio a
 * pitch rather than a meaningless z-over-magnitude. Worth knowing before reusing the
 * name anywhere: it is wrong about its own arity.
 *
 * ## The linked-object test shifts by an unvalidated index
 *
 * `+0xd8` is checked against -1 and nothing else, then used directly as a shift
 * count on the object's 16-bit mask at `+0x4a`. MIPS `srav` masks the count to five
 * bits, so an index of 32 reads bit 0 and an index of 17 reads a bit that does not
 * exist in a halfword. Reproduced as written; the values in `+0xd8` are not checked
 * here, so this is a note rather than a hazard.
 *
 * ## The two run counters reset each other
 *
 * On the ground the airborne counter is zeroed and the grounded one incremented; off
 * the ground the reverse. Neither saturates, so both wrap at 65536 frames -- about
 * eighteen minutes at 60 Hz. Only `< 5` and `!= 0` are ever tested, so the wrap is
 * harmless, and it is the reason no saturation was written.
 *
 * ## The speed clamp uses one field at both ends
 *
 * `speed = +0xb0 / (+0xd0 ? +0xd0 : +0x28)`, then clamped **above** by `+0xd4` and
 * **below** by `1 / +0xd4`. One number bounds the ratio symmetrically in log space,
 * which is why there is no second field. Written into the moby's `+0x48` -- the
 * animation weight `mobyAnimTickMain` multiplies its rate by.
 *
 * Both the speed and the turn animation are gated on the moby currently playing one
 * of the two base sequences at `+0xe8`/`+0xe9`. A moby that has been blended onto
 * something else is left alone entirely.
 *
 * ## Starting and ending a turn are the same block, read in opposite directions
 *
 * Turning: remember the current sequence in `+0xea`, then blend to `+0xe6` or
 * `+0xe7` by the sign of `+0xb4`. Not turning: if the moby is on one of those two
 * turn sequences, blend back to `+0xea` unless it is 0xFF.
 *
 * `+0xea` is written in the delay slot of the sign test, so it is stored on **both**
 * sides of that branch -- the remembered sequence is captured regardless of turn
 * direction. Placing it inside either arm would lose it for the other.
 *
 * Note the third path: when a turn is requested but the moby is on neither base
 * sequence, control jumps past the restore block entirely rather than falling into
 * it. So a moby in the wrong sequence neither starts nor ends a turn, which is what
 * keeps `+0xea` from being clobbered mid-transition.
 */
void mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(Moby *m, void *ctl,
                                                       const float *point)
{
    unsigned char *p = (unsigned char *)m;
    unsigned char *c = (unsigned char *)ctl;
    const float *pos = (const float *)(p + 0x10);
    int changed = 0;

    mobyAttitudeRefreshGroundContact_Metropolis(m, c, 0.0f);

    if (*(float *)(p + 0x18)
        < *(float *)(c + CTL_GROUND_Z) - *(float *)(c + CTL_FALL_MARGIN)) {
        *(int *)(c + CTL_RESULT) |= RESULT_FALLEN;
        changed = 1;
    }

    if (!(c[CTL_CONFIG] & CFG_NO_RISE_TEST)
        && *(short *)(c + CTL_AIRBORNE) < AIRBORNE_RISE_WINDOW
        && *(float *)(c + CTL_GROUND_Z) + *(float *)(c + CTL_RISE_MARGIN)
               < *(float *)(p + 0x18)) {
        *(int *)(c + CTL_RESULT) |= RESULT_RISEN;
        changed = 1;
    }

    if (*(short *)(c + CTL_GROUNDED) != 0) {
        float pitch = vaFastArcTan_Metropolis(
            *(float *)(c + CTL_DIR_Z), vecLength3_Metropolis((const float *)(c + CTL_DIR)));

        if (*(float *)(c + CTL_PITCH_LIMIT) < pitch) {
            *(int *)(c + CTL_RESULT) |= RESULT_PITCHED;
            changed = 1;
        }
    }

    if (*(int *)(c + CTL_LINK_BIT) != -1 && *(short *)(c + CTL_GROUNDED) != 0) {
        unsigned char *obj =
            (unsigned char *)mobyGetLinkedStateObjectValue_Metropolis(m);

        if (obj != 0 && obj[0x49] != 0 && *(unsigned short *)(obj + 0x4A) != 0
            && ((*(unsigned short *)(obj + 0x4A) >> *(int *)(c + CTL_LINK_BIT)) & 1)) {
            *(int *)(c + CTL_RESULT) |= RESULT_LINK_BIT;
            changed = 1;
        }
    }

    if (changed) {
        mobyAttitudeLoadCachedMobyPosition_Metropolis(m, c);
        mobyAttitudeRefreshGroundContact_Metropolis(m, c, 0.0f);
    }

    if (*(float *)(p + 0x18) <= *(float *)(c + CTL_GROUND_Z)) {
        if (*(float *)(c + CTL_GROUND_Z)
            <= *(float *)(p + 0x18) - *(float *)(c + CTL_SNAP_TOL)) {
            *(float *)(p + 0x18) = *(float *)(c + CTL_GROUND_Z);
        }
        *(unsigned short *)(c + CTL_AIRBORNE) = 0;
        *(unsigned short *)(c + CTL_GROUNDED) += 1;
    } else {
        *(unsigned short *)(c + CTL_GROUNDED) = 0;
        *(unsigned short *)(c + CTL_AIRBORNE) += 1;
    }

    *(float *)(c + CTL_DISTANCE) =
        (*(unsigned int *)(c + CTL_CONFIG) & CFG_DIST_2D)
            ? vecDistance_Metropolis(pos, point)
            : vecDistance3_Metropolis(pos, point);

    if (*(float *)(c + CTL_DISTANCE) <= *(float *)(c + CTL_NEAR_DIST)) {
        *(int *)(c + CTL_RESULT) |= RESULT_NEAR;
    }

    if (*(int *)(c + CTL_STATE) & STATE_PATH_PENDING) {
        if (mobyAttitudeCheckPathToIndexedTarget_Metropolis(m) != 0) {
            *(int *)(c + CTL_STATE) &= ~STATE_PATH_PENDING;
        } else {
            *(int *)(c + CTL_RESULT) |= RESULT_PATH_BLOCK;
        }
    }

    if ((*(unsigned int *)(c + CTL_CONFIG) & CFG_ANIM_SPEED)
        && (p[0x43] == c[CTL_SEQ_BASE_A] || p[0x43] == c[CTL_SEQ_BASE_B])) {
        float divisor = *(float *)(c + CTL_SPEED_DIV);
        float speed;

        if (divisor == 0.0f) {
            divisor = *(float *)(c + CTL_SPEED_ALT);
        }
        speed = *(float *)(c + CTL_SPEED_NUM) / divisor;
        *(float *)(p + 0x48) = speed;

        if (*(float *)(c + CTL_SPEED_CLAMP) < speed) {
            *(float *)(p + 0x48) = *(float *)(c + CTL_SPEED_CLAMP);
        } else if (speed < 1.0f / *(float *)(c + CTL_SPEED_CLAMP)) {
            *(float *)(p + 0x48) = 1.0f / *(float *)(c + CTL_SPEED_CLAMP);
        }
    }

    if (*(unsigned int *)(c + CTL_CONFIG) & CFG_TURN_ANIM) {
        if ((*(int *)(c + CTL_STATE) & STATE_TURNING)
            && *(float *)(c + CTL_TURN) != 0.0f) {
            if (p[0x43] == c[CTL_SEQ_BASE_A] || p[0x43] == c[CTL_SEQ_BASE_B]) {
                /* stored on both sides of the sign test, in its delay slot */
                c[CTL_SEQ_RETURN] = p[0x43];
                mobyAnimBlendToSequence_Metropolis(
                    m,
                    (0.0f < *(float *)(c + CTL_TURN)) ? c[CTL_SEQ_TURN_P]
                                                      : c[CTL_SEQ_TURN_N],
                    0, TURN_BLEND_FRAMES);
            }
            /* neither base sequence: fall through to the end, not to the restore */
        } else if (p[0x43] == c[CTL_SEQ_TURN_P] || p[0x43] == c[CTL_SEQ_TURN_N]) {
            if (c[CTL_SEQ_RETURN] != 0xFF) {
                mobyAnimBlendToSequence_Metropolis(m, c[CTL_SEQ_RETURN], 0,
                                                   TURN_BLEND_FRAMES);
            }
        }
    }

    if ((*(unsigned int *)(c + CTL_CONFIG) & CFG_LIMIT_EFFECT)
        && mobyAttitudeShouldEmitLimitEffect_Metropolis(m, c) != 0) {
        mobyColorPulseQueuePushDefault_Metropolis(m, 0, 0x10000, pos, 255.0f);
    }
}
