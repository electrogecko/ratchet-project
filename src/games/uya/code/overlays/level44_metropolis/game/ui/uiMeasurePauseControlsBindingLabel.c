// shelf-compile-profile: g32_opt_stack_bindingwidth_ps2eeas_g32
// shelf-hoist-only: D_001D85E0

extern int D_001D85E0[8];
extern int D_003B7C98[][3];
extern char *D_002B3148[][3];
extern float D_00245DB8;
extern int uiGetActiveGroupIndex_Metropolis(void);
extern void vaWidgetGetSize_Metropolis(int, float *, float *);
extern void vaFontSet_Metropolis(int);
extern int vaGetTextWidthFunc_Metropolis(char *, int, float);
extern void vaWidgetSetLocalFlag40_Metropolis(int, int);
extern void vaWidgetGetAlignmentFlags_Metropolis(int, int *, int *);
extern void vaWidgetSetPosition_Metropolis(int, float, float);
extern void vaWidgetSetScale_Metropolis(int, float, float);
extern void vaWidgetSetAlignmentFlags_Metropolis(int, int, int);

void uiMeasurePauseControlsBindingLabel_Metropolis(int key)
{
    int ax, ay;
    float x = 0.f, y = 0.f;
    float w = 0.f, h = 0.f;
    int widget = D_001D85E0[key];
    int group = uiGetActiveGroupIndex_Metropolis();
    float gap = .008f, dy = .002404f, margin = .015624f, height = .038464f;

    __asm__ ("" : "+f"(gap), "+f"(dy), "+f"(margin));

    /* Two neighboring controls share a single label frame. */
    if (key == 2 || key == 3) {
        float x0, y0, x1, y1;
        float a, b;

        y0 = x1 = x0 = y1 = 0.f;
        vaWidgetGetSize_Metropolis(0x540012, &x0, &y0);
        vaWidgetGetSize_Metropolis(0x540016, &x1, &y1);
        ay = ax = 3;
        vaFontSet_Metropolis(1);
        a = vaGetTextWidthFunc_Metropolis(D_002B3148[2][D_003B7C98[group][0]], -1, 1.f) / D_00245DB8;
        b = vaGetTextWidthFunc_Metropolis(D_002B3148[3][D_003B7C98[group][0]], -1, 1.f) / D_00245DB8;
        w = b;
        if (b < a)
            w = a;
        widget = 0x540012;
        x = (x0 + x1) * .5f;
        y = (y0 + y1) * .5f - dy;
        height = .086544f;
        vaWidgetSetLocalFlag40_Metropolis(0x540016, 0);
    } else {
        vaWidgetGetSize_Metropolis(widget, &x, &y);
        vaWidgetGetAlignmentFlags_Metropolis(widget, &ax, &ay);
        vaFontSet_Metropolis(1);
        w = vaGetTextWidthFunc_Metropolis(D_002B3148[key][D_003B7C98[group][0]], -1, 1.f) / D_00245DB8;
    }

    y -= dy;
    h = height + .01f;
    w = margin + gap + w;

    switch (ax) {
    case 1:
        x += (w - gap - margin) * .5f;
        break;
    case 2:
        x -= (w - gap - margin) * .5f;
        break;
    }
    switch (ay) {
    case 1:
        y += h * .5f;
        break;
    case 2:
        y -= h * .5f;
        break;
    }

    /* Position the outer frame, inset and offset shadow. */
    vaWidgetSetLocalFlag40_Metropolis(widget, 0);
    vaWidgetSetPosition_Metropolis(widget + 1, x, y);
    vaWidgetSetScale_Metropolis(widget + 1, w, h);
    vaWidgetSetPosition_Metropolis(widget + 2, x, y);
    vaWidgetSetScale_Metropolis(widget + 2, w - .008f, h - .01f);
    {
        register float offset __asm__("$f0") = 4.f;
        register float dx __asm__("$f12") = .001953f;

        __asm__ ("" : "+f"(offset), "+f"(dx));
        vaWidgetSetPosition_Metropolis(widget + 3, x + dx * offset, y + dy * offset);
    }
    vaWidgetSetScale_Metropolis(widget + 3, w, h);
    vaWidgetSetAlignmentFlags_Metropolis(widget + 1, 3, 3);
    vaWidgetSetAlignmentFlags_Metropolis(widget + 2, 3, 3);
    vaWidgetSetAlignmentFlags_Metropolis(widget + 3, 3, 3);
}
