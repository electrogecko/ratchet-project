// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern float normalizeAngleSigned_Metropolis(float, float, int);
extern void springVelocityStepClamped_Metropolis(float *, float, float, float, float);
extern float angleAddWrapPi_Metropolis(float, float);

float springAngleToTarget_Metropolis(float *angle, float *velocity, float target, float stiffness, float damping, float limit, int mode)
{
    float delta;

    /* Automatic direction only forces wrapping for opposite signs. */
    if (mode == 2) {
        if ((target > 0 && *angle < 0) || (target < 0 && *angle > 0))
            mode = target < 0 ? -1 : 1;
        else
            mode = 0;
    }
    delta = normalizeAngleSigned_Metropolis(target, *angle, mode);
    springVelocityStepClamped_Metropolis(velocity, delta, stiffness, damping, limit);
    *angle = angleAddWrapPi_Metropolis(*angle, *velocity);
    delta = normalizeAngleSigned_Metropolis(target, *angle, mode);
    /* Snap to the target below one percent of the velocity limit. */
    if (__builtin_fabsf(delta) < limit * 0.01f) {
        *angle = target;
        *velocity = 0;
        return 0;
    }
    return delta;
}
