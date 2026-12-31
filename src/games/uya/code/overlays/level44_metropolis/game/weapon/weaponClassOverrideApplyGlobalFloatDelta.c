// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

void weaponClassOverrideApplyGlobalFloatDelta_Metropolis(float *value, int delta, float proposed)
{
    float current = *value;
    float limit = 6.0f;
    float difference;

    proposed -= delta;
    /* Keep the absolute difference ahead of the branch delay slot. */
    __asm__ ("abs.s %0,%1" : "=f"(difference) : "f"(current - proposed));
    limit = current * 0.5f > limit ? current * 0.5f : limit;
    if (proposed > 0.0f && (proposed < current || difference < limit))
        *value = proposed;
}
