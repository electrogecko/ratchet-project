/* shelf-compile-profile: g8_opt_stack */

/* Shared scalar angle, easing, spring, spherical, and quaternion primitives
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"


extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);
extern float angleSubWrapPi_Metropolis(float lhs, float rhs);
extern float angleAddWrapPi_Metropolis(float lhs, float rhs);
extern void vecScale_Metropolis(
    float scale, float *out, const float *in);
extern void quatFromAxisAngle_Metropolis(
    float angle, float *outQuaternion, int axis);
extern void quatMultiply_Metropolis(
    float *out, const float *left, const float *right);
extern float normalizeAngleSigned_Metropolis(
    float target, float current, int direction);

/* angleWrapPi_Metropolis  22 instructions
 * contract : reduce one angle to the half-open -pi..pi interval
 * confidence: high
 * matchable: NO -- mechanical retail classes: trapping-arithmetic:add; evidence: Trapping arithmetic — NO
 * risks    : retail extracts the scaled float's raw sign bit (including -0/NaN),
 *            uses trunc.w.s, and combines sign/truncation with trapping integer add
 *
 * ## THIS IS FLOOR-BY-TRUNCATION-PLUS-RAW-SIGN, NOT GHIDRA'S FCSR ROUND/FLOOR BRANCH
 */

extern float angleWrapPi_Metropolis(float angle);
extern void vecFromSphericalAngles_Metropolis( float radius, float azimuth, float elevation, float *out);
extern float easeCosinePulse_Metropolis(float start, float end, float blend);
extern float easeAngleBlend3_Metropolis( float startAngle, float secondAngle, float blend);
extern void quatFromEulerXYZ_Metropolis(float *out, const float *euler);
extern void springVelocityStepClamped_Metropolis( float error, float springGain, float damping, float maxVelocity, float *velocity);
extern float dampFloatTowardTargetWithSnap_Metropolis( float target, float springGain, float damping, float maxVelocity, float *value, float *velocity);
extern void quatSineHalfAngle_Metropolis( float angle, float *outQuaternion, const float *axis);

void normalizeAngleToTarget_Metropolis(
    float targetAngle, float maxStep, float *value, int direction)
{
    float delta = normalizeAngleSigned_Metropolis(
        targetAngle, *value, direction);

    if (delta > maxStep)
        delta = maxStep;
    else if (delta < -maxStep)
        delta = -maxStep;
    *value = angleAddWrapPi_Metropolis(*value, delta);
    (void)normalizeAngleSigned_Metropolis(
        targetAngle, *value, direction);
}
