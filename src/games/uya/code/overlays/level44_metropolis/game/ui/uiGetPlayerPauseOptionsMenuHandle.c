/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    void *ptrs[4];
} MenuPtrs;

extern int D_001DD548;
extern int D_001DD568;
extern int D_001DD588;
extern int D_001DD5A8;
extern int D_1DD530;
extern int D_1DD550;
extern int D_1DD570;
extern int D_1DD590;
extern MenuPtrs D_243D20;
extern void *uiInitMenuHandle_Metropolis(void *, void *, void *, void *, void *, void *);
extern void uiEnterPlayerPauseOptionsMenu_Metropolis(void);
extern void uiExitPlayerPauseOptionsMenu_Metropolis(void);
extern void uiUpdatePlayerPauseOptionsMenu_Metropolis(void);
extern void func_004AAE68(void);
extern void func_004AAE70(void);

void *uiGetPlayerPauseOptionsMenuHandle_Metropolis(int idx) {
    MenuPtrs ptrs;
    if (D_001DD548 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD530, uiEnterPlayerPauseOptionsMenu_Metropolis, uiExitPlayerPauseOptionsMenu_Metropolis, uiUpdatePlayerPauseOptionsMenu_Metropolis, func_004AAE68, func_004AAE70);
        D_001DD548 = 1;
    }
    if (D_001DD568 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD550, uiEnterPlayerPauseOptionsMenu_Metropolis, uiExitPlayerPauseOptionsMenu_Metropolis, uiUpdatePlayerPauseOptionsMenu_Metropolis, func_004AAE68, func_004AAE70);
        D_001DD568 = 1;
    }
    if (D_001DD588 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD570, uiEnterPlayerPauseOptionsMenu_Metropolis, uiExitPlayerPauseOptionsMenu_Metropolis, uiUpdatePlayerPauseOptionsMenu_Metropolis, func_004AAE68, func_004AAE70);
        D_001DD588 = 1;
    }
    if (D_001DD5A8 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD590, uiEnterPlayerPauseOptionsMenu_Metropolis, uiExitPlayerPauseOptionsMenu_Metropolis, uiUpdatePlayerPauseOptionsMenu_Metropolis, func_004AAE68, func_004AAE70);
        D_001DD5A8 = 1;
    }
    ptrs = D_243D20;
    return ptrs.ptrs[idx];
}
