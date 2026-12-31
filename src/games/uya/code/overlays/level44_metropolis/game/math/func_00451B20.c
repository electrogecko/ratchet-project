// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001D5A78

extern float D_001D5A78;

float func_00451B20(float value)
{
    float scale = D_001D5A78;

    /* Align the return and its delay slot as a pair. */
    __asm__ (".p2align 3" : "+f"(scale));
    return scale * value;
}
