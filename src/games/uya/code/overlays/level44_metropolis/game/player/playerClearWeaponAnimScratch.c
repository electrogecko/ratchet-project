// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

void playerClearWeaponAnimScratch_Metropolis(int *player)
{
    int i;
    player[0x1094/4] = 0;
    player[0x1098/4] = 0;
    for (i = 0; i < 4; ++i) {
        player[0x10b4/4 + 4*i] = 0;
        player[0x10b8/4 + 4*i] = 0;
    }
}
