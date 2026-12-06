/* Walk behaviour per-frame update (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern void playerEmitWalkRiseDampedParticlePair_Metropolis(unsigned char *p,
                                                            int a, int b);
extern void playerEmitWalkGroundProbeParticle_Metropolis(unsigned char *p, int a,
                                                         int b);
extern float padGetStickAngleFromHistory_Metropolis(int which, void *pad);
extern float angleAbsDelta_Metropolis(float a, float b);
extern void playerRefreshIdealThrustForWalk_Metropolis(unsigned char *p);
extern void playerMovementBehaviorHookNoop_Metropolis(unsigned char *p,
                                                      float scale);
extern float playerDotWithMovementHeading_Metropolis(unsigned char *p,
                                                     const float *v);
extern void playerResetSurfBobStateFromCurrentMovement_Metropolis(
    unsigned char *p);
extern void playerGunTurnWalk_Metropolis(unsigned char *p);
extern void playerRefreshMovementTweakerTargets_Metropolis(unsigned char *p);
extern void playerWalkPostTweakerRefreshNoop_Metropolis(unsigned char *p);
extern int playerTurnTowardIdealThrust_Metropolis(unsigned char *p, int mode,
                                                  float snap, float rate,
                                                  float step);
extern void playerDampMovementAssistScalar_Metropolis(unsigned char *p, float a,
                                                      float b);
extern void playerConvertThrustToMotion_Metropolis(unsigned char *p, float limit);
extern void playerNormalizeMotionToThrustScalar_Metropolis(unsigned char *p,
                                                           const float *v);
extern void playerClipVelocityAgainstForwardContact_Metropolis(unsigned char *p,
                                                               int mode);
extern void playerScaleMovementVectorIfAllowed_Metropolis(unsigned char *p,
                                                          float a, float b,
                                                          float c);
extern void playerSubtractMovementSpaceVerticalOffset_Metropolis(
    unsigned char *p, const float *src, float *dst, float scale);
extern void playerApplyEdgeMotionNudge_Metropolis(unsigned char *p);
extern int vaPadRingBitsOn_Metropolis(int a, int b, int c, void *pad);
extern int playerGetEquippedWeaponSlot_Metropolis(unsigned char *p);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */

#define P_TRANSFORM     0x0020
#define P_POS_Y         0x00A8
#define P_FACING_YAW    0x00B8
#define P_SPACE_VEC     0x0120   /* p + 288 */
#define P_STEP_SCALAR   0x01A4
#define P_GROUND_A      0x02C0
#define P_GROUND_FLAG   0x02C8
#define P_STANCE_LIMIT  0x02DE
#define P_IDLE_TIMER    0x0324
#define P_STANCE_BLOCK  0x033A   /* halfword at +0x33a (826) */
#define P_QUAD_BLOCK    0x03E4
#define P_QUAD_HOT      0x03E6
#define P_SAVED_YAW     0x03E8
#define P_SAVED_XFORM   0x03D0
#define P_SWAY_MODE     0x0474
#define P_WEAPON_ID     0x0478
#define P_THRUST_LEN    0x0FB0
#define P_THRUST_DIR    0x0FC0
#define P_THRUST_ANGLE  0x0FD0
#define P_TURN_ERROR    0x0FD8
#define P_HOLD_DIR      0x1410
#define P_HOLD_ANGLE    0x1428
#define P_WALK_LATCH    0x142C
#define P_STRAFE_LATCH  0x142F
#define P_HOLD_VALID    0x1430
#define P_IMPULSE_VEC   0x15A0
#define P_IMPULSE_MAG   0x15B0
#define P_SPACE_KIND    0x1310
#define P_MARKER_A      0x19E4
#define P_MARKER_E      0x19E5
#define P_LAYER_BLOCK   0x1A05
#define P_SPACE_MODE    0x1A06
#define P_THRUST_MUL    0x2468
#define P_TURN_LOCK     0x248C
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

/* The "is this an assisted local walk?" gauntlet, written out SEVEN times in this
 * function: `+0x3e4 == 0`, `+0x1310 == 1`, `vaPadRingBitsOn(40, 2, 0, pad)`,
 * `playerGetEquippedWeaponSlot() != 10`, `decodeA5(+0x19e4) == 0x10`. Each copy is about
 * sixty instructions because of the decode. */
static int walkAssistGauntlet(unsigned char *p)
{
    return *(short *)(p + P_QUAD_BLOCK) == 0
           && *(int *)(p + P_SPACE_KIND) == 1
           && vaPadRingBitsOn_Metropolis(40, 2, 0, *(void **)(p + P_PAD_BLOCK))
           && playerGetEquippedWeaponSlot_Metropolis(p) != 10
           && decodeA5(p + P_MARKER_A) == 0x10;
}

/* playerDoBehaviorWalk  749 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the innermost motion dispatch (four nested gauntlets) is reconstructed
 *            structurally; every branch is accounted for but the source's nesting is a
 *            guess
 *
 * The walk state's per-frame body: ground particles, two strafe latches, direction hold,
 * turn, and the movement pipeline.
 *
 * ## THE SAME FIVE-TEST GAUNTLET IS WRITTEN OUT SEVEN TIMES
 *
 * `+0x3e4 == 0`, `+0x1310 == 1`, `vaPadRingBitsOn(40, 2, 0, pad)`,
 * `playerGetEquippedWeaponSlot() != 10`, `decodeA5(+0x19e4) == 0x10` -- seven copies,
 * about sixty instructions each because of the decode, so roughly **420 of the 749
 * instructions** are one repeated predicate.
 *
 * The copies are not identical in outcome: three of them continue on success, four on
 * failure. That is why they were not folded -- each is the head of a different `if`.
 *
 * ## `+0x142c` and `+0x142f` are set by four different condition groups
 *
 * | condition | sets |
 * |---|---|
 * | `+0x1a4 < 0.02834` and `|turnErr| > 120.5deg` | `+0x142c`, and `+0x142f` if thrust == 1.0 |
 * | stick angle spread > 110deg and `|turnErr| > 70deg` and thrust == 1.0 | both |
 * | `+0x324 >= 3`, `|turnErr| > 90deg`, `+0x3e6` set | both |
 * | -- | cleared when `|turnErr| < 5deg` / `< 4deg` respectively |
 *
 * The two clear thresholds differ (5deg for `+0x142c`, 4deg for `+0x142f`), so there is a
 * one-degree band where one latch drops and the other holds.
 *
 * ## The stick spread uses two *history* samples, not the live stick
 *
 * `padGetStickAngleFromHistory(1, pad)` and `(7, pad)` and the absolute delta between
 * them. Six frames apart, so this detects a *flick* rather than a position.
 *
 * ## The held direction is saved and restored through `+0x1410`
 *
 * Thrust below 0.2 restores `+0xfc0`/`+0xfd0` from `+0x1410`/`+0x1428` and zeroes the
 * length. Above 0.2 with weapon 10, `+0x248c != 1.0`, `+0x1430` set and `+0x1a05` clear,
 * the current direction is saved *into* those fields and `+0x1430` becomes 1. Otherwise
 * the transform and facing are saved instead.
 *
 * So three different things get written to one pair of slots and only one of them is the
 * "hold" the restore path expects.
 *
 * ## The impulse is a dot product clamped to a ceiling
 *
 * `+0x15b0 > 0` runs `playerDotWithMovementHeading(p, +0x15a0)`, adds it to `+0xfb0`, and
 * clamps at 0.011666 -- then zeroes the impulse quadword. A one-shot that can only ever
 * *raise* the thrust to the cap.
 *
 * ## Two turn paths, and the strafe one is a scale rather than a turn
 *
 * `+0x19e5` decoding to 1 with both latches clear runs
 * `playerTurnTowardIdealThrust(p, 0, 0.0369, 0.13, 0.2036)`. Otherwise `$f20` (1.0)
 * survives or is zeroed by a strafe test, and is used to *scale* the assist damp's first
 * argument at the end. The strafe case never turns.
 *
 * ## The damp's second argument differs by a factor of ~1.77
 *
 * 0.008333 when `+0x142f` is clear, 0.004717 when set -- the second is written 100
 * instructions later inside the strafe block and overwrites the first. Reading only the
 * nearer assignment gets the strafe case wrong.
 *
 * ## The final vertical offset uses two different scales and destinations
 *
 * `+0x2de` non-zero: 0.00694 with `p + 0x160` as the destination. Zero: 0.015 with
 * `p + 0x120` as both source and destination -- the same split
 * `playerDoBehaviorComboAttack` uses, so it is a shared idiom of the behaviour functions.
 */
void playerDoBehaviorWalk_Metropolis(unsigned char *p)
{
    float scratch[4];
    float turnScale = 1.0f;
    float dot;
    float t;
    int nearGround = 0;

    if (*(int *)(p + P_GROUND_FLAG) != 0
        && *(float *)(p + P_GROUND_A) - *(float *)(p + P_POS_Y) < 0.25f) {
        nearGround = 1;
    }

    if (*(float *)(p + P_GROUND_A) - *(float *)(p + P_POS_Y) < 0.5f
        || nearGround) {
        if (*(float *)(p + P_STEP_SCALAR) > 0.016666668f) {
            playerEmitWalkRiseDampedParticlePair_Metropolis(p, 0, 2);
        }
        if (*(float *)(p + P_STEP_SCALAR) > 0.0083333338f) {
            playerEmitWalkGroundProbeParticle_Metropolis(p, 2, 4);
        }
    }

    if (walkAssistGauntlet(p)) {
        if (*(float *)(p + P_STEP_SCALAR) < 0.028340001f
            && fabsf(*(float *)(p + P_TURN_ERROR)) > 2.1039450f) {
            p[P_WALK_LATCH] = 1;
            if (*(float *)(p + P_THRUST_MUL) == 1.0f) {
                p[P_STRAFE_LATCH] = 1;
            }
        }

        {
            float a = padGetStickAngleFromHistory_Metropolis(
                1, *(void **)(p + P_PAD_BLOCK));
            float b = padGetStickAngleFromHistory_Metropolis(
                7, *(void **)(p + P_PAD_BLOCK));

            if (angleAbsDelta_Metropolis(a, b) > 1.9198622f
                && fabsf(*(float *)(p + P_TURN_ERROR)) > 1.2217305f
                && *(float *)(p + P_THRUST_MUL) == 1.0f) {
                p[P_WALK_LATCH] = 1;
                p[P_STRAFE_LATCH] = 1;
            }
        }

        if (fabsf(*(float *)(p + P_TURN_ERROR)) < 0.087266460f) {
            p[P_WALK_LATCH] = 0;
        }
        if (*(int *)(p + P_IDLE_TIMER) >= 3
            && fabsf(*(float *)(p + P_TURN_ERROR)) > 1.5707964f
            && p[P_QUAD_HOT] != 0) {
            p[P_WALK_LATCH] = 1;
            p[P_STRAFE_LATCH] = 1;
        }
        if (p[P_STRAFE_LATCH] != 0
            && fabsf(*(float *)(p + P_TURN_ERROR)) < 0.069813177f) {
            p[P_STRAFE_LATCH] = 0;
        }
    }

    if (*(float *)(p + P_THRUST_MUL) < 0.2f) {
        if (*(int *)(p + P_HOLD_VALID) != 0) {
            p[P_STRAFE_LATCH] = 1;
        }
        *(long long *)(p + P_THRUST_DIR) = *(long long *)(p + P_HOLD_DIR);
        *(long long *)(p + P_THRUST_DIR + 8) = *(long long *)(p + P_HOLD_DIR + 8);
        *(float *)(p + P_THRUST_ANGLE) = *(float *)(p + P_HOLD_ANGLE);
        *(int *)(p + P_THRUST_LEN) = 0;
    } else {
        playerRefreshIdealThrustForWalk_Metropolis(p);

        if (*(int *)(p + P_SWAY_MODE) == 2 && *(int *)(p + P_WEAPON_ID) == 10
            && *(float *)(p + P_TURN_LOCK) != 1.0f
            && *(int *)(p + P_HOLD_VALID) != 0
            && p[P_LAYER_BLOCK] == 0) {
            *(long long *)(p + P_HOLD_DIR) = *(long long *)(p + P_THRUST_DIR);
            *(long long *)(p + P_HOLD_DIR + 8) =
                *(long long *)(p + P_THRUST_DIR + 8);
            *(float *)(p + P_HOLD_ANGLE) = *(float *)(p + P_THRUST_ANGLE);
            *(int *)(p + P_HOLD_VALID) = 1;
        } else {
            *(long long *)(p + P_HOLD_DIR) = *(long long *)(p + P_TRANSFORM);
            *(long long *)(p + P_HOLD_DIR + 8) =
                *(long long *)(p + P_TRANSFORM + 8);
            *(float *)(p + P_HOLD_ANGLE) = *(float *)(p + P_FACING_YAW);
        }
    }

    if (*(float *)(p + P_IMPULSE_MAG) > 0.0f) {
        playerMovementBehaviorHookNoop_Metropolis(p, 0.69999999f);
        *(long long *)&scratch[0] = *(long long *)(p + P_IMPULSE_VEC);
        *(long long *)&scratch[2] = *(long long *)(p + P_IMPULSE_VEC + 8);
        dot = playerDotWithMovementHeading_Metropolis(p, scratch);
        t = *(float *)(p + P_THRUST_LEN) + dot;
        *(float *)(p + P_THRUST_LEN) = (t < 0.011666000f) ? t : 0.011666000f;
        *(long long *)(p + P_IMPULSE_VEC) = 0;
        *(long long *)(p + P_IMPULSE_VEC + 8) = 0;
    }

    if (walkAssistGauntlet(p)) {
        playerResetSurfBobStateFromCurrentMovement_Metropolis(p);
    } else {
        *(float *)(p + P_SAVED_YAW) = *(float *)(p + P_FACING_YAW);
        *(long long *)(p + P_SAVED_XFORM) = *(long long *)(p + P_TRANSFORM);
        *(long long *)(p + P_SAVED_XFORM + 8) =
            *(long long *)(p + P_TRANSFORM + 8);

        if (decodeA5(p + P_MARKER_E) == 1 && p[P_STRAFE_LATCH] == 0
            && p[P_LAYER_BLOCK] == 0) {
            playerTurnTowardIdealThrust_Metropolis(p, 0, 0.036908001f,
                                                   0.13000000f, 0.20363000f);
        } else {
            if (!(*(float *)(p + P_THRUST_MUL) < 0.89999998f)
                && p[P_LAYER_BLOCK] != 0 && p[P_STRAFE_LATCH] == 0
                && fabsf(*(float *)(p + P_TURN_ERROR)) > 0.78539819f) {
                turnScale = 0.0f;
            }
            playerGunTurnWalk_Metropolis(p);
        }
    }

    playerRefreshMovementTweakerTargets_Metropolis(p);
    playerWalkPostTweakerRefreshNoop_Metropolis(p);

    if (p[P_STRAFE_LATCH] != 0) {
        t = 0.12082000f
            - fabsf(*(float *)(p + P_TURN_ERROR)) * 0.091700003f / 3.1415927f;
        if (t < 0.0f) {
            t = 0.0f;
        }
        if (t < *(float *)(p + P_THRUST_LEN)) {
            *(float *)(p + P_THRUST_LEN) = t;
        }

        t = 2.6180000f - *(float *)(p + P_TURN_ERROR);
        if (t > 1.0f) {
            t = 1.0f;
        }
        if (t < 0.2f) {
            t = 0.2f;
        }
        *(float *)(p + P_THRUST_LEN) *= t;
    }

    if (*(float *)(p + P_THRUST_MUL) < 0.75f
        && fabsf(*(float *)(p + P_TURN_ERROR)) > 0.61086524f) {
        t = 1.0f - fabsf(*(float *)(p + P_TURN_ERROR)) * 0.40000001f;
        if (t < 0.0f) {
            t = 0.0f;
        }
        *(float *)(p + P_THRUST_LEN) *= t;
    }

    playerDampMovementAssistScalar_Metropolis(
        p, turnScale * 0.010256000f,
        p[P_STRAFE_LATCH] ? 0.0047170003f : 0.0083333338f);

    if (p[P_WALK_LATCH] == 0 && !walkAssistGauntlet(p)) {
        if (p[P_SPACE_MODE] == 0 && !walkAssistGauntlet(p)) {
            playerConvertThrustToMotion_Metropolis(p, *(float *)(p + P_SAVED_YAW));
        } else if (!walkAssistGauntlet(p)) {
            playerNormalizeMotionToThrustScalar_Metropolis(
                p, (const float *)(p + P_SAVED_XFORM));
        } else {
            playerNormalizeMotionToThrustScalar_Metropolis(
                p, (const float *)(p + P_THRUST_DIR));
        }
    } else {
        playerConvertThrustToMotion_Metropolis(p, 100000.0f);
    }

    playerClipVelocityAgainstForwardContact_Metropolis(p, 0);

    if (*(short *)(p + P_STANCE_BLOCK) != 0) {
        playerScaleMovementVectorIfAllowed_Metropolis(p, 5.0f, 0.2f,
                                                      0.34999999f);
    }

    if (*(short *)(p + P_STANCE_LIMIT) != 0) {
        playerSubtractMovementSpaceVerticalOffset_Metropolis(
            p, (const float *)(p + P_SPACE_VEC), (float *)(p + 352),
            0.0069444445f);
        playerApplyEdgeMotionNudge_Metropolis(p);
    } else {
        playerSubtractMovementSpaceVerticalOffset_Metropolis(
            p, (const float *)(p + P_SPACE_VEC), (float *)(p + P_SPACE_VEC),
            0.015000001f);
    }
}
