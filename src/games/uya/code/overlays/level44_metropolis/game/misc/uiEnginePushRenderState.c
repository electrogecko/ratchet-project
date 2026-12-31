// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001DDB48
extern float D_259980[], D_001DDB48;
extern int D_002415F0, D_002493DC;
extern void renderRefreshProjectionScalars_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(int, unsigned long);

void uiEnginePushRenderState_Metropolis(void)
{
    D_001DDB48 = D_259980[44];
    D_259980[44] = 0.62f;
    renderRefreshProjectionScalars_Metropolis();
    vaVU0_addGSRegister_Metropolis(0x47, 0x33001);
    D_002493DC = D_002415F0;
}
