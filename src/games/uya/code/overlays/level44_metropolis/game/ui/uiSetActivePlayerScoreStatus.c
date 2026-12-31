// shelf-compile-profile: g16_opt_stack_eeas_loop6_g16
// shelf-hoist-only: D_1D8200 D_1D8210

extern int uiGetPlayerScoreStatusHudHandle_Metropolis(int slot);
extern int uiGetMenuHandleState_Metropolis(int handle);
extern void vaWidgetSetFrameContainerFlags_Metropolis(int frame, int flag, int value);
extern int D_1D8200[4];
extern unsigned char D_1D8210[4];

void func_004A4AD0(int slot, int value)
{
    int handle = uiGetPlayerScoreStatusHudHandle_Metropolis(slot);
    if (uiGetMenuHandleState_Metropolis(handle) == 1) {
        D_1D8200[slot] = value;
        D_1D8210[slot] = 0;
        vaWidgetSetFrameContainerFlags_Metropolis(0x30000, 1, 1);
    }
}
