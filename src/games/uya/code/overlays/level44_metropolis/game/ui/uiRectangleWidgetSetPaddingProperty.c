// shelf-compile-profile: g8_opt_stack_ps2eeas

typedef int (*Check)(char *, int);
extern int D_00245E50;
int uiRectangleWidgetSetPaddingProperty_Metropolis(char *p, float a, float b)
{
    Check *vt = *(Check **)(p+8);
    if (vt[4](p, D_00245E50)) {
        *(float *)(p+32) = a;
        *(float *)(p+36) = b;
        return 1;
    }
    return 0;
}
