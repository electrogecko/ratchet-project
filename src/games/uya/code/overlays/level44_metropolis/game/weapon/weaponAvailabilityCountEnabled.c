// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8

extern unsigned char *D_002417C0;
int weaponAvailabilityCountEnabled_Metropolis(void)
{
    int i, count = 0;
    int mask = D_002417C0[0x199];
    for (i = 0; i < 8; ++i) count += (mask >> i) & 1;
    return count;
}
