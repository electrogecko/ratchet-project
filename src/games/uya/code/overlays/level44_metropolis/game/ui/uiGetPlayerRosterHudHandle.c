/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    void *ptrs[4];
} MenuPtrs;

extern int D_001DD268;
extern int D_001DD288;
extern int D_001DD2A8;
extern int D_001DD2C8;
extern int D_1DD250;
extern int D_1DD270;
extern int D_1DD290;
extern int D_1DD2B0;
extern MenuPtrs D_243A78;
extern void *uiInitMenuHandle_Metropolis(void *, void *, void *, void *, void *, void *);
extern void uiEnterPlayerRosterHud_Metropolis(void);
extern void uiExitPlayerRosterHud_Metropolis(void);
extern void uiUpdatePlayerRosterHud_Metropolis(void);

void *uiGetPlayerRosterHudHandle_Metropolis(int idx) {
    MenuPtrs ptrs;
    if (D_001DD268 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD250, uiEnterPlayerRosterHud_Metropolis, uiExitPlayerRosterHud_Metropolis, uiUpdatePlayerRosterHud_Metropolis, 0, 0);
        D_001DD268 = 1;
    }
    if (D_001DD288 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD270, uiEnterPlayerRosterHud_Metropolis, uiExitPlayerRosterHud_Metropolis, uiUpdatePlayerRosterHud_Metropolis, 0, 0);
        D_001DD288 = 1;
    }
    if (D_001DD2A8 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD290, uiEnterPlayerRosterHud_Metropolis, uiExitPlayerRosterHud_Metropolis, uiUpdatePlayerRosterHud_Metropolis, 0, 0);
        D_001DD2A8 = 1;
    }
    if (D_001DD2C8 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD2B0, uiEnterPlayerRosterHud_Metropolis, uiExitPlayerRosterHud_Metropolis, uiUpdatePlayerRosterHud_Metropolis, 0, 0);
        D_001DD2C8 = 1;
    }
    ptrs = D_243A78;
    return ptrs.ptrs[idx];
}
