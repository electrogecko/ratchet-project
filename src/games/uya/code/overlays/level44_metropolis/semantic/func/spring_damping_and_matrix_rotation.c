/* Shared spring/damping integrators and matrix rotation extraction.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"
#include <math.h>

extern float dampFloatTowardTarget_Metropolis(
    float *value, float target, float maxStep);
extern float normalizeAngleSigned_Metropolis(
    float target, float current, int direction);
extern void normalizeAngleToTarget_Metropolis(
    float target, float maxStep, float *value, int direction);
extern void springVelocityStepClamped_Metropolis(
    float error, float springGain, float damping,
    float maxVelocity, float *velocity);
extern float angleAddWrapPi_Metropolis(float lhs, float rhs);
extern float vecLength3_Metropolis(const float *vector);
extern float vaFastArcTan_Metropolis(float y, float x);
extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);

static int springChooseCrossZeroDirection(
    float target, float current, int direction)
{
    if (direction != 2)
        return direction;
    if ((0.0f < target && current < 0.0f) ||
        (target < 0.0f && 0.0f < current))
        return target < 0.0f ? -1 : 1;
    return 0;
}

/* springFloatToTarget_Metropolis  106 instructions
 * contract : integrate a scalar toward target with separate drive/brake steps and cap
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : zero/negative braking, negative displacement sqrt, and NaNs retain retail
 *            divide/sqrt/ordered-comparison behavior rather than being sanitized
 *
 * ## GHIDRA LOST F14 AND F15: FOUR FLOAT LANES PRECEDE A0/A1
 * Opposing velocity is moved by brakingStep. Otherwise velocity-squared braking
 * distance chooses zero damping (brakingStep or 1.1x), or sqrt(2*brakingStep*delta)
 * capped by maxVelocity and approached by springStep. Crossing the remaining absolute
 * delta snaps value to target and returns the pre-step delta; otherwise velocity is
 * integrated and returned.
 */
float springFloatToTarget_Metropolis(
    float target, float springStep, float brakingStep, float maxVelocity,
    float *value, float *velocity)
{
    float delta = target - *value;
    float speed = *velocity;

    if (speed == 0.0f && delta == 0.0f)
        return 0.0f;
    if (!(0.0f <= speed * delta)) {
        if (speed < 0.0f)
            speed += brakingStep;
        else
            speed -= brakingStep;
        *velocity = speed;
        *value += speed;
        return *velocity;
    }

    {
        float absoluteDelta = fabsf(delta);
        float brakingDistance = ((speed * speed) / brakingStep) * 0.5f;

        if (absoluteDelta < brakingDistance) {
            float step = brakingStep;

            if (!(brakingDistance < absoluteDelta + fabsf(speed)))
                step = brakingStep * 1.1f;
            dampFloatTowardTarget_Metropolis(velocity, 0.0f, step);
        } else {
            float desiredSpeed = sqrtf((brakingStep + brakingStep) * delta);

            if (maxVelocity < desiredSpeed)
                desiredSpeed = maxVelocity;
            if (delta < 0.0f)
                desiredSpeed = -desiredSpeed;
            dampFloatTowardTarget_Metropolis(
                velocity, desiredSpeed, springStep);
        }

        if (fabsf(*velocity) < absoluteDelta) {
            *value += *velocity;
            return *velocity;
        }
        *value = target;
        return delta;
    }
}

/* springAngleToTarget_Metropolis  87 instructions
 * contract : spring a wrapped angle and snap below one percent of max velocity
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : direction two selects a forced long route only across strict zero signs;
 *            nonpositive/NaN max velocity naturally disables the strict snap
 *
 * ## F12-F15 ARE TARGET/GAIN/DAMPING/MAX; A0/A1/A2 ARE ANGLE/VELOCITY/DIRECTION
 */
float springAngleToTarget_Metropolis(
    float target, float springGain, float damping, float maxVelocity,
    float *angle, float *velocity, int direction)
{
    float remaining;

    direction = springChooseCrossZeroDirection(target, *angle, direction);
    remaining = normalizeAngleSigned_Metropolis(
        target, *angle, direction);
    springVelocityStepClamped_Metropolis(
        remaining, springGain, damping, maxVelocity, velocity);
    *angle = angleAddWrapPi_Metropolis(*angle, *velocity);
    remaining = normalizeAngleSigned_Metropolis(
        target, *angle, direction);
    if (fabsf(remaining) < maxVelocity * 0.01f) {
        *angle = target;
        *velocity = 0.0f;
        return *velocity;
    }
    return remaining;
}

/* springAngleToTargetWithClamp_Metropolis  149 instructions
 * contract : run the braking-distance scalar integrator in wrapped-angle space
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the sqrt operand is the signed wrapped delta; NaNs and invalid rates
 *            deliberately flow through ordered branches and angle normalization
 *
 * This variant uses the same direction-two crossing rule as the compact spring, but
 * explicitly computes braking distance. Acceleration approaches a direction-zero
 * normalized target velocity by springStep; braking approaches zero by brakingStep or
 * 1.1x. A velocity whose magnitude reaches the remaining delta snaps the angle.
 */
float springAngleToTargetWithClamp_Metropolis(
    float target, float springStep, float brakingStep, float maxVelocity,
    float *angle, float *velocity, int direction)
{
    float delta;
    float speed;

    direction = springChooseCrossZeroDirection(target, *angle, direction);
    delta = normalizeAngleSigned_Metropolis(target, *angle, direction);
    speed = *velocity;
    if (speed == 0.0f && delta == 0.0f)
        return 0.0f;

    if (0.0f <= speed * delta) {
        float absoluteDelta = fabsf(delta);
        float brakingDistance = ((speed * speed) / brakingStep) * 0.5f;

        if (absoluteDelta < brakingDistance) {
            float step = brakingStep;

            if (!(brakingDistance < absoluteDelta + fabsf(speed)))
                step = brakingStep * 1.1f;
            dampFloatTowardTarget_Metropolis(velocity, 0.0f, step);
        } else {
            float desiredSpeed = sqrtf((brakingStep + brakingStep) * delta);

            if (maxVelocity < desiredSpeed)
                desiredSpeed = maxVelocity;
            if (delta < 0.0f)
                desiredSpeed = -desiredSpeed;
            normalizeAngleToTarget_Metropolis(
                desiredSpeed, springStep, velocity, 0);
        }
        if (!(fabsf(*velocity) < absoluteDelta)) {
            *angle = target;
            return delta;
        }
    } else {
        speed = *velocity;
        if (speed < 0.0f)
            speed += brakingStep;
        else
            speed -= brakingStep;
        *velocity = speed;
    }

    *angle = angleAddWrapPi_Metropolis(*angle, *velocity);
    return *velocity;
}

/* dampSignedFloatTowardTarget_Metropolis  116 instructions
 * contract : damp a signed scalar toward target with braking-distance snap and cap
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a zero target may cross through zero without clamping; invalid rates,
 *            signed sqrt, and unordered comparisons intentionally retain retail results
 *
 * ## THE REAL ABI HAS FOUR FLOATS, NOT GHIDRA'S TARGET/RATE PAIR
 * Same-sign nonzero values use braking distance and capped sqrt target speed. Opposite
 * signs (and unordered products) step the value directly toward zero by brakingStep,
 * then clamp only if it overshoots a strictly positive or negative target.
 */
void dampSignedFloatTowardTarget_Metropolis(
    float target, float springStep, float brakingStep, float maxVelocity,
    float *value)
{
    float current = *value;

    if (target == 0.0f && current == 0.0f)
        return;
    if (0.0f <= current * target && target != 0.0f) {
        float absoluteTarget = fabsf(target);
        float brakingDistance = ((current * current) / brakingStep) * 0.5f;

        if (absoluteTarget < brakingDistance) {
            float step = brakingStep;

            if (!(brakingDistance < absoluteTarget + fabsf(current)))
                step = brakingStep * 1.1f;
            dampFloatTowardTarget_Metropolis(value, 0.0f, step);
        } else {
            float desired = sqrtf((brakingStep + brakingStep) * target);

            if (maxVelocity < desired)
                desired = maxVelocity;
            if (target < 0.0f)
                desired = -desired;
            dampFloatTowardTarget_Metropolis(value, desired, springStep);
        }
        if (!(fabsf(*value) < absoluteTarget))
            *value = target;
        return;
    }

    if (current < 0.0f)
        current += brakingStep;
    else
        current -= brakingStep;
    *value = current;
    if (target < 0.0f) {
        if (current < target)
            *value = target;
    } else if (0.0f < target && target < current) {
        *value = target;
    }
}

/* matrixExtractEulerLikeRotation_Metropolis  102 instructions
 * contract : extract the retail three-angle orientation from a matrix basis
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : degenerate/non-finite bases retain fast-atan and ordered epsilon behavior;
 *            input is read with the retail flattened 4-float row stride
 *
 * Output Y is atan2(length(first xyz), -m02); Z is atan2(m00,m01). Z then
 * removes rotation from m10/m11, Y optionally removes m12, and X is atan2 of
 * the surviving planar magnitude versus the transformed m12 lane. A negative
 * intermediate m11 selects the +/-pi supplementary X angle.
 */
void matrixExtractEulerLikeRotation_Metropolis(
    const float *matrix, float *rotation)
{
    float transformed10;
    float transformed11;
    float transformed12;
    float angle;

    rotation[1] = vaFastArcTan_Metropolis(
        vecLength3_Metropolis(matrix), -matrix[2]);
    rotation[2] = vaFastArcTan_Metropolis(matrix[0], matrix[1]);

    if (1.0e-5f < fabsf(rotation[2])) {
        float cosine = vaFastCosf_Metropolis(-rotation[2]);
        float sine = vaFastSinf_Metropolis(-rotation[2]);

        transformed11 = sine * matrix[4] + cosine * matrix[5];
        transformed10 = cosine * matrix[4] - sine * matrix[5];
    } else {
        transformed10 = matrix[4];
        transformed11 = matrix[5];
    }

    transformed12 = matrix[6];
    if (1.0e-5f < fabsf(rotation[1])) {
        float cosine = vaFastCosf_Metropolis(-rotation[1]);
        float sine = vaFastSinf_Metropolis(-rotation[1]);
        float old10 = transformed10;

        transformed10 = cosine * old10 + sine * transformed12;
        transformed12 = -sine * old10 + cosine * transformed12;
    }

    angle = vaFastArcTan_Metropolis(
        sqrtf(transformed10 * transformed10 +
              transformed11 * transformed11), transformed12);
    rotation[0] = angle;
    if (transformed11 < 0.0f) {
        float halfTurn = angle < 0.0f ? -3.1415927f : 3.1415927f;

        rotation[0] = halfTurn - angle;
    }
}
