// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern int guiHudTextBehaviorMeasureTextWidth_Metropolis(unsigned char *behavior);
extern int vaGetEffectTex_Metropolis(int id);
extern void func_004566F0(float x, float y, float scale, int color,
                          const char *text, int width, int texture, int font);

void func_004C6268(unsigned char *behavior)
{
    int width;
    int color;
    float x;

    if (**(float **)(behavior + 0x10) == 0.0f || !*(char **)(behavior + 0x38))
        return;

    width = guiHudTextBehaviorMeasureTextWidth_Metropolis(behavior);
    x = **(float **)behavior;
    switch (*(int *)(behavior + 0x3C)) {
    case 0:
        break;
    case 1:
        x -= (float)(width >> 1);
        break;
    case 2:
        x -= (float)width;
        break;
    }

    color = **(int **)(behavior + 0x0C);
    func_004566F0(x, (*(float **)behavior)[1], **(float **)(behavior + 4), color,
                  *(char **)(behavior + 0x38), width,
                  vaGetEffectTex_Metropolis(*(int *)(behavior + 0x30)), *(int *)(behavior + 0x28));
}
