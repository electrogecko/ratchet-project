/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef int s32;

extern u8 D_001D8194;
extern s32 uiGetActiveGroupIndex_Metropolis(void);
extern void uiSelectActiveGroup_Metropolis(s32);
extern void vaWidgetSetFrameContainerFlags_Metropolis(s32, s32, s32);

void uiShowRadarHud_Metropolis(s32 grp) {
    if (D_001D8194 != 0) {
        s32 prev = uiGetActiveGroupIndex_Metropolis();
        if (grp != -1) {
            uiSelectActiveGroup_Metropolis(grp);
        }
        vaWidgetSetFrameContainerFlags_Metropolis(0x50000, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x50001, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x50002, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x50003, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x50004, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x50005, 1, 1);
        if (grp != -1) {
            uiSelectActiveGroup_Metropolis(prev);
        }
    }
}
