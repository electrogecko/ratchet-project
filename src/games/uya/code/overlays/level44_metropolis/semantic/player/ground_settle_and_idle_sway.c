/* Player ground-contact damping and idle weapon sway (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float playerGetMovementSpaceZ_Metropolis(unsigned char *p, const float *v);
extern float vecDistance3_Metropolis(const float *a, const float *b);
extern void vecDampTowardPoint_Metropolis(float *cur, const float *target,
                                          float *vel, float snap, float rate,
                                          float step);   /* labelled
                                          vecLengthFromPoints -- see notes */
extern void dampFloatTowardTargetWithSnap_Metropolis(float *cur, float *vel,
                                                     float target, float snap,
                                                     float rate, float step);

extern void playerClearWeaponAnimScratch_Metropolis(unsigned char *p);
extern void playerSetTweaker3GainDamp_Metropolis(unsigned char *p, float gain,
                                                 float damp);
extern void playerSetTweaker1GainDamp_Metropolis(unsigned char *p, float gain,
                                                 float damp);
extern int randomIntRangeInclusive_Metropolis(int lo, int hi);
extern int vaFastDecTimeInt_Metropolis(int *timer);
extern float randomFloatRange_Metropolis(float lo, float hi);
extern float randomSignedFloatRange_Metropolis(float lo, float hi);
extern float lerpFloat_Metropolis(float a, float b, float t);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */

#define P_POSITION      0x00A0
#define P_POS_Y         0x00A8
#define P_VEL_Y         0x0128
#define P_STEP_Y        0x0158
#define P_SPACE_VEC     0x0120   /* p + 288 */
#define P_SPEED_SCALAR  0x01F4
#define P_ANCHOR        0x01D0   /* p + 464 */
#define P_HAS_ANCHOR    0x0216
#define P_SETTLE_BLOCK  0x01A4
#define P_GROUND_TARGET 0x02A8
#define P_GROUND_DELTA  0x02AC
#define P_DAMP_VEL      0x02D4
#define P_STANCE_LIMIT  0x02DE
#define P_SETTLED       0x02E0
#define P_BAND_HI       0x02E4
#define P_BAND_LO       0x02E8
#define P_TARGET_POS    0x0260   /* p + 608 */
#define P_SPACE_MODE    0x1A06
#define P_MARKER_A      0x19E4
#define P_MARKER_B      0x19E6

#define P_IDLE_TIMER    0x0324
#define P_SWITCH_PEND   0x1A07
#define P_SWAY_BLOCK    0x1078
#define P_SWAY_MODE     0x0474
#define P_SWAY_SUBMODE  0x0478
#define P_SWAY_RESEED   0x0334
#define P_SWAY_PITCH    0x1094
#define P_SWAY_YAW      0x1098
#define P_SWAY_GAIN     0x10A4
#define P_SWAY_DAMP     0x10A8
#define P_SWAY_COUNTER  0x10A0
#define P_SPEED_A       0x0208
#define P_SUPPRESS      0x2454
#define P_MOBY          0x2524
#define P_OUT_YAW       0x09D8
#define P_OUT_PITCH     0x09D4
#define P_SCALED_YAW    0x0878
#define P_SCALED_PITCH  0x0874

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

/* playerDampPositionToGroundContactTarget  247 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the vector damp helper is labelled `vecLengthFromPoints`, which its use
 *            here contradicts (see below)
 *
 * Two damping paths -- full 3-vector or Y only, chosen by the movement-space mode --
 * followed by a settle detector that decides when the player has stopped moving.
 *
 * ## `vecLengthFromPoints` cannot be what its label says
 *
 * 0x477f30 is called here with three pointers (`p+0xa0`, `p+0x260`, `p+0x2d4`) and
 * three floats (0.05, 0.21023, 0.083333) and its result is discarded. That is the
 * six-argument shape of `dampFloatTowardTargetWithSnap`, whose scalar version is
 * called forty instructions later with the *same* three constants in the same slots.
 *
 * So 0x477f30 is the vector damp and the existing label is wrong. Recording it rather
 * than renaming: the TSV and the label script are a separate pass.
 *
 * ## Two constant loads are duplicated to jump *past* their own copies
 *
 * The 0.05/0.21023 pair is materialised at `+0xc0` and again at `+0xe0`, and the first
 * copy jumps to `+0xfc`, landing after the second. Tail duplication -- eight
 * instructions that a single-path reading would collapse to four.
 *
 * ## The snap test compares a magnitude against a *velocity* plus epsilon
 *
 * `|+0x2ac| < |playerGetMovementSpaceZ(p, p+0x120)| + 0.01`. Both operands are
 * `abs.s`, and the epsilon is added to the right side, not subtracted from the left --
 * so a zero velocity still leaves a 0.01 window.
 *
 * ## The anchor test is an OR of a byte and an inequality, and it reads inverted
 *
 * Snap happens when `+0x216 == 0` **or** `+0x1f4 * 0.5 >= distance(p+0x1d0, p+0xa0)`.
 * The `bc1f` skips the snap on the `<` case, so a *far* anchor prevents the snap. The
 * half-speed factor makes the threshold a stopping distance.
 *
 * ## The Y-only path steps only on a negative
 *
 * `+0x158 < 0` steps `Y -= +0x158` (i.e. upward) and clamps at the target. A
 * non-negative step does nothing at all -- the branch-likely skips straight to the
 * damp. So the field is a signed correction, not a rate.
 *
 * ## The settle detector is a collapsing band, not a threshold
 *
 * `+0x2e4` tracks the running max of Y and `+0x2e8` the running min, each updated with
 * an early return so only one moves per frame. When `hi - lo < 0.03` the player is
 * declared settled: Y snaps to `hi` and `+0x2e0` becomes 1. Otherwise all three reset
 * to zero.
 *
 * A zero `lo` is treated as "unseeded" and takes the value of Y -- which means a
 * player standing exactly at Y = 0 can never settle, since `lo` re-seeds every frame.
 *
 * ## The gate is an OR across two markers
 *
 * The detector runs when the **secondary** marker decodes to 0 **or** the primary
 * decodes to 2. Read in source order the two decodes look like an AND of two
 * requirements; the branch senses make it a disjunction.
 */
void playerDampPositionToGroundContactTarget_Metropolis(unsigned char *p)
{
    float mag;
    float z;
    float cur;
    float target;
    float step;
    float band;

    if (p[P_SPACE_MODE] != 0) {
        if (*(short *)(p + P_STANCE_LIMIT) != 0) {
            *(int *)(p + P_DAMP_VEL) = 0;
            return;
        }
        if (!(*(float *)(p + P_GROUND_DELTA) < 0.0f)) {
            *(int *)(p + P_DAMP_VEL) = 0;
            return;
        }
        mag = fabsf(*(float *)(p + P_GROUND_DELTA));
        z = playerGetMovementSpaceZ_Metropolis(p, (const float *)(p + P_SPACE_VEC));

        if (mag < fabsf(z) + 0.0099999998f) {
            if (p[P_HAS_ANCHOR] == 0
                || !(*(float *)(p + P_SPEED_SCALAR) * 0.5f
                     < vecDistance3_Metropolis((const float *)(p + P_ANCHOR),
                                               (const float *)(p + P_POSITION)))) {
                *(long long *)(p + P_POSITION) =
                    *(long long *)(p + P_TARGET_POS);
                *(long long *)(p + P_POSITION + 8) =
                    *(long long *)(p + P_TARGET_POS + 8);
                return;
            }
        }
        vecDampTowardPoint_Metropolis((float *)(p + P_POSITION),
                                      (const float *)(p + P_TARGET_POS),
                                      (float *)(p + P_DAMP_VEL),
                                      0.050000001f, 0.21023f, 0.083333336f);
        return;
    }

    if (*(short *)(p + P_STANCE_LIMIT) != 0) {
        *(int *)(p + P_DAMP_VEL) = 0;
        goto settle;
    }

    cur = *(float *)(p + P_POS_Y);
    target = *(float *)(p + P_GROUND_TARGET);
    if (!(cur < target)) {
        *(int *)(p + P_DAMP_VEL) = 0;
        goto settle;
    }

    if (fabsf(cur - target)
        < fabsf(*(float *)(p + P_VEL_Y)) + 0.0099999998f) {
        if (p[P_HAS_ANCHOR] == 0
            || !(*(float *)(p + P_SPEED_SCALAR) * 0.5f
                 < vecDistance3_Metropolis((const float *)(p + P_ANCHOR),
                                           (const float *)(p + P_POSITION)))) {
            *(float *)(p + P_POS_Y) = target;
            goto settle;
        }
    } else {
        step = *(float *)(p + P_STEP_Y);
        if (step < 0.0f) {
            *(float *)(p + P_POS_Y) = cur - step;
            if (target < cur - step) {
                *(float *)(p + P_POS_Y) = target;
            }
        }
    }

    dampFloatTowardTargetWithSnap_Metropolis((float *)(p + P_POS_Y),
                                             (float *)(p + P_DAMP_VEL),
                                             *(float *)(p + P_GROUND_TARGET),
                                             0.050000001f, 0.17f, 0.083333336f);

settle:
    if (decodeA5(p + P_MARKER_B) != 0 && decodeA5(p + P_MARKER_A) != 2) {
        goto reset;
    }
    if (*(float *)(p + P_SETTLE_BLOCK) != 0.0f) {
        goto reset;
    }

    cur = *(float *)(p + P_POS_Y);
    if (*(float *)(p + P_BAND_HI) < cur) {
        *(float *)(p + P_BAND_HI) = cur;
        return;
    }
    if (cur < *(float *)(p + P_BAND_LO)) {
        *(float *)(p + P_BAND_LO) = cur;
        return;
    }
    if (*(float *)(p + P_BAND_LO) == 0.0f) {
        *(float *)(p + P_BAND_LO) = cur;
        return;
    }

    band = *(float *)(p + P_BAND_HI) - *(float *)(p + P_BAND_LO);
    if (band < 0.029999999f) {
        *(float *)(p + P_POS_Y) = *(float *)(p + P_BAND_HI);
        *(int *)(p + P_SETTLED) = 1;
        return;
    }

reset:
    *(float *)(p + P_BAND_LO) = 0.0f;
    *(int *)(p + P_SETTLED) = 0;
    *(float *)(p + P_BAND_HI) = 0.0f;
}

/* playerUpdateIdleWeaponSwayTweakers  245 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Drives the slow weapon drift while the player stands still, re-rolling a target
 * angle pair on a countdown and damping toward it through two tweaker channels.
 *
 * ## The constants are whole degrees in radians
 *
 * 0.15708, 0.43633, 0.87266, 1.22173, 0.34907, 0.99484, 0.26180 -- that is
 * 9, 25, 50, 70, 20, 57 and 15 degrees. Seven separate `lui`/`ori` pairs, none of them
 * a round binary value, all of them round in degrees.
 *
 * That settles what the two stored floats are: angles, not offsets, and the source
 * almost certainly wrote them through a degrees-to-radians macro.
 *
 * ## `$f0` again holds two values across one delay slot
 *
 * `swc1 $f0, +0x10a4` sits in the delay slot of the second `lerpFloat` and stores the
 * **first** lerp's result; `swc1 $f0, +0x10a8` right after stores the second's. Same
 * hazard as `playerTryActivateOClass18abTargetMoby`, second sighting -- so it is an
 * idiom of this compiler's output, not a one-off.
 *
 * ## The pitch random is negated and then clamped to non-negative
 *
 * `-randomFloatRange(-9deg, 25deg)` gives a value in (-25deg, 9deg); the clamp chain
 * then forces it into [0, 15deg]. So the entire negative half of the roll -- most of
 * its range -- collapses to zero. Deliberate: the weapon drifts one way only.
 *
 * ## The speed test picks the yaw range, and the ranges overlap
 *
 * `+0x208 < 1.5` selects (50deg, 70deg); otherwise (20deg, 57deg). The slow range is
 * *narrower and higher*, which is the opposite of what "moving less means swaying
 * less" would predict.
 *
 * ## The reseed interval is a random integer plus a random float times 80
 *
 * `randomIntRangeInclusive(90, 200) + (int)(r * 80)` where `r` is the same 0..1 sample
 * that drove both lerps. So the interval is correlated with the angles it schedules,
 * not independent of them.
 *
 * ## Two output pairs, scaled by different factors
 *
 * `+0x9d8`/`+0x9d4` hold the raw angles; `+0x878`/`+0x874` hold them multiplied by
 * 0.52 and 0.55. Two constants that are nearly equal but not the same, so a single
 * shared scale is wrong.
 *
 * ## The second tweaker channel is gated on a two-field test computed 200 bytes earlier
 *
 * `$s1` is `!(+0x474 == 2 && +0x478 == 1)`, built with a `movz` before the state decode
 * and consumed at the very end. Its `-1` seed comes from a delay slot on the path where
 * `+0x474 != 2`, chosen precisely because `-1 ^ 1` is non-zero and so cannot trip the
 * `movz`.
 */
void playerUpdateIdleWeaponSwayTweakers_Metropolis(unsigned char *p)
{
    unsigned char *moby;
    int applySecond;
    int seq;
    float roll;
    float yaw;
    float t;

    if (*(int *)(p + P_IDLE_TIMER) < 20) {
        return;
    }

    if (p[P_SWITCH_PEND] != 0 || *(int *)(p + P_SWAY_BLOCK) != 0) {
        playerClearWeaponAnimScratch_Metropolis(p);
        playerSetTweaker3GainDamp_Metropolis(p, 0.029999999f, 0.2f);
        playerSetTweaker1GainDamp_Metropolis(p, 0.029999999f, 0.2f);
        *(int *)(p + P_SWAY_COUNTER) = randomIntRangeInclusive_Metropolis(90, 120);
        *(short *)(p + P_SWAY_RESEED) =
            (short)randomIntRangeInclusive_Metropolis(90, 120);
        return;
    }

    applySecond = 1;
    if (*(int *)(p + P_SWAY_MODE) == 2 && *(int *)(p + P_SWAY_SUBMODE) == 1) {
        applySecond = 0;
    }

    if (decodeA5(p + P_MARKER_A) != 0) {
        return;
    }

    moby = *(unsigned char **)(p + P_MOBY);
    seq = moby[0x43];
    if ((unsigned int)seq >= 3) {
        return;
    }
    if (*(int *)(p + P_SUPPRESS) != 0) {
        return;
    }

    if ((unsigned int)(seq - 1) < 2) {
        *(int *)(p + P_SWAY_COUNTER) = randomIntRangeInclusive_Metropolis(40, 70);
    }

    if (vaFastDecTimeInt_Metropolis((int *)(p + P_SWAY_COUNTER))) {
        *(float *)(p + P_SWAY_PITCH) =
            -randomFloatRange_Metropolis(-0.15707964f, 0.43633232f);

        if (*(float *)(p + P_SPEED_A) < 1.5f) {
            yaw = randomSignedFloatRange_Metropolis(0.87266463f, 1.2217305f);
        } else {
            yaw = randomSignedFloatRange_Metropolis(0.34906584f, 0.99483764f);
        }
        *(float *)(p + P_SWAY_YAW) = yaw;

        t = randomFloatRange_Metropolis(0.0f, 1.0f);
        *(float *)(p + P_SWAY_GAIN) =
            lerpFloat_Metropolis(0.015f, 0.0069999998f, t);
        *(float *)(p + P_SWAY_DAMP) = lerpFloat_Metropolis(0.28999999f, 0.3f, t);

        *(int *)(p + P_SWAY_COUNTER) =
            randomIntRangeInclusive_Metropolis(90, 200) + (int)(t * 80.0f);
    }

    moby = *(unsigned char **)(p + P_MOBY);
    if ((unsigned int)(moby[0x43] - 1) < 2) {
        yaw = *(float *)(p + P_SWAY_YAW);
        if (0.34906584f < yaw) {
            *(float *)(p + P_SWAY_YAW) = 0.34906584f;
        } else if (yaw < -0.34906584f) {
            *(float *)(p + P_SWAY_YAW) = -0.34906584f;
        }

        roll = *(float *)(p + P_SWAY_PITCH);
        if (0.26179939f < roll) {
            *(float *)(p + P_SWAY_PITCH) = 0.26179939f;
        }
        if (*(float *)(p + P_SWAY_PITCH) < 0.0f) {
            *(float *)(p + P_SWAY_PITCH) = 0.0f;
        }
    }

    playerSetTweaker3GainDamp_Metropolis(p, *(float *)(p + P_SWAY_GAIN),
                                         *(float *)(p + P_SWAY_DAMP));

    *(float *)(p + P_OUT_YAW) = *(float *)(p + P_SWAY_YAW);
    *(float *)(p + P_OUT_PITCH) = *(float *)(p + P_SWAY_PITCH);

    if (!applySecond) {
        return;
    }

    playerSetTweaker1GainDamp_Metropolis(p, 0.0080000004f, 0.3f);

    *(float *)(p + P_SCALED_YAW) = *(float *)(p + P_OUT_YAW) * 0.52000002f;
    *(float *)(p + P_SCALED_PITCH) = *(float *)(p + P_OUT_PITCH) * 0.55000001f;
}
