/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef int s32;

extern s32 *D_001D5A10;
extern s32 D_001D8268;
extern u8 D_001D826C;
extern void uiSelectActiveGroup_Metropolis(s32);
extern s32 uiGetMatchTimerHudHandle_Metropolis(s32);
extern s32 uiGetMenuHandleState_Metropolis(s32);
extern void vaWidgetSetFrameContainerFlags_Metropolis(s32, s32, s32);
extern void uiResumeMatchTimerHud_Metropolis(void);

void uiShowMatchTimerHud_Metropolis(s32 unused, s32 arg) {
    if (uiGetMenuHandleState_Metropolis(uiGetMatchTimerHudHandle_Metropolis(0)) == 1) {
        uiSelectActiveGroup_Metropolis(*D_001D5A10 < 2 ? 0 : 4);
        D_001D8268 = arg;
        D_001D826C = 0;
        vaWidgetSetFrameContainerFlags_Metropolis(0x40000, 1, 1);
    } else if (uiGetMenuHandleState_Metropolis(uiGetMatchTimerHudHandle_Metropolis(0)) == 2) {
        uiResumeMatchTimerHud_Metropolis();
    }
}
