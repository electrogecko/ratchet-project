/* Scalar, angular, and vector camera spring easing
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern float angleSubWrapPi_Metropolis(float target, float current);  /* 0x452f50 */
extern float angleAddWrapPi_Metropolis(float angle, float delta);     /* 0x452f08 */

extern int *g_activeCameraCount;      /* 0x2412a0 -- pointer */
extern int g_cameraTimingScaleMode;   /* 0x24129c */

#define CAMERA_STATE 0x0070

/* cameraEaseScalarSpring  60 instructions
 * contract : ($4=float *velocity,
 *             $f12=current, $f13=target, $f14=rate, $f15=damping, $f16=maxSpeed) -> $f0
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : timing globals' descriptive names are inferred; their condition and math are exact
 *
 * ## RATE SCALING APPLIES ONLY TO THE SCALAR HELPER
 *
 * When `*0x2412a0 >= 2` and `0x24129c == 1`, retail replaces rate with
 * `(rate*60)/30`; a nonzero maximum speed receives the same scaling. The angle sibling does not
 * perform this adjustment. Preserve the multiply then divide rather than folding it to `*2` for
 * eventual floating-point instruction matching.
 *
 * Velocity integrates `rate*(target-current) - damping*velocity`, is first clamped to the
 * optional maximum speed, then always clamped to `+/-abs(target-current)` to prevent overshoot.
 * A zero maximum disables only the first clamp.
 */
float cameraEaseScalarSpring_Metropolis(
    float *velocity, float current, float target,
    float rate, float damping, float maxSpeed)
{
    float delta = target - current;
    float limit = maxSpeed;
    float v;
    float remaining;

    if (*g_activeCameraCount >= 2 && g_cameraTimingScaleMode == 1) {
        rate = (rate * 60.0f) / 30.0f;
        if (limit != 0.0f) limit = (limit * 60.0f) / 30.0f;
    }

    v = *velocity;
    v = v + (rate * delta - damping * v);
    *velocity = v;

    if (limit != 0.0f) {
        if (v > limit) *velocity = limit;
        else if (v < -limit) *velocity = -limit;
    }

    v = *velocity;
    remaining = __builtin_fabsf(delta);
    if (v > remaining) *velocity = remaining;
    else if (v < -remaining) *velocity = -remaining;
    return current + *velocity;
}

/* cameraEaseAngleSpring  58 instructions
 * contract : ($4=float *velocity,
 *             $f12=current, $f13=target, $f14=rate, $f15=damping, $f16=maxSpeed) -> $f0
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Computes the wrapped target-minus-current error, applies the same two velocity clamps as the
 * scalar helper, then returns `angleAddWrapPi(current, velocity)`. Unlike the scalar helper it
 * never consults or applies the timing-mode scale. The first wrap call receives target in `$f12`
 * and current in `$f13`; the final wrap call receives current then the clamped velocity.
 */
float cameraEaseAngleSpring_Metropolis(
    float *velocity, float current, float target,
    float rate, float damping, float maxSpeed)
{
    float error = angleSubWrapPi_Metropolis(target, current);
    float v = *velocity;
    float remaining;

    v = v + (rate * error - damping * v);
    *velocity = v;

    if (maxSpeed != 0.0f) {
        if (v > maxSpeed) *velocity = maxSpeed;
        else if (v < -maxSpeed) *velocity = -maxSpeed;
    }

    remaining = __builtin_fabsf(error);
    v = *velocity;
    if (v > remaining) *velocity = remaining;
    else if (v < -remaining) *velocity = -remaining;
    return angleAddWrapPi_Metropolis(current, *velocity);
}

/* cameraEaseVector3  47 instructions
 * contract : ($4=void *cameraCtx, $5=Vec4 *current, $6=const Vec4 *target,
 *             $f12=rate, $f13=damping, $f14=maxSpeed) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : camera state pointer is trusted without a null check
 *
 * Applies the scalar helper to XYZ in order, using persistent velocities at state
 * `+0x120/+0x124/+0x128`. The context state pointer and three float parameters are snapshotted
 * before the first call. Vector W is deliberately untouched. Ghidra omitted the target-vector
 * integer lane and represented only the first of the three independent float arguments.
 */
void cameraEaseVector3_Metropolis(
    void *cameraCtxPtr, Vec4 *current, const Vec4 *target,
    float rate, float damping, float maxSpeed)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    unsigned char *state = *(unsigned char **)(cameraCtx + CAMERA_STATE);

    current->x = cameraEaseScalarSpring_Metropolis(
        (float *)(state + 0x120), current->x, target->x, rate, damping, maxSpeed);
    current->y = cameraEaseScalarSpring_Metropolis(
        (float *)(state + 0x124), current->y, target->y, rate, damping, maxSpeed);
    current->z = cameraEaseScalarSpring_Metropolis(
        (float *)(state + 0x128), current->z, target->z, rate, damping, maxSpeed);
}
