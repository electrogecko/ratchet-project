/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    void *ptrs[4];
} MenuPtrs;

extern int D_001DD0D0;
extern int D_001DD0F0;
extern int D_001DD110;
extern int D_001DD130;
extern int D_1DD0B8;
extern int D_1DD0D8;
extern int D_1DD0F8;
extern int D_1DD118;
extern MenuPtrs D_243838;
extern void *uiInitMenuHandle_Metropolis(void *, void *, void *, void *, void *, void *);
extern void uiEnterPlayerStatusHud_Metropolis(void);
extern void uiExitPlayerStatusHud_Metropolis(void);
extern void uiUpdatePlayerStatusHud_Metropolis(void);

void *uiGetPlayerStatusHudHandle_Metropolis(int idx) {
    MenuPtrs ptrs;
    if (D_001DD0D0 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD0B8, uiEnterPlayerStatusHud_Metropolis, uiExitPlayerStatusHud_Metropolis, uiUpdatePlayerStatusHud_Metropolis, 0, 0);
        D_001DD0D0 = 1;
    }
    if (D_001DD0F0 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD0D8, uiEnterPlayerStatusHud_Metropolis, uiExitPlayerStatusHud_Metropolis, uiUpdatePlayerStatusHud_Metropolis, 0, 0);
        D_001DD0F0 = 1;
    }
    if (D_001DD110 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD0F8, uiEnterPlayerStatusHud_Metropolis, uiExitPlayerStatusHud_Metropolis, uiUpdatePlayerStatusHud_Metropolis, 0, 0);
        D_001DD110 = 1;
    }
    if (D_001DD130 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD118, uiEnterPlayerStatusHud_Metropolis, uiExitPlayerStatusHud_Metropolis, uiUpdatePlayerStatusHud_Metropolis, 0, 0);
        D_001DD130 = 1;
    }
    ptrs = D_243838;
    return ptrs.ptrs[idx];
}
