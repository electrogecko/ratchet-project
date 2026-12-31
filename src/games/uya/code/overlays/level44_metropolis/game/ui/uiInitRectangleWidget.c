// shelf-compile-profile: g8_opt_stack_noexpensive_ps2eeas_g8

extern void *uiInitBaseWidget_Metropolis(void *widget);
extern int D_00245E58[1];

void *uiInitRectangleWidget_Metropolis(void *widget)
{
    register unsigned char *p __asm__("$16") = widget;
    register void *result __asm__("$2");
    register float half __asm__("$f0");
    register float step __asm__("$f1");
    register unsigned int color __asm__("$3");
    register int *vtable __asm__("$4");

    uiInitBaseWidget_Metropolis(widget);
    half = 0.5f;
    step = 0.01f;
    vtable = D_00245E58;
    color = 0x80f00000;
    result = widget;
    /* The return register is set before the first field store. */
    __asm__ ("" : : "r"(result));
    *(void **)(p + 8) = vtable;
    *(unsigned int *)(p + 0x30) = color;
    *(float *)(p + 0x18) = half;
    *(float *)(p + 0x34) = step;
    *(float *)(p + 0x1c) = half;
    *(float *)(p + 0x38) = step;
    /* Retail clears the data pointer after writing both pairs. */
    __asm__ ("" : : : "memory");
    *(int *)(p + 0x2c) = 0;
    return result;
}
