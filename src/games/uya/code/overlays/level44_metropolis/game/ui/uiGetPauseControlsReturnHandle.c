/* shelf-compile-profile: g8_opt_stack */
extern int D_001DD5D0;
extern char D_1DD5B8[8];

extern int uiInitMenuHandle_Metropolis(void *handle, void *enter, void *exit, void *update, int a4, int a5);

void *uiGetPauseControlsReturnHandle_Metropolis(void *ctx)
{
    if (!D_001DD5D0) {
        uiInitMenuHandle_Metropolis(D_1DD5B8, 0, 0, 0, 0, 0);
        D_001DD5D0 = 1;
    }
    return D_1DD5B8;
}
