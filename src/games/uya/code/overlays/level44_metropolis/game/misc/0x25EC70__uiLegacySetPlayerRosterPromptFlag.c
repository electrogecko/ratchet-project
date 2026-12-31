// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: g_uiRadarHudActive_Metropolis D_001D5F30
extern unsigned char g_uiRadarHudActive_Metropolis;
extern unsigned char D_00248A78[8];
extern int D_00248A80[2];
extern int *D_002412A0;
extern char *D_001D5F30;
extern void vaWidgetSetFrameContainerFlags_Metropolis(int, int, int);

void uiLegacySetPlayerRosterPromptFlag_Metropolis(int slot, int flag)
{
    if (g_uiRadarHudActive_Metropolis == 0)
    {
        return;
    }
    if (flag != 0 && D_00248A78[slot] == 0)
    {
        D_00248A80[slot] = 0x1E;
    }
    D_00248A78[slot] = flag;
    if (*D_002412A0 == 1)
    {
        if (flag != 0 && D_001D5F30[0x18F] != 0)
        {
            vaWidgetSetFrameContainerFlags_Metropolis(0x50024, 1, 1);
        }
        else
        {
            vaWidgetSetFrameContainerFlags_Metropolis(0x50024, 1, 0);
        }
        vaWidgetSetFrameContainerFlags_Metropolis(0x50023, 1, 0);
    }
}
