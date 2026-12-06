/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    void *ptrs[4];
} MenuPtrs;

extern int D_001DD180;
extern int D_001DD1A0;
extern int D_001DD1C0;
extern int D_001DD1E0;
extern int D_1DD168;
extern int D_1DD188;
extern int D_1DD1A8;
extern int D_1DD1C8;
extern MenuPtrs D_243A38;
extern void *uiInitMenuHandle_Metropolis(void *, void *, void *, void *, void *, void *);
extern void uiEnterRadarHud_Metropolis(void);
extern void uiExitRadarHud_Metropolis(void);
extern void uiUpdateRadarHud_Metropolis(void);

void *uiGetRadarHudHandle_Metropolis(int idx) {
    MenuPtrs ptrs;
    if (D_001DD180 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD168, uiEnterRadarHud_Metropolis, uiExitRadarHud_Metropolis, uiUpdateRadarHud_Metropolis, 0, 0);
        D_001DD180 = 1;
    }
    if (D_001DD1A0 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD188, uiEnterRadarHud_Metropolis, uiExitRadarHud_Metropolis, uiUpdateRadarHud_Metropolis, 0, 0);
        D_001DD1A0 = 1;
    }
    if (D_001DD1C0 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD1A8, uiEnterRadarHud_Metropolis, uiExitRadarHud_Metropolis, uiUpdateRadarHud_Metropolis, 0, 0);
        D_001DD1C0 = 1;
    }
    if (D_001DD1E0 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD1C8, uiEnterRadarHud_Metropolis, uiExitRadarHud_Metropolis, uiUpdateRadarHud_Metropolis, 0, 0);
        D_001DD1E0 = 1;
    }
    ptrs = D_243A38;
    return ptrs.ptrs[idx];
}
