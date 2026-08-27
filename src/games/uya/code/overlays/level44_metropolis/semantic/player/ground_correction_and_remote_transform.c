/* Close-ground contact correction vector and pending remote state transform
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vecLength_Metropolis(const float *v);
extern float vecDistance3_Metropolis(const float *a, const float *b);
extern float vaFastArcTan_Metropolis(float y, float x);
extern float vaFastCosf_Metropolis(float a);
extern float vaFastSinf_Metropolis(float a);
extern void dampFloatTowardTargetWithSnap_Metropolis(float *cur, float *vel,
                                                     float target, float snap,
                                                     float rate, float step);
extern void playerResetRespawnMovementTuning_Metropolis(unsigned char *p);
extern void playerRefreshNearestSwingshotOrbTarget_Metropolis(unsigned char *p,
                                                              int mode);
extern void vaPlayerSetPosRotFunc_Metropolis(unsigned char *p, const float *pos,
                                             const float *rot, int id, int a,
                                             int b, int c);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */

#define P_POSITION      0x00A0
#define P_FACING_YAW    0x00B8
#define P_SPACE_VEC     0x0120   /* p + 288 */
#define P_CORRECTION    0x0130
#define P_STEP_SCALAR   0x01A0
#define P_ANCHOR        0x01D0   /* p + 464 */
#define P_SPEED_SCALAR  0x01F4
#define P_CORRECT_MAG   0x0204
#define P_HAS_ANCHOR    0x0216
#define P_GROUND_DELTA  0x02AC
#define P_STATE_TIMER   0x02F0
#define P_CORRECT_HOLD  0x0336
#define P_THRUST_MUL    0x2468
#define P_MARKER_A      0x19E4
#define P_MARKER_B      0x19E6

#define P_CACHED_STATE  0x4D24
#define P_PENDING_POS   0x4D30
#define P_PENDING_ROT   0x4D60

#define STATE_TRANSFORM_90 0x90
#define STATE_TRANSFORM_7E 0x7E
#define STATE_TRANSFORM_7A 0x7A
#define STATE_TRANSFORM_76 0x76
#define STATE_SEC_14       0x14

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

/* playerUpdateCloseGroundContactCorrectionVector  275 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Detects that the player has come to rest against a nearby anchor and builds a small
 * lateral correction vector to push it clear.
 *
 * ## Five float gates, then five decodes of one field
 *
 * The gates are `+0x216` set, `+0x2ac > 0`, `+0x1a0 < 0.05`, `|p+0x120| < 0.05`, and
 * `+0x2468 < 0.2` -- all must pass. Then `+0x19e6` is decoded **five separate times**
 * against 0, 2, 4, 0x0a and 1, forty instructions each. Any of the first four arms the
 * correction (`+0x336 = 5`); a decode of 1 falls through with `+0x336` untouched;
 * anything else returns.
 *
 * So four of the five comparisons share one body and the fifth is the odd one out --
 * and the shared body is reached by *four* branch-likely delay slots all writing the
 * same 5.
 *
 * ## The hold counter is written but never decremented here
 *
 * `+0x336` is set to 5 and read immediately after; nothing in this function counts it
 * down. Its zero case clears `+0x204` and returns. So the countdown lives elsewhere and
 * this function only re-arms it.
 *
 * ## Branch-likely as a conditional *load*, second distinct function
 *
 * `bc1tl` at `+0x3b4` targets its own fall-through; the only effect is that the delay
 * slot's `lwc1 $f21, +0xb8` runs when `dist < 0.05 * speed`. So a very close anchor
 * discards the computed bearing and substitutes the player's stored facing.
 *
 * Same idiom as `playerRefreshIdealThrustFromPad`'s deadzone, which used it for a
 * store. It is now confirmed as a general shape in this compiler's output, not a
 * one-function accident.
 *
 * ## The damp target is zero and the input is a signed overshoot
 *
 * `dist - 0.9 * speed` is written into the damp's first argument *in the jal's delay
 * slot*, and the target is a literal 0. Since the function already returned unless
 * `dist >= 0.9 * speed`, the value entering is non-negative -- the magnitude decays
 * toward zero at 0.03/0.3/0.0466.
 *
 * ## The correction is polar, and its Z is forced to zero
 *
 * `+0x130 = cos(a) * mag`, `+0x134 = sin(a) * mag`, `+0x138 = 0`. Both magnitudes are
 * **re-loaded** from `+0x204` between the two multiplies rather than kept in a register,
 * because the damp call wrote it and the compiler cannot prove it unchanged.
 */
void playerUpdateCloseGroundContactCorrectionVector_Metropolis(unsigned char *p)
{
    float dist;
    float threshold;
    float bearing;
    float overshoot;

    if (p[P_HAS_ANCHOR] == 0
        || !(*(float *)(p + P_GROUND_DELTA) > 0.0f)
        || !(*(float *)(p + P_STEP_SCALAR) < 0.050000012f)
        || !(vecLength_Metropolis((const float *)(p + P_SPACE_VEC))
             < 0.050000012f)
        || !(*(float *)(p + P_THRUST_MUL) < 0.2f)) {
        goto have_hold;
    }

    if (decodeA5(p + P_MARKER_B) == 0
        || decodeA5(p + P_MARKER_B) == 2
        || decodeA5(p + P_MARKER_B) == 4
        || decodeA5(p + P_MARKER_B) == 0x0A) {
        *(short *)(p + P_CORRECT_HOLD) = 5;
    } else if (decodeA5(p + P_MARKER_B) == 1) {
        *(short *)(p + P_CORRECT_HOLD) = 5;
    }

have_hold:
    if (*(short *)(p + P_CORRECT_HOLD) == 0) {
        *(int *)(p + P_CORRECT_MAG) = 0;
        return;
    }

    dist = vecDistance3_Metropolis((const float *)(p + P_POSITION),
                                   (const float *)(p + P_ANCHOR));
    threshold = *(float *)(p + P_SPEED_SCALAR) * 0.89999998f;
    if (dist < threshold) {
        return;
    }

    bearing = vaFastArcTan_Metropolis(
        *(float *)(p + P_POSITION) - *(float *)(p + P_ANCHOR),
        *(float *)(p + P_POSITION + 4) - *(float *)(p + P_ANCHOR + 4));

    if (dist < *(float *)(p + P_SPEED_SCALAR) * 0.050000001f) {
        bearing = *(float *)(p + P_FACING_YAW);
    }

    overshoot = dist - threshold;
    dampFloatTowardTargetWithSnap_Metropolis(&overshoot,
                                             (float *)(p + P_CORRECT_MAG),
                                             0.0f, 0.029999999f, 0.30000001f,
                                             0.046663001f);

    *(float *)(p + P_CORRECTION) =
        vaFastCosf_Metropolis(bearing) * *(float *)(p + P_CORRECT_MAG);
    *(float *)(p + P_CORRECTION + 8) = 0.0f;
    *(float *)(p + P_CORRECTION + 4) =
        vaFastSinf_Metropolis(bearing) * *(float *)(p + P_CORRECT_MAG);
}

/* playerApplyPendingRemoteStateTransform  281 instructions
 * contract : (unsigned char *p, int stateId) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Applies a queued position/rotation from a remote update, but only for four specific
 * states and only once their timers have run far enough.
 *
 * ## Eight decodes of two fields, 280 of the 281 instructions
 *
 * `+0x19e4` is decoded **six** times and `+0x19e6` twice. Every one is the full forty-
 * instruction gather. The function's own logic -- three integer comparisons, three
 * calls -- is under twenty instructions.
 *
 * ## The entry gate compares a cached byte against a live decode
 *
 * `p->+0x4d24 != decodeA5(+0x19e4)` returns. So `+0x4d24` is a *snapshot* of the state
 * taken when the transform was queued, and the transform is dropped if the state moved
 * on. That is the mechanism, and it is one `bnel` -- nothing else in the function
 * references `+0x4d24`.
 *
 * ## Each accepted state has its own timer floor
 *
 * | state | requires |
 * |---|---|
 * | 0x90 | `+0x2f0 >= 151` |
 * | 0x7e | `+0x2f0 >= 11` |
 * | 0x7a | `+0x2f0 >= 11` |
 * | 0x76 | no timer check |
 *
 * The tests are written as `slti; beqz`, so a state whose timer is *below* its floor
 * falls into the next state's comparison and fails it -- the chain is a filter, not a
 * switch, and the fall-through is what makes the floors work.
 *
 * ## A secondary-marker gate rejects exactly one stateId
 *
 * `+0x19e6` decoding to 0x14 blocks `stateId == 118` and nothing else. One equality
 * inside another equality, at the top of the function, guarding a single value.
 *
 * ## `stateId == 43` triggers a swingshot re-target before the transform
 *
 * And separately, `+0x19e4` decoding to 0x7e triggers
 * `playerResetRespawnMovementTuning`. Two independent side effects, neither gating the
 * other, both before the shared `vaPlayerSetPosRotFunc`.
 *
 * ## The position and rotation live 48 bytes apart at `+0x4d30`/`+0x4d60`
 *
 * Both pointers are materialised **twice** -- once on each side of the marker-zero
 * branch inside the last decode -- because the decode's early-out path and its loop
 * path are separate basic blocks. Four `addiu`s where two would do.
 */
void playerApplyPendingRemoteStateTransform_Metropolis(unsigned char *p, int stateId)
{
    unsigned int state;
    int timer;

    if (p[P_CACHED_STATE] != decodeA5(p + P_MARKER_A)) {
        return;
    }

    if (decodeA5(p + P_MARKER_B) == STATE_SEC_14 && stateId == 118) {
        return;
    }

    timer = *(int *)(p + P_STATE_TIMER);

    if (decodeA5(p + P_MARKER_A) == STATE_TRANSFORM_90 && timer >= 151) {
        /* accepted */
    } else if (decodeA5(p + P_MARKER_A) == STATE_TRANSFORM_7E && timer >= 11) {
        /* accepted */
    } else if (decodeA5(p + P_MARKER_A) == STATE_TRANSFORM_7A && timer >= 11) {
        /* accepted */
    } else if (decodeA5(p + P_MARKER_A) == STATE_TRANSFORM_76) {
        /* accepted */
    } else {
        return;
    }

    state = decodeA5(p + P_MARKER_A);
    if (state == STATE_TRANSFORM_7E) {
        playerResetRespawnMovementTuning_Metropolis(p);
    }
    if (stateId == 43) {
        playerRefreshNearestSwingshotOrbTarget_Metropolis(p, 1);
    }

    vaPlayerSetPosRotFunc_Metropolis(p, (const float *)(p + P_PENDING_POS),
                                     (const float *)(p + P_PENDING_ROT),
                                     stateId, 0, 0, 0);
}
