/* shelf-compile-profile: g8_opt_stack_ps2eeas_g8 */
static inline float fabsf_inline(float x)
{
    float r;
    __asm__ ("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

extern void springVelocityStepClamped_Metropolis(float *, float, float, float);

float dampFloatTowardTargetWithSnap_Metropolis(float *val, float *vel, float target, float a, float b, float snapScale)
{
    float next;
    float diff;
    springVelocityStepClamped_Metropolis(vel, target - *val, a, b);
    next = *val + *vel;
    *val = next;
    diff = target - next;
    if (fabsf_inline(diff) < snapScale * 0.01f)
    {
        *val = target;
        *vel = 0.0f;
        return *vel;
    }
    return diff;
}
