/* shelf-compile-profile: g8_opt_stack */
typedef unsigned char u8;
typedef int s32;

extern u8 D_248B70[];
extern u8 D_248B68[];
extern s32 D_1D81C0[2];
extern u8 D_1D81D0[4];
extern s32 uiGetPlayerRosterHudHandle_Metropolis(s32);
extern s32 uiGetMenuHandleState_Metropolis(s32);
extern void uiShowPlayerRosterHud_Metropolis(void);
extern void uiHidePlayerRosterHud_Metropolis(void);

void uiUpdatePlayerRosterHudVisibility_Metropolis(s32 idx, s32 val) {
    if (uiGetMenuHandleState_Metropolis(uiGetPlayerRosterHudHandle_Metropolis(idx)) == 1) {
        if (D_248B70[idx] != 0 || D_248B68[idx] != 0) {
            D_1D81C0[idx] = val;
            D_1D81D0[idx] = 0;
            uiShowPlayerRosterHud_Metropolis();
        } else {
            uiHidePlayerRosterHud_Metropolis();
        }
    }
}
