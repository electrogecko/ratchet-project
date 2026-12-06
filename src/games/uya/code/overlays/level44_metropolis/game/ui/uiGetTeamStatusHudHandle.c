/* shelf-compile-profile: g8_opt_stack */
extern int D_001DD090;
extern char D_1DD078[8];

extern void uiEnterTeamStatusHud_Metropolis(void);
extern void uiExitTeamStatusHud_Metropolis(void);
extern void func_0049D540(void);
extern int uiInitMenuHandle_Metropolis(void *handle, void *enter, void *exit, void *update, int a4, int a5);

void *uiGetTeamStatusHudHandle_Metropolis(int idx)
{
    void *arr[1];

    if (!D_001DD090) {
        uiInitMenuHandle_Metropolis(D_1DD078,
                                    uiEnterTeamStatusHud_Metropolis,
                                    uiExitTeamStatusHud_Metropolis,
                                    func_0049D540,
                                    0, 0);
        D_001DD090 = 1;
    }
    arr[0] = D_1DD078;
    return arr[idx];
}
