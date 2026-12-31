// shelf-compile-profile: g16_opt_stack_ps2eeas_g16
// shelf-hoist-only: D_001D7EF8 D_001D7F08
extern int uiGetPlayerStatusHudHandle_Metropolis(int);
extern int uiGetMenuHandleState_Metropolis(int);
extern int uiSelectActiveGroup_Metropolis(int);
extern void vaWidgetSetVisible_Metropolis(int, int);
extern int D_001D7EF8[4];
extern unsigned char D_001D7F08[4];

void uiShowPlayerStatusHud_Metropolis(int id, int value)
{
    if (uiGetMenuHandleState_Metropolis(uiGetPlayerStatusHudHandle_Metropolis(id)) == 1) {
        uiSelectActiveGroup_Metropolis(id);
        D_001D7EF8[id] = value;
        D_001D7F08[id] = 0;
        vaWidgetSetVisible_Metropolis(0x20001, 1);
    }
}
