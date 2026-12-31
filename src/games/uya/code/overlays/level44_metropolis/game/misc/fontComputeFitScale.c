// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int vaGetTextWidthFunc_Metropolis(const char *, int, float);

float fontComputeFitScale_Metropolis(const char *text, int length, int limit, float minimum)
{
    float scale = 1.0f;
    int w = text ? vaGetTextWidthFunc_Metropolis(text, length, scale) : 0;
    if (w > limit) {
        scale = (float)limit / (float)w;
        if (scale < minimum) scale = minimum;
    }
    return scale;
}
