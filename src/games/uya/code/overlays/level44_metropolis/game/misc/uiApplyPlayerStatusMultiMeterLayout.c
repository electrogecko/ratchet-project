/* shelf-compile-profile: g8_opt_stack_ps2eeas_g8 */
// shelf-hoist-only: D_001D802C D_001D8030 D_001D8034 D_001D8038 D_001D803C D_001D8040 D_001D8044 D_001D8048 D_001D804C D_001D8050 D_001D8054 D_001D8058
extern float D_001D802C, D_001D8030, D_001D8034, D_001D8038, D_001D803C, D_001D8040, D_001D8044, D_001D8048, D_001D804C, D_001D8050, D_001D8054, D_001D8058;
extern void vaWidgetSetPosition_Metropolis(int, float, float);
extern void vaWidgetSetScale_Metropolis(int, float, float);
extern void vaWidgetSetFrameTextureHandle_Metropolis(int, float);

void uiApplyPlayerStatusMultiMeterLayout_Metropolis(void)
{
    vaWidgetSetScale_Metropolis(0x20005, 0.5f, 0.5f);
    vaWidgetSetPosition_Metropolis(0x2000A, D_001D802C, D_001D8030);
    vaWidgetSetScale_Metropolis(0x2000A, D_001D8034, D_001D8038);
    vaWidgetSetPosition_Metropolis(0x20009, D_001D803C, D_001D8040);
    vaWidgetSetScale_Metropolis(0x20009, D_001D8044, D_001D8048);
    vaWidgetSetFrameTextureHandle_Metropolis(0x20009, 0.0f);
    vaWidgetSetPosition_Metropolis(0x2000E, D_001D804C, D_001D8050);
    vaWidgetSetPosition_Metropolis(0x2000D, D_001D804C, D_001D8050);
    vaWidgetSetScale_Metropolis(0x2000E, D_001D8054, D_001D8058);
    vaWidgetSetScale_Metropolis(0x2000D, D_001D8054, D_001D8058);
    vaWidgetSetPosition_Metropolis(0x2000F, 0.9265f, 0.572f);
}
