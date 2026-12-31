// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern int func_0019D650(void);

float randomRadiusFalloff_Metropolis(float radius)
{
    float t = ((func_0019D650() >> 16) & 4095) * (1.0f / 4096.0f);
    t *= t;
    t = 1.0f - t;
    return t * radius;
}
