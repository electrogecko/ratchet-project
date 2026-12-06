/* Shared scalar angle, easing, spring, spherical, and quaternion primitives
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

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
float angleWrapPi_Metropolis(float angle)
{
    union {
        float value;
        unsigned int bits;
    } scaledBits;
    float scaled = angle * 0.15915494f + 0.5f;
    int whole = (int)scaled;
    int sign;

    scaledBits.value = scaled;
    sign = -(int)(scaledBits.bits >> 31);
    whole += sign;
    return ((scaled - (float)whole) - 0.5f) * 6.2831855f;
}

/* vecFromSphericalAngles_Metropolis  36 instructions
 * contract : write xyz from radius, azimuth, and elevation while leaving w untouched
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : trig call order is cos(elevation), cos(azimuth), sin(azimuth),
 *            then sin(elevation), and is observable to non-pure replacements
 *
 * ## A0 IS OUTPUT WHILE F12/F13/F14 ARE RADIUS/AZIMUTH/ELEVATION
 */
void vecFromSphericalAngles_Metropolis(
    float radius, float azimuth, float elevation, float *out)
{
    float cosElevation = vaFastCosf_Metropolis(elevation);
    float cosAzimuth = vaFastCosf_Metropolis(azimuth);

    out[0] = cosAzimuth * radius * cosElevation;
    out[1] = vaFastSinf_Metropolis(azimuth) * radius * cosElevation;
    out[2] = vaFastSinf_Metropolis(elevation) * radius;
}

/* easeCosinePulse_Metropolis  37 instructions
 * contract : cosine-interpolate start to end, with exact zero/one endpoint fast paths
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : NaN blend takes the cosine arm; extrapolation outside zero..one is allowed
 *
 * ## GHIDRA LOST THE FLOAT RETURN AND MIS-TYPED THE THREE INDEPENDENT FLOAT LANES
 */
float easeCosinePulse_Metropolis(float start, float end, float blend)
{
    float weight;

    if (blend == 0.0f)
        return start;
    if (blend == 1.0f)
        return end;
    weight = (1.0f - vaFastCosf_Metropolis(blend * 3.1415927f)) * 0.5f;
    return start + (end - start) * weight;
}

/* easeAngleBlend3_Metropolis  31 instructions
 * contract : cosine-interpolate from start to second angle along their wrapped delta
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : unlike scalar cosine easing, this routine has no zero/one fast paths
 *
 * ## WRAP DELTA FIRST, SCALE IT BY COSINE WEIGHT, THEN WRAP THE FINAL SUM
 */
float easeAngleBlend3_Metropolis(
    float startAngle, float secondAngle, float blend)
{
    float delta = angleSubWrapPi_Metropolis(secondAngle, startAngle);
    float weight =
        (1.0f - vaFastCosf_Metropolis(blend * 3.1415927f)) * 0.5f;

    return angleAddWrapPi_Metropolis(startAngle, delta * weight);
}

/* quatFromEulerXYZ_Metropolis  37 instructions
 * contract : build axis quaternions from xyz Euler lanes and multiply X*Y*Z
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : multiplication order and in-place second multiply are significant
 *
 * ## AXIS HELPERS RUN 0,1,2; OUTPUT FIRST RECEIVES QX*QY, THEN OUTPUT*QZ
 */
void quatFromEulerXYZ_Metropolis(float *out, const float *euler)
{
    float axisX[4];
    float axisY[4];
    float axisZ[4];

    quatFromAxisAngle_Metropolis(euler[0], axisX, 0);
    quatFromAxisAngle_Metropolis(euler[1], axisY, 1);
    quatFromAxisAngle_Metropolis(euler[2], axisZ, 2);
    quatMultiply_Metropolis(out, axisX, axisY);
    quatMultiply_Metropolis(out, out, axisZ);
}

/* springVelocityStepClamped_Metropolis  44 instructions
 * contract : clamp velocity to error, apply spring/damping, optionally clamp
 *            maximum speed, then clamp to the error again
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : maximum-speed limiting is enabled only for strictly positive max;
 *            ordered comparisons preserve NaN lanes rather than sanitizing them
 *
 * ## ERROR CLAMP HAPPENS BOTH BEFORE AND AFTER THE VELOCITY INTEGRATION
 */
void springVelocityStepClamped_Metropolis(
    float error, float springGain, float damping,
    float maxVelocity, float *velocity)
{
    float limit = fabsf(error);
    float value = *velocity;

    if (value > limit)
        value = limit;
    else if (value < -limit)
        value = -limit;
    value += springGain * error - damping * value;
    *velocity = value;

    if (maxVelocity > 0.0f) {
        if (value > maxVelocity)
            *velocity = maxVelocity;
        else if (value < -maxVelocity)
            *velocity = -maxVelocity;
    }

    value = *velocity;
    if (value > limit)
        *velocity = limit;
    else if (value < -limit)
        *velocity = -limit;
}

/* dampFloatTowardTargetWithSnap_Metropolis  39 instructions
 * contract : spring velocity toward target, advance value, and snap when the
 *            remaining error is below one percent of max velocity
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : maxVelocity also supplies the snap scale; nonpositive/NaN values
 *            disable the strict positive-threshold snap naturally
 *
 * ## A0/A1 ARE VALUE/VELOCITY; F12-F15 ARE TARGET/GAIN/DAMPING/MAX VELOCITY
 */
float dampFloatTowardTargetWithSnap_Metropolis(
    float target, float springGain, float damping, float maxVelocity,
    float *value, float *velocity)
{
    float remaining;

    springVelocityStepClamped_Metropolis(
        target - *value, springGain, damping, maxVelocity, velocity);
    *value += *velocity;
    remaining = target - *value;
    if (fabsf(remaining) < maxVelocity * 0.01f) {
        *value = target;
        *velocity = 0.0f;
        return *velocity;
    }
    return remaining;
}

/* normalizeAngleToTarget_Metropolis  38 instructions
 * contract : clamp a direction-aware wrapped target delta, advance the angle,
 *            then repeat normalization with the result deliberately discarded
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : maxStep is not absolutized; negative/NaN bounds retain retail's
 *            ordered-comparison selection behavior
 *
 * ## THE SECOND NORMALIZATION CALL IS REAL DEAD WORK, NOT A DECOMPILER DUPLICATE
 */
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

/* quatSineHalfAngle_Metropolis  25 instructions
 * contract : scale an axis by sin(angle/2), then overwrite quaternion w with cosine
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : vector scale sees all four source lanes even though output w is replaced
 *
 * ## SINE CALL/PARTIAL QUATERNION PRECEDES THE COSINE CALL
 */
void quatSineHalfAngle_Metropolis(
    float angle, float *outQuaternion, const float *axis)
{
    float halfAngle = angle * 0.5f;

    vecScale_Metropolis(
        vaFastSinf_Metropolis(halfAngle), outQuaternion, axis);
    outQuaternion[3] = vaFastCosf_Metropolis(halfAngle);
}
