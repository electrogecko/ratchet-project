/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef int s32;

extern u8 D_001D81BC;
extern s32 D_001D81B8;
extern void uiSelectActiveGroup_Metropolis(s32);
extern void vaWidgetSetFrameContainerFlags_Metropolis(s32, s32, s32);

void uiShowRadarInsetSinglePanel_Metropolis(s32 arg) {
    if (D_001D81BC != 0) {
        uiSelectActiveGroup_Metropolis(**(s32 **)0x2412A0 < 2 ? 0 : 4);
        D_001D81B8 = arg;
        vaWidgetSetFrameContainerFlags_Metropolis(0x80000, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x80001, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x80002, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x80003, 1, 1);
    }
}
