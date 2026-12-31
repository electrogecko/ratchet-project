// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
static inline float fabsf_inline(float x)
{
    float r;
    __asm__ ("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

extern float angleSubWrapPi_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);

float cameraEaseAngleSpring_Metropolis(float cur, float target, float k, float damp, float *vel, float maxVel)
{
    float diff = angleSubWrapPi_Metropolis(target, cur);
    *vel += k * diff - damp * *vel;
    if (maxVel != 0.0f)
    {
        if (*vel > maxVel)
        {
            *vel = maxVel;
        }
        else if (*vel < -maxVel)
        {
            *vel = -maxVel;
        }
    }
    if (*vel > fabsf_inline(diff))
    {
        *vel = fabsf_inline(diff);
    }
    else if (*vel < -fabsf_inline(diff))
    {
        *vel = -fabsf_inline(diff);
    }
    return angleAddWrapPi_Metropolis(cur, *vel);
}
