// shelf-compile-profile: g8_opt_stack_fpu2_eeas_loop6_g0

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);

void vecNormalizeToLengthWrapper_Metropolis(float *out, const float *src, float length)
{
    float value;

    vecNormalizeToLength_Metropolis(out, src, length);
    value = 1.0f - length * length;
    __asm__ ("sqrt.s %0,%1" : "=f"(out[3]) : "f"(value));
}
