// shelf-compile-profile: g8_opt_stack_nosched1_ps2eeas

extern void uiWidgetSetBasePosition_Metropolis(char *, float, float);

void uiTextAreaWidgetSetCenteredXPosition_Metropolis(char *widget, const float *rect)
{
    register float x __asm__("$f12") = rect[0];
    register float w __asm__("$f1") = rect[2] - x;
    register float y __asm__("$f13") = rect[1];
    float h = rect[3] - y;

    x += w * 0.5f;
    w = h * 0.5f;
    y += w;

    uiWidgetSetBasePosition_Metropolis(widget, x, y);
    *(int *)(widget + 52) = 0;
    widget[48] = 0;
}
