/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    void *ptrs[4];
} MenuPtrs;

extern int D_001DD5F0;
extern int D_001DD610;
extern int D_001DD630;
extern int D_001DD650;
extern int D_1DD5D8;
extern int D_1DD5F8;
extern int D_1DD618;
extern int D_1DD638;
extern MenuPtrs D_243EA0;
extern void *uiInitMenuHandle_Metropolis(void *, void *, void *, void *, void *, void *);
extern void uiEnterPlayerPauseControlsMenu_Metropolis(void);
extern void uiExitPlayerPauseControlsMenu_Metropolis(void);
extern void uiUpdatePlayerPauseControlsMenu_Metropolis(void);
extern void func_004AE310(void);
extern void func_004AE318(void);

void *uiGetPlayerPauseControlsMenuHandle_Metropolis(int idx) {
    MenuPtrs ptrs;
    if (D_001DD5F0 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD5D8, uiEnterPlayerPauseControlsMenu_Metropolis, uiExitPlayerPauseControlsMenu_Metropolis, uiUpdatePlayerPauseControlsMenu_Metropolis, func_004AE310, func_004AE318);
        D_001DD5F0 = 1;
    }
    if (D_001DD610 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD5F8, uiEnterPlayerPauseControlsMenu_Metropolis, uiExitPlayerPauseControlsMenu_Metropolis, uiUpdatePlayerPauseControlsMenu_Metropolis, func_004AE310, func_004AE318);
        D_001DD610 = 1;
    }
    if (D_001DD630 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD618, uiEnterPlayerPauseControlsMenu_Metropolis, uiExitPlayerPauseControlsMenu_Metropolis, uiUpdatePlayerPauseControlsMenu_Metropolis, func_004AE310, func_004AE318);
        D_001DD630 = 1;
    }
    if (D_001DD650 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD638, uiEnterPlayerPauseControlsMenu_Metropolis, uiExitPlayerPauseControlsMenu_Metropolis, uiUpdatePlayerPauseControlsMenu_Metropolis, func_004AE310, func_004AE318);
        D_001DD650 = 1;
    }
    ptrs = D_243EA0;
    return ptrs.ptrs[idx];
}
