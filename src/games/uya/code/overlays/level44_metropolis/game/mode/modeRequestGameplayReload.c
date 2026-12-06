/* shelf-compile-profile: g8_opt_stack */
extern int D_001A46DC[];
extern short D_001FC4E8[];
extern int D_001D4D58;

void levelRequestBlockingReload_Metropolis(int a, int b);

void modeRequestGameplayReload_Metropolis(void)
{
    D_001D4D58 = 1;
    D_001FC4E8[0] = 1;
    D_001A46DC[0] = 1;
    levelRequestBlockingReload_Metropolis(1, 1);
}
