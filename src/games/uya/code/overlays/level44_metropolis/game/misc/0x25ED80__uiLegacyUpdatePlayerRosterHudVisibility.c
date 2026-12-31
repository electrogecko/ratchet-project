// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D8180 D_001D8190
extern unsigned char g_uiLegacyRosterSecondaryRequest_Metropolis[8];
extern unsigned char g_uiLegacyRosterPrimaryRequest_Metropolis[8];
extern int D_001D8180[2];
extern unsigned char D_001D8190[8];
extern int uiGetRadarHudHandle_Metropolis(void);
extern int uiGetMenuHandleState_Metropolis(int);
extern void uiShowRadarHud_Metropolis(int);
extern void uiHideRadarHud_Metropolis(int);

void uiLegacyUpdatePlayerRosterHudVisibility_Metropolis(int slot, int val)
{
    if (uiGetMenuHandleState_Metropolis(uiGetRadarHudHandle_Metropolis()) != 1)
    {
        return;
    }
    if (g_uiLegacyRosterSecondaryRequest_Metropolis[slot] != 0 || g_uiLegacyRosterPrimaryRequest_Metropolis[slot] != 0)
    {
        D_001D8180[slot] = val;
        D_001D8190[slot] = 0;
        uiShowRadarHud_Metropolis(-1);
    }
    else
    {
        uiHideRadarHud_Metropolis(-1);
    }
}
