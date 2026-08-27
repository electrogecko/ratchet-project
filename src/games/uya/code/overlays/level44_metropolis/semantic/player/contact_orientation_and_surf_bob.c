/* Movement-contact orientation spring and surf bob (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void springAngleToTarget_Metropolis(float *cur, float *vel, int mode,
                                           float target, float snap, float rate,
                                           float step);
extern void playerApplyEulerDeltaToBodyRotation_Metropolis(unsigned char *p,
                                                           float yaw, float pitch,
                                                           float roll);
extern void playerAlignTransformToMovementContactFrame_Metropolis(unsigned char *p);
extern void dampFloatTowardTarget_Metropolis(float *cur, float target,
                                             float rate);
extern void dampFloatTowardTargetWithSnap_Metropolis(float *cur, float *vel,
                                                     float target, float snap,
                                                     float rate, float step);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */

#define P_POS_Y         0x00A8
#define P_TILT          0x00B0   /* p + 176, quadword */
#define P_TILT_VEL      0x00C0   /* p + 192, two floats */
#define P_BOB_TARGET    0x02C0
#define P_STATE_TIMER   0x02F0
#define P_STANCE_BLOCK  0x033E
#define P_SURF_POS      0x13E0
#define P_SURF_VEL      0x13E4
#define P_BOB_POS       0x13EC
#define P_BOB_VEL       0x13F0
#define P_SPACE_MODE    0x1A06
#define P_MARKER_A      0x19E4
#define P_MARKER_B      0x19E6
#define P_MARKER_D      0x1A08
#define P_MARKER_F      0x1A0B   /* new -- store A, stride 255, step 5 */

static unsigned int decodeA5(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

/* playerUpdateMovementContactOrientation  289 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Springs the body tilt back toward level while standing on a contact surface -- or,
 * in the non-world movement spaces, hands off to the alignment routine instead.
 *
 * ## The mode is forced to 1 by a halfword, through `movn`
 *
 * `mode = +0x1a06; if (+0x33e != 0) mode = 1`. So the stance-block halfword *overrides*
 * the movement space rather than gating it, and it can only force mode 1 -- never 0 or
 * 2. One `movn` in a delay-slot-free position, easy to read as an unrelated load.
 *
 * ## Modes are dispatched by two bounds and a fall-through
 *
 * `mode < 0` returns; `mode >= 3` returns; `mode == 0` runs the seven-decode gauntlet;
 * 1 and 2 jump straight to `playerAlignTransformToMovementContactFrame`. So the tail
 * call is the *common* case and the spring is the exception.
 *
 * ## Seven state rejections, six on one field and one on the other
 *
 * `+0x19e4` against 0x24, 0x25, 0x76, 0x30, 0x2c, 0x2b, and `+0x19e6` against 0x11 --
 * inserted third, between 0x25 and 0x76. Two hundred and eighty of the function's
 * instructions; the spring itself is twenty.
 *
 * ## `ori $4, $sp, 4` is used as an add
 *
 * The second spring's first argument is `$sp + 4`, materialised with `ori` rather than
 * `addiu` because the compiler knows `$sp` is 16-aligned and bit 2 is clear. A
 * reconstruction writing `&scratch[1]` produces `addiu` and misses by one instruction
 * encoding.
 *
 * ## The two springs share every constant and differ only in their slots
 *
 * (0, 0.015, 0.3, 0.087) for both, on `$sp`/`+0xc0` and `$sp+4`/`+0xc4`. The tilt
 * quadword is copied to the stack first, so the springs read the copy and write the
 * live velocity -- the source vector is never updated.
 *
 * ## The euler delta is applied from the *velocities*, not the positions
 *
 * `playerApplyEulerDeltaToBodyRotation(p, +0xc0, +0xc4, 0)` -- the two words the springs
 * just wrote. So the rotation advances by the spring's rate each frame rather than
 * being set from its state.
 */
void playerUpdateMovementContactOrientation_Metropolis(unsigned char *p)
{
    float tilt[4];
    int mode;

    mode = p[P_SPACE_MODE];
    if (*(short *)(p + P_STANCE_BLOCK) != 0) {
        mode = 1;
    }

    if (mode != 0) {
        if (mode < 0 || mode >= 3) {
            return;
        }
        playerAlignTransformToMovementContactFrame_Metropolis(p);
        return;
    }

    if (decodeA5(p + P_MARKER_A) == 0x24
        || decodeA5(p + P_MARKER_A) == 0x25
        || decodeA5(p + P_MARKER_B) == 0x11
        || decodeA5(p + P_MARKER_A) == 0x76
        || decodeA5(p + P_MARKER_A) == 0x30
        || decodeA5(p + P_MARKER_A) == 0x2C
        || decodeA5(p + P_MARKER_A) == 0x2B) {
        return;
    }

    *(long long *)&tilt[0] = *(long long *)(p + P_TILT);
    *(long long *)&tilt[2] = *(long long *)(p + P_TILT + 8);

    springAngleToTarget_Metropolis(&tilt[0], (float *)(p + P_TILT_VEL), 0,
                                   0.0f, 0.015f, 0.30000001f, 0.087266460f);
    springAngleToTarget_Metropolis(&tilt[1], (float *)(p + P_TILT_VEL + 4), 0,
                                   0.0f, 0.015f, 0.30000001f, 0.087266460f);

    playerApplyEulerDeltaToBodyRotation_Metropolis(
        p, *(float *)(p + P_TILT_VEL), *(float *)(p + P_TILT_VEL + 4), 0.0f);
}

/* playerUpdateSurfBob  288 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Runs the two vertical oscillators that make a surfing player rise and fall, and
 * writes their sum into the position's Y.
 *
 * ## A SIXTH marker byte: `+0x1a0b`
 *
 * Store A, stride 255, step 5, decoded once and compared to 0x11 -- alongside `+0x1a08`
 * compared to the *same* value two decodes earlier. Two distinct obfuscated fields
 * checked against one constant, back to back. The marker inventory is now
 * `+0x19e4`, `+0x19e5`, `+0x19e6`, `+0x1a08`, `+0x1a0b`, plus the divide-layer fields.
 *
 * ## The spring is written as a subtraction of two products
 *
 * `vel -= pos * 0.005 + vel * 0.045` then `pos += vel`. The stiffness and damping are
 * both tiny and the store of `vel` happens in a `bc1f`'s delay slot, so it is
 * unconditional even though it *looks* like it belongs to the settle test.
 *
 * ## Branch-likely as a conditional store, twice more in one function
 *
 * `bc1tl` at `+0x244` (zero the velocity when it drops below 0.0001) and at `+0x304`
 * (zero it when both position and velocity are positive) both target their own
 * fall-through. Fourth and fifth sightings; the idiom is settled.
 *
 * ## State 0x35's settle test is an AND of two *positives*
 *
 * `pos > 0 && vel > 0` zeroes the velocity -- it stops the bob only on the way **up**.
 * A player descending keeps its velocity and the damp that follows pulls the position
 * down. Reading it as a symmetric settle inverts the asymmetry that makes the bob
 * one-sided.
 *
 * ## Two states bypass different parts of the tail
 *
 * `+0x19e4 == 0x7e` skips both the second damp and the position read; `== 0x90` skips
 * only the damp. So the two share a landing point but not a body, and the earlier
 * `== 0x90` test near the top gates the *first* oscillator -- the same constant used
 * three times for three different purposes.
 *
 * ## The final Y is a sum of two oscillators and a fixed offset
 *
 * `+0xa8 = +0x13ec + +0x13e0 - 0.12`. The offset is materialised as a negative constant
 * and added, not subtracted, so it survives as `0xbdf5c28f` in the literal pool.
 */
void playerUpdateSurfBob_Metropolis(unsigned char *p)
{
    float pos;
    float vel;

    if (*(int *)(p + P_STATE_TIMER) < 11
        && !(*(float *)(p + P_SURF_POS) < 0.0f)
        && decodeA5(p + P_MARKER_D) != 0x11
        && decodeA5(p + P_MARKER_F) != 0x11
        && decodeA5(p + P_MARKER_A) == 0x90) {

        pos = *(float *)(p + P_SURF_POS);
        vel = *(float *)(p + P_SURF_VEL);
        vel -= pos * 0.0049999999f + vel * 0.044999998f;
        *(float *)(p + P_SURF_VEL) = vel;

        if (fabsf(pos) < 0.0010000000f && vel < 0.00010000000f) {
            *(int *)(p + P_SURF_VEL) = 0;
        }
    }

    *(float *)(p + P_SURF_POS) =
        *(float *)(p + P_SURF_POS) + *(float *)(p + P_SURF_VEL);

    if (decodeA5(p + P_MARKER_A) == 0x35) {
        if (*(float *)(p + P_SURF_POS) > 0.0f) {
            if (*(float *)(p + P_SURF_VEL) > 0.0f) {
                *(float *)(p + P_SURF_VEL) = 0.0f;
            }
            dampFloatTowardTarget_Metropolis((float *)(p + P_SURF_POS),
                                             0.0f, 0.011666000f);
        }
    }

    if (decodeA5(p + P_MARKER_A) != 0x7E
        && decodeA5(p + P_MARKER_A) != 0x90) {
        dampFloatTowardTargetWithSnap_Metropolis((float *)(p + P_BOB_POS),
                                                 (float *)(p + P_BOB_VEL),
                                                 *(float *)(p + P_BOB_TARGET),
                                                 0.026999999f, 0.30000001f, 0.0f);
    }

    *(float *)(p + P_POS_Y) = *(float *)(p + P_BOB_POS) + -0.12000000f
                              + *(float *)(p + P_SURF_POS);
}
