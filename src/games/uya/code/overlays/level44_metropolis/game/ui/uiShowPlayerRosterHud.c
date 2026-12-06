/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef int s32;

extern u8 D_001D81D4;
extern void vaWidgetSetFrameContainerFlags_Metropolis(s32, s32, s32);

void uiShowPlayerRosterHud_Metropolis(void) {
    if (D_001D81D4 != 0) {
        vaWidgetSetFrameContainerFlags_Metropolis(0x60000, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60001, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60002, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60003, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60004, 1, 1);
    }
}
