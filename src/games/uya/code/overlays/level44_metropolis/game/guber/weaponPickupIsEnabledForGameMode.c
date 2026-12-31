// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001D5F30

extern int *D_002417C0, *D_001D5F30;

int weaponPickupIsEnabledForGameMode_Metropolis(char *moby)
{
    int filter = (*(int **)(moby + 104))[35];
    int enabled = 0;
    if (!filter || (filter == 1 && D_002417C0[96] == 0)
        || (filter == 2 && D_002417C0[96] == 1)
        || (filter == 3 && D_001D5F30[96] == 2)) enabled = 1;
    return enabled;
}
