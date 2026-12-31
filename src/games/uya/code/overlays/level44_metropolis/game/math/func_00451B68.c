// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001D5A80

extern float D_001D5A80;

float func_00451B68(float value)
{
    float scale = D_001D5A80;

    /* Align the return and its delay slot as a pair. */
    __asm__ (".p2align 3" : "+f"(scale));
    return scale * value;
}
