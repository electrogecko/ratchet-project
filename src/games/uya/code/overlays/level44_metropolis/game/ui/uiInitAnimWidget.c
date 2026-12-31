// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern void *uiInitBaseWidget_Metropolis(void *);
extern int D_00245F18[1];
extern void uiWidgetSetPackedFlag_Metropolis(void *, int, int);

void *uiInitAnimWidget_Metropolis(void *widget)
{
    unsigned char *p = (unsigned char *)widget;
    uiInitBaseWidget_Metropolis(widget);
    *(int *)(p + 0x2c) = 0;
    *(int *)(p + 0x30) = 0;
    *(int *)(p + 0x44) = 0;
    *(int *)(p + 0x40) = 0;
    *(int *)(p + 0x34) = 0;
    *(void **)(p + 8) = D_00245F18;
    *(float *)(p + 0x10) = 0.5f;
    *(float *)(p + 0x14) = 0.5f;
    *(unsigned int *)(p + 0x38) = 0x60f00000;
    *(float *)(p + 0x18) = 1.0f;
    *(float *)(p + 0x1c) = 1.0f;
    uiWidgetSetPackedFlag_Metropolis(widget, 0x100, 1);
    return widget;
}

