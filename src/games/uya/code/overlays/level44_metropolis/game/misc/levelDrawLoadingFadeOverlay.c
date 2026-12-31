// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: g_levelLoadingFadeScalar_Metropolis
extern float g_levelLoadingFadeScalar_Metropolis;
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);
extern void vaDrawScreenOverlay_Metropolis(int, int, int, int);

void levelDrawLoadingFadeOverlay_Metropolis(void)
{
    vaVU0_addGSRegister_Metropolis(0x42, 0x8000000044UL);
    vaDrawScreenOverlay_Metropolis(0, 0, 0, (int)(g_levelLoadingFadeScalar_Metropolis * 128.0f));
}
