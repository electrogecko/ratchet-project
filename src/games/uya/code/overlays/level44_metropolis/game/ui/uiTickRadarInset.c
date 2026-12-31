// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D81B8

extern int D_001D81B8;
extern void vaWidgetSetFrameContainerFlags_Metropolis(int, int, int);

void func_004A3380(void)
{
    if (D_001D81B8)
        --D_001D81B8;
    else
        vaWidgetSetFrameContainerFlags_Metropolis(0x80000, 1, 0);
}
