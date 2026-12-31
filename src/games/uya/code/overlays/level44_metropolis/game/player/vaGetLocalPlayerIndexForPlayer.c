// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern int *D_002412A0;
extern unsigned char g_playerTable[][0x4500];

int vaGetLocalPlayerIndexForPlayer_Metropolis(const unsigned char *player)
{
    int i;

    for (i = 0; i < *D_002412A0; i++) {
        if (player == g_playerTable[i])
            return player[0x24C9];
    }
    return -1;
}
