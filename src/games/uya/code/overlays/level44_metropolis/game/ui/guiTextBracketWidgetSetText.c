// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g0

extern int font1GetTextWidthUnitScale_Metropolis(const void *text, int length);
extern int fontGetTextWidthUnitScale_Metropolis(const void *text, int length);
extern int fontGetTextWidthScaled_Metropolis(float scale, const void *text, int length);
extern int *D_002412A0;
extern float D_2412D0[4];

void guiTextBracketWidgetSetText_Metropolis(unsigned char *widget, float x, float y,
                                               int font, int arg)
{
    const void *text = widget + 136;
    int n;

    (*(float **)widget)[0] = x;
    (*(float **)widget)[1] = y;
    *(int *)(widget + 408) = arg;
    widget[391] = 0;
    *(const void **)(widget + 440) = text;
    *(int *)(widget + 420) = font;

    switch (font) {
    case 0:
        *(int *)(widget + 436) = font1GetTextWidthUnitScale_Metropolis(text, -1);
        break;
    case 1:
        n = *D_002412A0;
        if (n > 1)
            *(int *)(widget + 436) = fontGetTextWidthScaled_Metropolis(
                D_2412D0[n - 1] / D_2412D0[0], text, -1);
        else
            *(int *)(widget + 436) = fontGetTextWidthUnitScale_Metropolis(text, -1);
        break;
    case 2:
        /* Leave the existing width unchanged. */
        break;
    }

    *(int *)(widget + 400) = 1;
    **(float **)(widget + 4) = 1.0f;
}
