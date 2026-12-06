/* shelf-compile-profile: shared */
typedef unsigned char u8;
typedef int s32;

extern u8 D_1D7EA8[4];
extern s32 uiGetActiveGroupIndex_Metropolis(void);
extern void vaClearLayerInActiveGroup_Metropolis(s32);

void uiExitPlayerPercentHud_Metropolis(void) {
    D_1D7EA8[uiGetActiveGroupIndex_Metropolis()] = 0;
    vaClearLayerInActiveGroup_Metropolis(7);
}
