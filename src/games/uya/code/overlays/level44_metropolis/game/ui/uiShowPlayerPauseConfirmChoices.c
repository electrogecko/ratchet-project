/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct {
    u32 id;
    u8 pad4[12];
} Choice;
extern u8 D_001D8310[4];
extern Choice D_003B78F8[6];
int uiGetActiveGroupIndex_Metropolis(void);
void vaWidgetSetFrameContainerFlags_Metropolis(u32, int, int);

void uiShowPlayerPauseConfirmChoices_Metropolis(void) {
    Choice *s2;
    int i;
    D_001D8310[uiGetActiveGroupIndex_Metropolis()] = 1;
    s2 = D_003B78F8;
    for (i = 0; i < 6; i++) {
        u32 id = s2->id;
        if ((u32)(id - 0xD0013) < 3) {
            vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 1);
        } else {
            vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 0);
        }
        s2++;
    }
    vaWidgetSetFrameContainerFlags_Metropolis(0xD0028, 1, 0);
}
