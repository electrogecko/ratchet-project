// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8
// shelf-hoist-only: D_001DA528 D_001DA52C D_001DA530 D_001DA534 D_001DA538 D_001DA53C

extern float D_001DA528, D_001DA52C, D_001DA530, D_001DA534;
extern float D_001DA538, D_001DA53C;

void uiRefreshNormalizedScreenScale_Metropolis(void)
{
    D_001DA538 = D_001DA528 / D_001DA530;
    D_001DA53C = D_001DA52C / D_001DA534;
}
