/* shelf-compile-profile: g8_opt_stack */
extern int D_001DD248;
extern char D_1DD230[8];

extern void uiEnterRadarInsetHud_Metropolis(void);
extern void uiExitRadarInsetHud_Metropolis(void);
extern void func_004A3380(void);
extern int uiInitMenuHandle_Metropolis(void *handle, void *enter, void *exit, void *update, int a4, int a5);

void *uiGetRadarInsetHudHandle_Metropolis(int idx)
{
    void *arr[1];

    if (!D_001DD248) {
        uiInitMenuHandle_Metropolis(D_1DD230,
                                    uiEnterRadarInsetHud_Metropolis,
                                    uiExitRadarInsetHud_Metropolis,
                                    func_004A3380,
                                    0, 0);
        D_001DD248 = 1;
    }
    arr[0] = D_1DD230;
    return arr[idx];
}
