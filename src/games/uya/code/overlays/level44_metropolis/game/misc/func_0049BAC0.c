// shelf-compile-profile: g16_opt_stack_ps2eeas_g16
// shelf-hoist-only: D_001D7EA8 D_001D7E98 D_001D7EB0
typedef struct { char data[0x4500]; } Player;
extern Player g_playerTable[];
extern unsigned char D_001D7EA8[4];
extern int D_001D7E98[4];
extern Player *D_001D7EB0[4];
extern void vaWidgetSetFrameContainerFlags_Metropolis(int, int, int);

void func_0049BAC0(int value, Player *player)
{
    int id = player - g_playerTable;
    if (D_001D7EA8[id]) {
        D_001D7E98[id] = value;
        D_001D7EB0[id] = player;
        vaWidgetSetFrameContainerFlags_Metropolis(0x90000, 1, 1);
    }
}
