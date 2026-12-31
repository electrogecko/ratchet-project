/* shelf-compile-profile: g8_opt_stack_ps2eeas_g8 */
static inline float fabsf_inline(float x)
{
    float r;
    __asm__ ("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

void springVelocityStepClamped_Metropolis(float *vel, float delta, float k, float damp, float maxVel)
{
    float ad = fabsf_inline(delta);
    if (*vel > ad)
    {
        *vel = ad;
    }
    else if (*vel < -ad)
    {
        *vel = -ad;
    }
    *vel += k * delta - damp * *vel;
    if (maxVel > 0.0f)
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
    if (*vel > fabsf_inline(delta))
    {
        *vel = fabsf_inline(delta);
    }
    else if (*vel < -fabsf_inline(delta))
    {
        *vel = -fabsf_inline(delta);
    }
}
