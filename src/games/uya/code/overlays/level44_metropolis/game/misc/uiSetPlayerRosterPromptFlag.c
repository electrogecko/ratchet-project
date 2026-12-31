// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: g_uiPlayerRosterHudActive_Metropolis
extern unsigned char g_uiPlayerRosterHudActive_Metropolis, D_00248B60[8];
extern int *D_002412A0;
extern void vaWidgetSetFrameContainerFlags_Metropolis(int, int, int);

void uiSetPlayerRosterPromptFlag_Metropolis(int player, int value)
{
    if (g_uiPlayerRosterHudActive_Metropolis) {
        D_00248B60[player] = value;
        if (*D_002412A0 == 1) vaWidgetSetFrameContainerFlags_Metropolis(0x60038, 1, 0);
    }
}
