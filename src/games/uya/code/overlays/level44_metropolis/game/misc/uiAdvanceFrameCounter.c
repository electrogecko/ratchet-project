// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8
// shelf-hoist-only: D_001D5C98
extern unsigned char D_00242B2E;
extern int D_001D5C98, D_1A5990[], D_00241528;

void uiAdvanceFrameCounter_Metropolis(void)
{
    if (!D_00242B2E && ++D_001D5C98 % 50 == 0 && D_1A5990[0]) D_00241528 = D_001D5C98 + 10;
}
