/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    void *ptrs[4];
} MenuPtrs;

extern int D_001DD000;
extern int D_001DD020;
extern int D_001DD040;
extern int D_001DD060;
extern int D_1DCFE8;
extern int D_1DD008;
extern int D_1DD028;
extern int D_1DD048;
extern MenuPtrs D_243758;
extern void *uiInitMenuHandle_Metropolis(void *, void *, void *, void *, void *, void *);
extern void uiEnterPlayerPercentHud_Metropolis(void);
extern void uiExitPlayerPercentHud_Metropolis(void);
extern void func_0049BB40(void);

void *uiGetPlayerPercentHudHandle_Metropolis(int idx) {
    MenuPtrs ptrs;
    if (D_001DD000 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DCFE8, uiEnterPlayerPercentHud_Metropolis, uiExitPlayerPercentHud_Metropolis, func_0049BB40, 0, 0);
        D_001DD000 = 1;
    }
    if (D_001DD020 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD008, uiEnterPlayerPercentHud_Metropolis, uiExitPlayerPercentHud_Metropolis, func_0049BB40, 0, 0);
        D_001DD020 = 1;
    }
    if (D_001DD040 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD028, uiEnterPlayerPercentHud_Metropolis, uiExitPlayerPercentHud_Metropolis, func_0049BB40, 0, 0);
        D_001DD040 = 1;
    }
    if (D_001DD060 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD048, uiEnterPlayerPercentHud_Metropolis, uiExitPlayerPercentHud_Metropolis, func_0049BB40, 0, 0);
        D_001DD060 = 1;
    }
    ptrs = D_243758;
    return ptrs.ptrs[idx];
}
