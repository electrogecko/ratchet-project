// shelf-compile-profile: g8_opt_stack_fpu2_divnum_ps2eeas

extern int vaGetTextWidthFunc_Metropolis(const char *text, int length, float scale);
extern float lerpFloat_Metropolis(float a, float b, float t);
extern float D_00245DB8;

void uiMeasurePreloadedImageMenuString_Metropolis(const char *text, float *scaleOut, float *sizeOut)
{
    /* A missing label leaves both caller outputs unchanged. */
    if (text) {
        float scale;
        float width;
        float limit = 0.49f;
        float low = 6.0f;
        float high = 11.0f;

        width = vaGetTextWidthFunc_Metropolis(text, -1, 1.2f) / D_00245DB8;
        scale = 1.2f;
        if (width > limit) {
            scale = (1.2f * 0.49f) / width;
            width = limit;
        }

        *sizeOut = lerpFloat_Metropolis(low, high, (width - 0.0f) / limit);
        if (*sizeOut > high)
            *sizeOut = high;
        else if (*sizeOut < low)
            *sizeOut = low;
        *scaleOut = scale;
    }
}
