// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D8384 D_001D837C D_001D8380
struct Settings
{
    int f0, f4, f8, fc, f10;
};

extern struct Settings D_1A5990;
extern float D_001D837C, D_001D8380, D_001D8384;
extern void vaWidgetGetSize_Metropolis(int, float *, float *);
extern void vaWidgetSetPosition_Metropolis(int, float, float);

void uiUpdatePauseVisualSliders_Metropolis(void)
{
    float x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f;
    float s0 = (float)D_1A5990.fc * (1.0f / 1024.0f);
    float s1 = (float)D_1A5990.f10 * (1.0f / 1024.0f);
    float pad = 0.008f;
    float minX, span;
    vaWidgetGetSize_Metropolis(0x1E0009, &x0, &y0);
    vaWidgetGetSize_Metropolis(0x1E000C, &x1, &y1);
    minX = D_001D837C + D_001D8384;
    span = (D_001D8380 - minX) - pad;
    minX += pad;
    x0 = minX + span * s0;
    x1 = minX + span * s1;
    vaWidgetSetPosition_Metropolis(0x1E0009, x0, y0);
    vaWidgetSetPosition_Metropolis(0x1E000C, x1, y1);
}
