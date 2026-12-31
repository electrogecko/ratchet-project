/* shelf-compile-profile: g8_opt_stack_ps2eeas_g8 */
static inline float fabsf_inline(float x)
{
    float r;
    __asm__ ("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

extern float angleSubWrapPi_Metropolis(float, float);

float normalizeAngleSigned_Metropolis(float a, float b, int dir)
{
    float d = angleSubWrapPi_Metropolis(a, b);
    if (dir == 0 || d * (float)dir > 0.0f)
    {
        return d;
    }
    if (fabsf_inline(d) <= 0.00174532924f)
    {
        return 0.0f;
    }
    if (d > 0.0f)
    {
        return d - 6.2831854820251465f;
    }
    return d + 6.2831854820251465f;
}
