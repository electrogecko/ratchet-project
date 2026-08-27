/* Per-state movement tweaker gain/target refresh (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void playerSetTweaker0GainDamp_Metropolis(unsigned char *p, float gain,
                                                 float damp);
extern void playerSetTweaker1GainDamp_Metropolis(unsigned char *p, float gain,
                                                 float damp);
extern void playerSetTweaker2GainDamp_Metropolis(unsigned char *p, float gain,
                                                 float damp);
extern void playerSetTweaker3GainDamp_Metropolis(unsigned char *p, float gain,
                                                 float damp);
extern float playerMeasureTransformedVectorYaw_Metropolis(unsigned char *p,
                                                          const float *v,
                                                          int mode);
extern float angleSubWrapPi_Metropolis(float a, float b);
extern float angleAddWrapPi_Metropolis(float a, float b);
extern float vaFastSinf_Metropolis(float a);
extern float vaFastCosf_Metropolis(float a);
extern void dampFloatTowardTarget_Metropolis(float *cur, float target, float rate);
extern int vaPadRingBitsOn_Metropolis(int a, int b, int c, void *pad);
extern int playerGetEquippedWeaponSlot_Metropolis(unsigned char *p);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */

#define P_FACING_YAW    0x00B8
#define P_STEP_SCALAR   0x01A4
#define P_RELOAD_LEFT   0x0148   /* p + 328 */
#define P_STATE_TIMER   0x02F0
#define P_QUAD_BLOCK    0x03E4
#define P_QUAD_HOT      0x03E6
#define P_SAVED_YAW     0x03E8
#define P_SAVED_XFORM   0x03D0
#define P_TWEAK_A       0x07C0   /* p + 1984 */
#define P_TWEAK_B       0x07C4   /* p + 1988 */
#define P_TWEAK_C       0x07C8   /* p + 1992 */
#define P_GAIN_0        0x0804   /* p + 2052 */
#define P_GAIN_1        0x0808
#define P_GAIN_2        0x08B4
#define P_GAIN_3        0x08B8
#define P_OUT_A         0x0878   /* p + 2168 */
#define P_OUT_B         0x0920   /* p + 2336 */
#define P_OUT_C         0x09D0   /* p + 2512 */
#define P_OUT_D         0x09D4
#define P_OUT_E         0x09D8
#define P_MIRROR_A      0x0D40   /* p + 3392 */
#define P_MIRROR_B      0x0D48
#define P_MIRROR_C      0x0D84   /* p + 3460 */
#define P_MIRROR_D      0x0D88
#define P_MIRROR_E      0x0DF0   /* p + 3568 */
#define P_MIRROR_F      0x0DF8
#define P_MIRROR_G      0x0E34   /* p + 3636 */
#define P_MIRROR_H      0x0E38
#define P_TURN_RATE     0x0FD4   /* p + 4052 */
#define P_TURN_ERROR    0x0FD8   /* p + 4056 */
#define P_THRUST_ANGLE  0x0FD0
#define P_SPACE_KIND    0x1310
#define P_STRAFE_LATCH  0x142F
#define P_MARKER_A      0x19E4
#define P_MARKER_E      0x19E5
#define P_MARKER_B      0x19E6
#define P_SPACE_MODE    0x1A06
#define P_LAYER_FLAGS   0x1A17   /* store A, stride 255, step 3, divide */
#define P_THRUST_MUL    0x2468
#define P_PAD_BLOCK     0x2534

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

static unsigned int decodeA3Div(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    unsigned int hi;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

static float clampf(float v, float lo, float hi)
{
    if (v > hi) {
        return hi;
    }
    if (v < lo) {
        return lo;
    }
    return v;
}

/* playerRefreshMovementTweakerTargets  1093 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the four per-state bodies share a shape but no code; each is reconstructed
 *            from its own instructions
 *
 * Sets the four tweaker channels' gain/damping pairs and their targets, choosing one of
 * five bodies by state. Called from `playerDoBehaviorWalk`, `playerDoBehaviorJump` and
 * the combo attack -- the shared "what should the arms be doing" routine.
 *
 * ## FOUR TWEAKER CHANNELS, SET IN THE SAME ORDER EVERY TIME
 *
 * `playerSetTweaker0/1/2/3GainDamp` in that order, four times over, in four different
 * bodies:
 *
 * | state | ch0 | ch1 | ch2 | ch3 |
 * |---|---|---|---|---|
 * | 0x02 | (0.04, 0.2) | (0.04, 0.2) | (0.04, 0.2) | (0.02, 0.2) |
 * | 0x08 | (0.008, 0.08) | (0.015, 0.08) | (0.015, 0.08) | (0.008, 0.1) |
 * | 0x84 | (0.017, 0.33) | (0.015, 0.25) | (0.015, 0.25) | (0.008, 0.25) |
 * | `+0x19e6` 2 or 4 | (0.04, 0.2) | (0.04, 0.2) | (0.04, 0.2) | (0.02, 0.2) |
 *
 * The first and last rows are **identical** and are still emitted as two separate
 * sixteen-instruction blocks 3.5 KB apart.
 *
 * ## The assisted-strafe entry writes gains DIRECTLY, not through the setters
 *
 * `+0x804`, `+0x808`, `+0x8b4`, `+0x8b8` get four `swc1`s and the function returns. So
 * the setters and the raw stores target the same fields, and only this path skips the
 * call -- worth knowing before assuming the setters are the only writers.
 *
 * ## Its angle source depends on the movement space, and one path negates
 *
 * `+0x1a06` set: `playerMeasureTransformedVectorYaw(p, p+0x3d0, 0)`. Clear:
 * `angleSubWrapPi(p->+0x3e8, p->+0xb8)`. Either way `+0x7c8` gets the value and `+0x878`
 * gets its **negation** -- two stores from one register with a `neg.s` between them.
 *
 * ## The state-2 body clamps one value five times against four different bounds
 *
 * `+0xfd4 * 17.0` -> +/-1.4 -> +/-(3 * |turnErr|) -> (strafe only) +/-1.1 -> +/-|turnErr|.
 * Each clamp is a separate compare-and-move pair and the bounds are not nested, so a
 * value can be widened by a later clamp -- the `3 * |turnErr|` bound is larger than 1.4
 * whenever the error exceeds 27 degrees.
 *
 * ## The strafe latch changes three things in one body
 *
 * It adds the +/-1.1 clamp, scales `+0x7c0` by 0.25, and zeroes `+0x878` instead of
 * writing `value * 0.31`. Three separate `beqz` on the same byte, spread over 200
 * instructions.
 *
 * ## A ramp whose rate is derived from the timer
 *
 * `dampFloatTowardTarget(&scratch, 0.0f, (40 - timer) * 5deg)` -- the *rate* counts down
 * with the timer, so the damp gets slower as the state ages. Only for thrust below 0.8
 * and timer below 40.
 *
 * ## `f * |f| * 1.25` is a signed square
 *
 * The low-thrust body computes `x = clamp(scratch * 0.5, +/-0.8)` then `x * |x| * 1.25`,
 * which preserves sign while squaring magnitude. Reading it as `x * x` loses the sign
 * for negative inputs.
 *
 * ## The 0x84 body picks its output pair from `+0x1a17`
 *
 * Two decodes of the weapon-layer flags select between `+0xd40`/`+0xd48` and
 * `+0xdf0`/`+0xdf8` -- the same mirror-pair split `playerUpdateWeaponAimTweakers` uses,
 * so the two functions write opposite halves of one structure.
 */
void playerRefreshMovementTweakerTargets_Metropolis(unsigned char *p)
{
    float scratch;
    float v;
    float mag;
    float t;
    int gaitPhase;
    int useA;
    int useB;

    if (*(short *)(p + P_QUAD_BLOCK) == 0
        && *(int *)(p + P_SPACE_KIND) == 1
        && vaPadRingBitsOn_Metropolis(40, 2, 0, *(void **)(p + P_PAD_BLOCK))
        && playerGetEquippedWeaponSlot_Metropolis(p) != 10
        && decodeA5(p + P_MARKER_A) == 0x10
        && *(float *)(p + P_THRUST_MUL) > 0.15000001f
        && decodeA5(p + P_MARKER_A) == 0x0B
        && p[P_QUAD_HOT] == 0) {

        *(float *)(p + P_GAIN_0) = 0.036908001f;
        *(float *)(p + P_GAIN_2) = 0.025000000f;
        *(float *)(p + P_GAIN_3) = 0.26999998f;
        *(float *)(p + P_GAIN_1) = 0.26999998f;

        if (p[P_SPACE_MODE] != 0) {
            v = playerMeasureTransformedVectorYaw_Metropolis(
                p, (const float *)(p + P_SAVED_XFORM), 0);
        } else {
            v = angleSubWrapPi_Metropolis(*(float *)(p + P_SAVED_YAW),
                                          *(float *)(p + P_FACING_YAW));
        }
        *(float *)(p + P_TWEAK_C) = v;
        *(float *)(p + P_OUT_A) = -v;
        return;
    }

    if (decodeA5(p + P_MARKER_A) == 2) {
        playerSetTweaker0GainDamp_Metropolis(p, 0.039999999f, 0.2f);
        playerSetTweaker1GainDamp_Metropolis(p, 0.039999999f, 0.2f);
        playerSetTweaker2GainDamp_Metropolis(p, 0.039999999f, 0.2f);
        playerSetTweaker3GainDamp_Metropolis(p, 0.019999999f, 0.2f);

        gaitPhase = (int)decodeA5(p + P_MARKER_E);
        if (gaitPhase == 1) {
            v = clampf(*(float *)(p + P_TURN_RATE) * 17.0f, -1.4f, 1.4f);
            mag = fabsf(*(float *)(p + P_TURN_ERROR));
            if (mag * 3.0f < v) {
                v = mag * 3.0f;
            } else if (v < -(mag * 3.0f)) {
                v = -(mag * 3.0f);
            }

            if (p[P_STRAFE_LATCH] != 0) {
                v = clampf(v, -1.1000000f, 1.1000000f);
                playerSetTweaker1GainDamp_Metropolis(p, 0.055000000f,
                                                     0.30000001f);
                playerSetTweaker3GainDamp_Metropolis(p, 0.070000000f,
                                                     0.30000001f);
                mag = fabsf(*(float *)(p + P_TURN_ERROR));
                if (mag < v) {
                    v = mag;
                } else if (v < -mag) {
                    v = -mag;
                }
            }

            *(float *)(p + P_TWEAK_A) = -v * 0.11000000f;
            if (p[P_STRAFE_LATCH] != 0) {
                *(float *)(p + P_TWEAK_A) *= 0.25f;
            }

            t = clampf(*(float *)(p + P_STEP_SCALAR) / 0.094999999f, 0.0f, 1.0f);
            *(float *)(p + P_TWEAK_A) *= t;
            if (p[P_STRAFE_LATCH] != 0) {
                *(float *)(p + P_OUT_A) = 0.0f;
            } else {
                *(float *)(p + P_OUT_A) = v * 0.31000000f;
            }

            mag = fabsf(v);
            *(float *)(p + P_OUT_D) = mag * -0.15000001f;
            *(float *)(p + P_OUT_E) = v * 0.69999999f;
            *(float *)(p + P_OUT_C) = mag * 0.15999999f;
            *(float *)(p + P_OUT_B) = v * -0.15000001f;
            return;
        }

        scratch = *(float *)(p + P_TURN_ERROR);
        if (*(float *)(p + P_THRUST_MUL) < 0.80000001f
            && *(int *)(p + P_STATE_TIMER) < 40) {
            dampFloatTowardTarget_Metropolis(
                &scratch, 0.0f,
                (float)(40 - *(int *)(p + P_STATE_TIMER)) * 0.087266460f);
        }
        v = clampf(scratch * 0.5f, -0.80000001f, 0.80000001f);
        v = v * fabsf(v) * 1.25f;
        *(float *)(p + P_OUT_A) = v;
        *(float *)(p + P_OUT_E) = v;
        *(float *)(p + P_OUT_D) = fabsf(v) * 0.25f;
        return;
    }

    if (decodeA5(p + P_MARKER_A) == 8) {
        playerSetTweaker0GainDamp_Metropolis(p, 0.0080000004f, 0.079999998f);
        playerSetTweaker1GainDamp_Metropolis(p, 0.015000000f, 0.079999998f);
        playerSetTweaker2GainDamp_Metropolis(p, 0.015000000f, 0.079999998f);
        playerSetTweaker3GainDamp_Metropolis(p, 0.0080000004f, 0.10000000f);

        v = clampf(*(float *)(p + P_TURN_ERROR) * 1.6000000f, -1.25f, 1.25f);

        t = -v * 0.52000002f;
        *(float *)(p + P_TWEAK_A) = clampf(t, -0.28000000f, 0.28000000f);

        *(float *)(p + P_OUT_E) = clampf(v * 1.2000000f, -0.60000002f,
                                         0.60000002f);
        *(float *)(p + P_OUT_A) = v * 0.58000000f;
        *(float *)(p + P_OUT_B) = v * -0.28000000f;
        *(float *)(p + P_OUT_D) = clampf(fabsf(v) * 0.2f, -0.2f, 0.2f);
        *(float *)(p + P_OUT_C) = fabsf(v) * 0.15999999f;
        return;
    }

    if (decodeA5(p + P_MARKER_A) == 0x84) {
        playerSetTweaker0GainDamp_Metropolis(p, 0.017000001f, 0.32999998f);
        playerSetTweaker1GainDamp_Metropolis(p, 0.015000000f, 0.25f);
        playerSetTweaker2GainDamp_Metropolis(p, 0.015000000f, 0.25f);
        playerSetTweaker3GainDamp_Metropolis(p, 0.0080000004f, 0.25f);

        v = clampf(*(float *)(p + P_TURN_ERROR) * 0.69999999f, -1.2000000f,
                   1.2000000f);
        *(float *)(p + P_TWEAK_A) =
            clampf(-v * 0.52000002f, -0.28000000f, 0.28000000f);
        *(float *)(p + P_OUT_E) = clampf(v * 1.2000000f, -0.60000002f,
                                         0.60000002f);
        *(float *)(p + P_OUT_A) = v * 0.58000000f;
        *(float *)(p + P_OUT_B) = v * -0.28000000f;
        *(float *)(p + P_OUT_C) = fabsf(v) * 0.15999999f;

        *(float *)(p + P_TWEAK_B) =
            angleAddWrapPi_Metropolis(*(float *)(p + P_TWEAK_B), -0.12217305f);

        if (*(float *)(p + P_THRUST_MUL) > 0.10000000f) {
            float a = angleSubWrapPi_Metropolis(
                *(float *)(p + P_THRUST_ANGLE), *(float *)(p + P_FACING_YAW));
            float s = *(float *)(p + P_THRUST_MUL) * 0.61086524f;

            *(float *)(p + P_TWEAK_A) = -vaFastSinf_Metropolis(a) * s;
            *(float *)(p + P_TWEAK_B) = angleAddWrapPi_Metropolis(
                *(float *)(p + P_TWEAK_B), vaFastCosf_Metropolis(a) * s);

            *(float *)(p + P_TWEAK_A) = clampf(*(float *)(p + P_TWEAK_A),
                                               -0.47125000f, 0.47125000f);
            *(float *)(p + P_TWEAK_B) = clampf(*(float *)(p + P_TWEAK_B),
                                               -0.47125000f, 0.47125000f);
        }

        *(float *)(p + P_MIRROR_G) = 0.025000000f;
        *(float *)(p + P_MIRROR_H) = 0.37000000f;
        *(float *)(p + P_MIRROR_C) = 0.025000000f;
        *(float *)(p + P_MIRROR_D) = 0.37000000f;

        useA = ((unsigned char)decodeA3Div(p + P_LAYER_FLAGS) == 1);
        useB = ((unsigned char)decodeA3Div(p + P_LAYER_FLAGS) == 2);

        v = angleAddWrapPi_Metropolis(*(float *)(p + P_RELOAD_LEFT) * 5.0f,
                                      0.29670596f);
        if (useA) {
            *(float *)(p + P_MIRROR_A) = clampf(-v, -0.61086524f, 0.61086524f);
            *(float *)(p + P_MIRROR_B) = -0.34906584f;
        }
        if (useB) {
            *(float *)(p + P_MIRROR_E) = clampf(v, -0.61086524f, 0.61086524f);
            *(float *)(p + P_MIRROR_F) = 0.34906584f;
        }
        *(float *)(p + P_OUT_D) =
            clampf(-*(float *)(p + P_RELOAD_LEFT) * 7.7000000f,
                   -0.64577001f, 0.64577001f);
        return;
    }

    if (decodeA5(p + P_MARKER_B) == 2 || decodeA5(p + P_MARKER_B) == 4) {
        playerSetTweaker0GainDamp_Metropolis(p, 0.039999999f, 0.2f);
        playerSetTweaker1GainDamp_Metropolis(p, 0.039999999f, 0.2f);
        playerSetTweaker2GainDamp_Metropolis(p, 0.039999999f, 0.2f);
        playerSetTweaker3GainDamp_Metropolis(p, 0.019999999f, 0.2f);

        v = clampf(*(float *)(p + P_TURN_ERROR), -1.4f, 1.4f);
        *(float *)(p + P_OUT_A) = v * 0.28999999f;
        *(float *)(p + P_OUT_B) = v * -0.26999998f;
        *(float *)(p + P_OUT_E) = v * 0.87000000f;
    }
}
