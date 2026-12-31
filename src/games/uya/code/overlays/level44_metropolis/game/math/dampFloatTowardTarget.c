// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

float dampFloatTowardTarget_Metropolis(float *value, float target, float rate)
{
    float delta = target - *value;
    float remaining;

    if (delta > rate)
        delta = rate;
    else if (delta < -rate)
        delta = -rate;
    *value += delta;

    __asm__ ("abs.s %0,%1" : "=f"(remaining) : "f"(target - *value));
    return remaining;
}
