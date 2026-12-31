// shelf-compile-profile: g16_opt_stack_fpu2_ps2eeas_g8
// shelf-hoist-only: D_001D857C D_001D8580 D_001D8584

typedef struct {
    unsigned char pad[0x74];
    int sensitivity[3][4];
} Controls;

extern int D_248F10[4];
extern Controls D_1A5990;
extern float D_001D857C, D_001D8580, D_001D8584;
extern int uiGetActiveGroupIndex_Metropolis(void);
extern int vaWidgetGetSize_Metropolis(int id, float *x, float *y);
extern int vaWidgetSetPosition_Metropolis(int id, float x, float y);

void uiUpdatePauseControlsSensitivitySlider_Metropolis(void)
{
    int group = uiGetActiveGroupIndex_Metropolis();
    float y, x;
    int index = D_248F10[group];
    int sensitivity;
    float ratio;
    float start;
    float width = 0.012f;
    float offset = 0.007f;

    sensitivity = D_1A5990.sensitivity[index][group];
    ratio = (float)sensitivity / 100.0f;
    y = x = 0.0f;
    vaWidgetGetSize_Metropolis(0x54003D, &x, &y);

    /* Keep the height returned by the widget as the slider Y coordinate. */
    start = D_001D857C + D_001D8584;
    x = start + offset + (D_001D8580 - start - width) * ratio;
    vaWidgetSetPosition_Metropolis(0x54003D, x, y);
}
