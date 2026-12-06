/* Hovership pilot-input manipulator quaternion solver
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern unsigned char D_1A5A34[]; /* per-player input profile byte, 0x1a5a34 */
extern int D_1A5AB0[];           /* profile/player inversion table, 0x1a5ab0 */

extern float dampFloatTowardTarget_Metropolis(
    float *value, float target, float maxStep);                /* 0x477d38 */
extern void hovershipUpdateJointEffects_Metropolis(Moby *moby); /* 0x3f1d98 */
extern float angleSubWrapPi_Metropolis(float lhs, float rhs);   /* 0x452f50 */
extern float angleAddWrapPi_Metropolis(float lhs, float rhs);   /* 0x452f08 */
extern void quatFromAxisAngle_Metropolis(
    float angle, float *outQuaternion, int axis);               /* 0x452ba0 */
extern float springAngleToTarget_Metropolis(
    float target, float springGain, float damping, float maxVelocity,
    float *angle, float *velocity, int direction);              /* 0x478318 */
extern void quatFromEulerXYZ_Metropolis(
    float *outQuaternion, const float *euler);                  /* 0x476d28 */

typedef struct HovershipQuatQword {
    unsigned int word[4];
} HovershipQuatQword;

static float hovershipClampLean(float value)
{
    if (value > 0.5f)
        value = 0.5f;
    if (value < -0.6f)
        value = -0.6f;
    return value;
}

/* hovershipUpdateManipulatorQuats_Metropolis  273 instructions
 * contract : map active-pilot inputs into sprung manipulator quaternions and effect placement
 * confidence: high
 * matchable: NO -- retail copies the final quaternion with aligned R5900 lq/sq
 * risks    : pilot fields and the per-player inversion table are named by observed use only
 *
 * ## THREE INPUTS DRIVE DIFFERENT MIXES, AND ONLY ONE USES THE INVERSION TABLE
 *
 * Pilot +0x110 drives one-sided left/right lean and contributes 0.3 to the yaw target.
 * +0x114 adds the same signed lean to both sides: positive uses +0.5, negative uses -0.6.
 * The float at `*(pilot+0x2534)+0x100` drives opposing left/right coefficients and contributes
 * another 0.3 to yaw. Only that third input is sign-flipped by the table at 0x1a5ab0; profile
 * byte zero forcibly selects +1 even if the indexed table word is nonzero.
 *
 * ## A POSITIVE PILOT +0X320 SHORT SUPPRESSES ALL THREE INPUTS
 *
 * Retail independently reloads child +0x2d8 and repeats child/pilot null tests before the
 * second and third input gates. The first nonnull-pilot path itself contains a redundant second
 * `bnez` after an earlier null branch; its delay slot loads pilot +0x2534. These reloads and the
 * duplicated test are preserved conceptually because callbacks or later matching work may make
 * their ordering observable.
 *
 * ## NULL CHILD AND NULL PILOT TAKE DIFFERENT PATHS
 *
 * A null child skips joint effects and leaves all three targets zero. A nonnull child with no
 * pilot damps pvar +0x390 toward 0.043633234 by 0.0024240685, still emits joint effects, then
 * builds neutral target quaternions. A live pilot does not run that damping call.
 *
 * ## GHIDRA DROPPED ANGLE OPERANDS AND SPRING LANES
 *
 * +0x388 subtract-wraps +0x390 while +0x38c add-wraps the same value before axis-two quaternions.
 * Lean values damp by 0.029088823 into +0x394/+0x39c. The base angle spring targets the negated
 * add-wrap of +0x350 and +0x2b4 with gain 0.02/damping 0.15; yaw uses gain 0.008/damping 0.2.
 * Both use max velocity 0.029088823 and direction zero. Flag +0x3bc swaps lean sides and negates
 * yaw in complementary ways. The Euler quaternion at +0x1a0 is finally qword-copied to +0x1e0.
 */
void hovershipUpdateManipulatorQuats_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *child = *(unsigned char **)(pvars + 0x384);
    float leftTarget = 0.0f;
    float rightTarget = 0.0f;
    float yawTarget = 0.0f;
    const float dampStep = 0.029088823f;

    if (child != 0) {
        unsigned char *pilot = *(unsigned char **)(child + 0x2D8);

        if (pilot == 0) {
            dampFloatTowardTarget_Metropolis(
                (float *)(pvars + 0x390), 0.043633234f, 0.0024240685f);
        } else {
            unsigned char *inputSource;
            float primary;
            float secondary;
            float steering;
            float magnitude;
            float sign = 1.0f;
            int playerIndex;
            unsigned int profile;

            /* Retail's second nonnull test is redundant; its delay slot supplies this load. */
            if (pilot != 0)
                inputSource = *(unsigned char **)(pilot + 0x2534);
            else
                inputSource = 0;

            primary = *(float *)(pilot + 0x110);
            magnitude = fabsf(primary);
            if (*(short *)(pilot + 0x320) > 0)
                primary = 0.0f;
            if (primary > 0.0f)
                rightTarget = magnitude * -0.6f;
            else if (primary < 0.0f)
                leftTarget = magnitude * -0.6f;
            yawTarget = primary * 0.3f;

            child = *(unsigned char **)(pvars + 0x384);
            pilot = *(unsigned char **)(child + 0x2D8);
            secondary = *(float *)(pilot + 0x114);
            if (child != 0 && pilot != 0 && *(short *)(pilot + 0x320) > 0)
                secondary = 0.0f;
            magnitude = fabsf(secondary);
            if (secondary > 0.0f) {
                leftTarget += magnitude * 0.5f;
                rightTarget += magnitude * 0.5f;
            } else if (secondary < 0.0f) {
                leftTarget += magnitude * -0.6f;
                rightTarget += magnitude * -0.6f;
            }

            pilot = *(unsigned char **)(child + 0x2D8);
            playerIndex = *(int *)(pilot + 0x2544);
            profile = D_1A5A34[playerIndex];
            if (profile != 0
                && *(int *)((unsigned char *)D_1A5AB0
                            + playerIndex * 4 + profile * 0x20) != 0)
                sign = -1.0f;
            steering = *(float *)(inputSource + 0x100) * sign;
            if (child != 0 && pilot != 0 && *(short *)(pilot + 0x320) > 0)
                steering = 0.0f;
            magnitude = fabsf(steering);
            if (steering > 0.0f) {
                rightTarget += magnitude * -0.6f;
                leftTarget += magnitude * 0.5f;
            } else if (steering < 0.0f) {
                rightTarget += magnitude * 0.5f;
                leftTarget += magnitude * -0.6f;
            }

            rightTarget = hovershipClampLean(rightTarget);
            leftTarget = hovershipClampLean(leftTarget);
            yawTarget += steering * 0.3f;
            if (yawTarget > 0.3f)
                yawTarget = 0.3f;
            if (yawTarget < -0.3f)
                yawTarget = -0.3f;

            if (*(int *)(pvars + 0x3BC) == 0) {
                float swap = rightTarget;
                rightTarget = leftTarget;
                leftTarget = swap;
            }
        }
        hovershipUpdateJointEffects_Metropolis(moby);
    }

    *(float *)(pvars + 0x388) = angleSubWrapPi_Metropolis(
        *(float *)(pvars + 0x388), *(float *)(pvars + 0x390));
    *(float *)(pvars + 0x38C) = angleAddWrapPi_Metropolis(
        *(float *)(pvars + 0x38C), *(float *)(pvars + 0x390));
    quatFromAxisAngle_Metropolis(
        *(float *)(pvars + 0x388), (float *)(pvars + 0x0A0), 2);
    quatFromAxisAngle_Metropolis(
        *(float *)(pvars + 0x38C), (float *)(pvars + 0x0E0), 2);

    dampFloatTowardTarget_Metropolis(
        (float *)(pvars + 0x394), rightTarget, dampStep);
    dampFloatTowardTarget_Metropolis(
        (float *)(pvars + 0x39C), leftTarget, dampStep);
    quatFromAxisAngle_Metropolis(
        *(float *)(pvars + 0x394), (float *)(pvars + 0x120), 1);
    quatFromAxisAngle_Metropolis(
        *(float *)(pvars + 0x39C), (float *)(pvars + 0x160), 1);

    springAngleToTarget_Metropolis(
        -angleAddWrapPi_Metropolis(
            *(float *)(pvars + 0x350), *(float *)(pvars + 0x2B4)),
        0.02f, 0.15f, dampStep,
        (float *)(pvars + 0x2C4), (float *)(pvars + 0x3A4), 0);
    if (*(int *)(pvars + 0x3BC) != 0)
        yawTarget = -yawTarget;
    springAngleToTarget_Metropolis(
        yawTarget, 0.008f, 0.2f, dampStep,
        (float *)(pvars + 0x2C8), (float *)(pvars + 0x3A8), 0);

    quatFromEulerXYZ_Metropolis(
        (float *)(pvars + 0x1A0), (const float *)(pvars + 0x2C0));
    *(HovershipQuatQword *)(pvars + 0x1E0) =
        *(const HovershipQuatQword *)(pvars + 0x1A0);
}
