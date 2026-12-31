/* shelf-compile-profile: g8_opt_stack_ps2eeas_g8 */
// shelf-hoist-only: D_001D7FFC D_001D8000 D_001D8004 D_001D8008 D_001D800C D_001D8010 D_001D8014 D_001D8018 D_001D801C D_001D8020 D_001D8024 D_001D8028
extern float D_001D7FFC, D_001D8000, D_001D8004, D_001D8008, D_001D800C, D_001D8010, D_001D8014, D_001D8018, D_001D801C, D_001D8020, D_001D8024, D_001D8028;
extern void vaWidgetSetPosition_Metropolis(int, float, float);
extern void vaWidgetSetScale_Metropolis(int, float, float);
extern void vaWidgetSetFrameTextureHandle_Metropolis(int, float);

void uiApplyPlayerStatusSoloMeterLayout_Metropolis(void)
{
    vaWidgetSetPosition_Metropolis(0x2000A, D_001D7FFC, D_001D8000);
    vaWidgetSetScale_Metropolis(0x2000A, D_001D8004, D_001D8008);
    vaWidgetSetPosition_Metropolis(0x20009, D_001D800C, D_001D8010);
    vaWidgetSetScale_Metropolis(0x20009, D_001D8014, D_001D8018);
    vaWidgetSetFrameTextureHandle_Metropolis(0x20009, 0.0f);
    vaWidgetSetPosition_Metropolis(0x2000E, D_001D801C, D_001D8020);
    vaWidgetSetPosition_Metropolis(0x2000D, D_001D801C, D_001D8020);
    vaWidgetSetScale_Metropolis(0x2000E, D_001D8024, D_001D8028);
    vaWidgetSetScale_Metropolis(0x2000D, D_001D8024, D_001D8028);
    vaWidgetSetPosition_Metropolis(0x2000F, 0.9265f, 0.689f);
}
