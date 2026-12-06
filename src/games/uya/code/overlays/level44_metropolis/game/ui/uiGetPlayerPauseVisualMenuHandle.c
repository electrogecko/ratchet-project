/* shelf-compile-profile: g8_opt_stack */
typedef struct {
    void *ptrs[4];
} MenuPtrs;

extern int D_001DD4B0;
extern int D_001DD4D0;
extern int D_001DD4F0;
extern int D_001DD510;
extern int D_1DD498;
extern int D_1DD4B8;
extern int D_1DD4D8;
extern int D_1DD4F8;
extern MenuPtrs D_243C98;
extern void *uiInitMenuHandle_Metropolis(void *, void *, void *, void *, void *, void *);
extern void func_004A8CA8(void);
extern void uiExitPlayerPauseVisualMenu_Metropolis(void);
extern void uiUpdatePlayerPauseVisualMenuCore_Metropolis(void);
extern void func_004A9488(void);
extern void func_004A9490(void);

void *uiGetPlayerPauseVisualMenuHandle_Metropolis(int idx) {
    MenuPtrs ptrs;
    if (D_001DD4B0 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD498, func_004A8CA8, uiExitPlayerPauseVisualMenu_Metropolis, uiUpdatePlayerPauseVisualMenuCore_Metropolis, func_004A9488, func_004A9490);
        D_001DD4B0 = 1;
    }
    if (D_001DD4D0 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD4B8, func_004A8CA8, uiExitPlayerPauseVisualMenu_Metropolis, uiUpdatePlayerPauseVisualMenuCore_Metropolis, func_004A9488, func_004A9490);
        D_001DD4D0 = 1;
    }
    if (D_001DD4F0 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD4D8, func_004A8CA8, uiExitPlayerPauseVisualMenu_Metropolis, uiUpdatePlayerPauseVisualMenuCore_Metropolis, func_004A9488, func_004A9490);
        D_001DD4F0 = 1;
    }
    if (D_001DD510 == 0) {
        uiInitMenuHandle_Metropolis(&D_1DD4F8, func_004A8CA8, uiExitPlayerPauseVisualMenu_Metropolis, uiUpdatePlayerPauseVisualMenuCore_Metropolis, func_004A9488, func_004A9490);
        D_001DD510 = 1;
    }
    ptrs = D_243C98;
    return ptrs.ptrs[idx];
}
