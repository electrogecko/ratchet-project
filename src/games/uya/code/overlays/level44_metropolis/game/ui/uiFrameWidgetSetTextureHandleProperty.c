// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef int (*Check)(char *, int);
extern int D_00245E80;

int uiFrameWidgetSetTextureHandleProperty_Metropolis(char *widget, float a)
{
    Check *vt = *(Check **)(widget + 8);
    if (vt[4](widget, D_00245E80)) {
        *(float *)(widget + 44) = a;
        return 1;
    }
    return 0;
}
