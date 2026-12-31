// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D831C D_001D8320 D_001D8324 D_001D8328 D_001D832C D_001D8330 D_001D8334 D_001D8338 D_001D833C D_001D8340 D_001D82F0
extern int *D_002412A0;
extern float D_001D831C, D_001D8320, D_001D8324, D_001D8328, D_001D832C, D_001D8330, D_001D8334, D_001D8338, D_001D833C, D_001D8340;
extern int D_001D82F0[2];
extern void vaWidgetSetScale_Metropolis(int, float, float);
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void vaWidgetSetPosition_Metropolis(int, float, float);

void uiApplyPlayerPauseHighlightLayout_Metropolis(void)
{
    int n = *D_002412A0;
    float yBase = 0.43f;
    float sy = 0.05f;
    float sx = 0.45f;
    float yStep = 0.077f;
    float x = 0.502f;
    if (n >= 2)
    {
        if (n >= 3)
        {
            yBase = D_001D831C;
            sy = D_001D8320;
            sx = D_001D8324;
            yStep = D_001D8328;
            x = D_001D832C;
        }
        else
        {
            yBase = D_001D8330;
            sy = D_001D8334;
            sx = D_001D8338;
            yStep = D_001D833C;
            x = D_001D8340;
        }
    }
    vaWidgetSetScale_Metropolis(0xD0028, sx, sy);
    vaWidgetSetPosition_Metropolis(0xD0028, x, yBase + (float)D_001D82F0[uiGetActiveGroupIndex_Metropolis()] * yStep);
}
