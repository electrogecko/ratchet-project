// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern void *uiInitBaseWidget_Metropolis(void *);
extern int D_00245EB8[1];

void *uiInitTextWidget_Metropolis(void *widget)
{
    unsigned char *p = (unsigned char *)widget;
    uiInitBaseWidget_Metropolis(widget);
    *(void **)(p + 8) = D_00245EB8;
    *(unsigned int *)(p + 0x50) = 0x80808080;
    p[0x54] = 0x10;
    *(int *)(p + 0x2c) = 0;
    *(int *)(p + 0x30) = 0;
    *(int *)(p + 0x38) = 0;
    *(int *)(p + 0x3c) = 0;
    *(int *)(p + 0x40) = 0;
    p[0x44] = 0;
    *(int *)(p + 0x48) = 0;
    *(float *)(p + 0x4c) = 1.0f;
    *(int *)(p + 0x34) = 0;
    *(float *)(p + 0x5c) = 1.0f;
    *(float *)(p + 0x60) = 1.0f;
    *(int *)(p + 0x58) = 2;
    return widget;
}
