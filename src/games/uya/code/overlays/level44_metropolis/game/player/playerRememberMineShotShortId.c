// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

void playerRememberMineShotShortId_Metropolis(char *player, int id)
{
    short *ids = (short *)(player + 0x1db0);
    int i;
    for (i = 0; i < 2; ++i) {
        if (ids[i] == -1) {
            ids[i] = id;
            return;
        }
    }
    *(short *)(player + 0x1db2) = id;
}
