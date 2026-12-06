/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    void *ptrs[4];
} MenuPtrs;

extern int D_001DD430;
extern int D_001DD450;
extern int D_001DD470;
extern int D_001DD490;
extern int D_1DD418;
extern int D_1DD438;
extern int D_1DD458;
extern int D_1DD478;
extern MenuPtrs D_243BD8;
extern void *uiInitMenuHandle_Metropolis(void *, void *, void *, void *, void *, void *);
extern void uiEnterPlayerPauseRootMenu_Metropolis(void);
extern void uiExitPlayerPauseRootMenu_Metropolis(void);
extern void uiUpdatePlayerPauseRootMenu_Metropolis(void);
extern void func_004A8AC8(void);
extern void func_004A8AD0(void);

void *uiGetPlayerPauseRootMenuHandle_Metropolis(int idx) {
    MenuPtrs ptrs;
    if (D_001DD430 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD418, uiEnterPlayerPauseRootMenu_Metropolis, uiExitPlayerPauseRootMenu_Metropolis, uiUpdatePlayerPauseRootMenu_Metropolis, func_004A8AC8, func_004A8AD0);
        D_001DD430 = 1;
    }
    if (D_001DD450 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD438, uiEnterPlayerPauseRootMenu_Metropolis, uiExitPlayerPauseRootMenu_Metropolis, uiUpdatePlayerPauseRootMenu_Metropolis, func_004A8AC8, func_004A8AD0);
        D_001DD450 = 1;
    }
    if (D_001DD470 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD458, uiEnterPlayerPauseRootMenu_Metropolis, uiExitPlayerPauseRootMenu_Metropolis, uiUpdatePlayerPauseRootMenu_Metropolis, func_004A8AC8, func_004A8AD0);
        D_001DD470 = 1;
    }
    if (D_001DD490 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD478, uiEnterPlayerPauseRootMenu_Metropolis, uiExitPlayerPauseRootMenu_Metropolis, uiUpdatePlayerPauseRootMenu_Metropolis, func_004A8AC8, func_004A8AD0);
        D_001DD490 = 1;
    }
    ptrs = D_243BD8;
    return ptrs.ptrs[idx];
}
