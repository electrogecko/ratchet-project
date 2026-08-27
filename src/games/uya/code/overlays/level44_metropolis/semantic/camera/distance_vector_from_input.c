/* Standard-follow distance-vector rotation from horizontal/vertical input
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern float cameraEaseScalarSpring_Metropolis(
    float *velocity, float current, float target,
    float rate, float damping, float maxSpeed); /* 0x43a1a8 */
extern void vecRotateAroundAxis_Metropolis(
    float angle, Vec4 *out, const Vec4 *in, const Vec4 *axis); /* 0x452ce0 */
extern float vecDot3_Metropolis(const float *a, const float *b); /* 0x451fb0 */
extern float vecLength_Metropolis(const float *v); /* 0x451ff0 */
extern void vecCross_Metropolis(Vec4 *out, const Vec4 *a, const Vec4 *b); /* 0x451fd8 */
extern void vecNormalizeToLength_Metropolis(
    float length, Vec4 *out, const Vec4 *in); /* 0x4521a0 */
extern float vaFastArcTan_Metropolis(float y, float x); /* 0x452570 */
extern float angleAddWrapPi_Metropolis(float angle, float delta); /* 0x452f08 */
extern float angleSubWrapPi_Metropolis(float target, float current); /* 0x452f50 */

extern int *g_activeCameraCount;           /* pointer at 0x2412a0 */
extern int g_cameraTimingScaleMode;        /* 0x24129c */
extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern float g_cameraAngularSteps[];       /* 0x247da0 */

/* cameraUpdateDistanceVectorFromInput  273 instructions
 * contract : ($4=void *cameraCtx, $f12=horizontal, $f13=vertical) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : vector-field semantic names remain inferred; arithmetic and axes are exact
 *
 * ## GHIDRA LOST THE CONTEXT INTEGER LANE AND MULTIPLE FLOAT LANES
 *
 * Horizontal state `+0x1e0` springs toward `$f12` with rate/damping 2/4 and no maximum. Its
 * output multiplies state scale `+0x1f4`, doubled as `(value*60)/30` only with at least two active
 * cameras and timing-scale mode one, then writes `+0x1b4`. Exactly-zero original horizontal input
 * rotates distance vector `+0x180` by fallback angle `+0x200`; otherwise `+0x1b4` is used.
 *
 * Vertical input has a +/-0.3 deadzone and outer scale 1.4285715. State `+0x1e8` springs toward
 * that target with rate/damping 2/4. Maximum step is 0.01 while returning toward zero or moving
 * in the same direction with smaller magnitude; otherwise it is 0.02. The smoothed value scales
 * by 0.6981317 to become desired pitch.
 *
 * Current pitch is `atan2(length(distance), dot(distance, block+0x80))`; Ghidra omitted the dot
 * lane. A normalized cross axis is built. Rotation `+0x1b8` moves current pitch toward desired by
 * at most `0x247da0[timingScaleMode]`, except state short `+0x248 < 0` suppresses the downward arm.
 * When the desired pitch is negative, state short `+0x22` is set. The final rotation uses the
 * cross axis and leaves that short uncleared on nonnegative frames.
 */
void cameraUpdateDistanceVectorFromInput_Metropolis(
    void *cameraCtxPtr, float horizontal, float vertical)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    unsigned char *state = *(unsigned char **)(cameraCtx + 0x70);
    int playerIndex = *(int *)(cameraCtx + 0x94);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    Vec4 *distance = (Vec4 *)(state + 0x180);
    const Vec4 *forwardAxis = (const Vec4 *)(block + 0x80);
    Vec4 pitchAxis;
    float horizontalScale = *(float *)(state + 0x1F4);
    float verticalTarget;
    float maxVerticalStep;
    float desiredPitch;
    float currentPitch;
    float dot;
    float length;
    float angularStep = g_cameraAngularSteps[g_cameraTimingScaleMode];

    *(float *)(state + 0x1E0) = cameraEaseScalarSpring_Metropolis(
        (float *)(state + 0x1E4), *(float *)(state + 0x1E0), horizontal,
        2.0f, 4.0f, 0.0f);
    if (*g_activeCameraCount >= 2 && g_cameraTimingScaleMode == 1)
        horizontalScale = (horizontalScale * 60.0f) / 30.0f;
    *(float *)(state + 0x1B4) =
        horizontalScale * *(float *)(state + 0x1E0);

    if (vertical < -0.3f)
        verticalTarget = (vertical + 0.3f) * 1.4285715f;
    else if (vertical > 0.3f)
        verticalTarget = (vertical - 0.3f) * 1.4285715f;
    else
        verticalTarget = 0.0f;

    if (verticalTarget == 0.0f ||
        (__builtin_fabsf(verticalTarget) < __builtin_fabsf(*(float *)(state + 0x1E8)) &&
         ((verticalTarget > 0.0f && *(float *)(state + 0x1E8) > 0.0f) ||
          (verticalTarget < 0.0f && *(float *)(state + 0x1E8) < 0.0f))))
        maxVerticalStep = 0.01f;
    else
        maxVerticalStep = 0.02f;

    *(float *)(state + 0x1E8) = cameraEaseScalarSpring_Metropolis(
        (float *)(state + 0x1EC), *(float *)(state + 0x1E8), verticalTarget,
        2.0f, 4.0f, maxVerticalStep);
    desiredPitch = *(float *)(state + 0x1E8) * 0.6981317f;

    vecRotateAroundAxis_Metropolis(
        (horizontal == 0.0f) ? *(float *)(state + 0x200) : *(float *)(state + 0x1B4),
        distance, distance, forwardAxis);

    dot = vecDot3_Metropolis((float *)distance, (float *)forwardAxis);
    length = vecLength_Metropolis((float *)distance);
    vecCross_Metropolis(&pitchAxis, forwardAxis, distance);
    vecNormalizeToLength_Metropolis(1.0f, &pitchAxis, &pitchAxis);
    currentPitch = vaFastArcTan_Metropolis(length, dot);

    if (__builtin_fabsf(currentPitch) < __builtin_fabsf(desiredPitch) &&
        maxVerticalStep == 0.01f)
        *(float *)(state + 0x1E8) = currentPitch / 0.6981317f;

    if (currentPitch < desiredPitch) {
        float advanced = angleAddWrapPi_Metropolis(currentPitch, angularStep);
        if (advanced <= desiredPitch)
            *(float *)(state + 0x1B8) = angularStep;
        else
            *(float *)(state + 0x1B8) =
                angleSubWrapPi_Metropolis(desiredPitch, currentPitch);
    } else if (currentPitch > desiredPitch) {
        if (*(short *)(state + 0x248) < 0) {
            *(float *)(state + 0x1B8) = 0.0f;
        } else {
            float advanced = angleAddWrapPi_Metropolis(currentPitch, -angularStep);
            if (advanced >= desiredPitch)
                *(float *)(state + 0x1B8) = -angularStep;
            else
                *(float *)(state + 0x1B8) =
                    angleSubWrapPi_Metropolis(desiredPitch, currentPitch);
        }
    } else {
        *(float *)(state + 0x1B8) = 0.0f;
    }

    if (desiredPitch < 0.0f)
        *(short *)(state + 0x22) = 1;
    vecRotateAroundAxis_Metropolis(
        *(float *)(state + 0x1B8), distance, distance, &pitchAxis);
}
