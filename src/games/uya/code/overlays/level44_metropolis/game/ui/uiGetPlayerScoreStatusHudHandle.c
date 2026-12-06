/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    void *ptrs[4];
} MenuPtrs;

extern int D_001DD308;
extern int D_001DD328;
extern int D_001DD348;
extern int D_001DD368;
extern int D_1DD2F0;
extern int D_1DD310;
extern int D_1DD330;
extern int D_1DD350;
extern MenuPtrs D_243AE8;
extern void *uiInitMenuHandle_Metropolis(void *, void *, void *, void *, void *, void *);
extern void uiEnterPlayerScoreStatusHud_Metropolis(void);
extern void uiExitPlayerScoreStatusHud_Metropolis(void);
extern void uiUpdatePlayerScoreStatusHud_Metropolis(void);

void *uiGetPlayerScoreStatusHudHandle_Metropolis(int idx) {
    MenuPtrs ptrs;
    if (D_001DD308 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD2F0, uiEnterPlayerScoreStatusHud_Metropolis, uiExitPlayerScoreStatusHud_Metropolis, uiUpdatePlayerScoreStatusHud_Metropolis, 0, 0);
        D_001DD308 = 1;
    }
    if (D_001DD328 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD310, uiEnterPlayerScoreStatusHud_Metropolis, uiExitPlayerScoreStatusHud_Metropolis, uiUpdatePlayerScoreStatusHud_Metropolis, 0, 0);
        D_001DD328 = 1;
    }
    if (D_001DD348 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD330, uiEnterPlayerScoreStatusHud_Metropolis, uiExitPlayerScoreStatusHud_Metropolis, uiUpdatePlayerScoreStatusHud_Metropolis, 0, 0);
        D_001DD348 = 1;
    }
    if (D_001DD368 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD350, uiEnterPlayerScoreStatusHud_Metropolis, uiExitPlayerScoreStatusHud_Metropolis, uiUpdatePlayerScoreStatusHud_Metropolis, 0, 0);
        D_001DD368 = 1;
    }
    ptrs = D_243AE8;
    return ptrs.ptrs[idx];
}
