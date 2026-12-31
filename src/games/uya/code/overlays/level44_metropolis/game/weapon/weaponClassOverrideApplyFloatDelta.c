// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

typedef struct {
    unsigned char pad[4];
    short delta;
    unsigned char rest[122];
} Override;

extern unsigned char D_003BA090[];

void weaponClassOverrideApplyFloatDelta_Metropolis(int index, float *value, float proposed)
{
    float current = *value;
    float limit = 5.0f;
    float difference;

    proposed -= ((Override *)((index << 7) + D_003BA090))->delta;
    /* Keep the absolute difference ahead of the branch delay slot. */
    __asm__ ("abs.s %0,%1" : "=f"(difference) : "f"(current - proposed));
    limit = current * 0.5f > limit ? current * 0.5f : limit;
    if (proposed > 0.0f && (proposed < current || difference < limit))
        *value = proposed;
}
