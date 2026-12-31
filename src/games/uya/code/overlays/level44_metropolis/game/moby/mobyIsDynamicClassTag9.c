// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: D_001DCD4C D_001DCD54

extern unsigned char *D_001DCD4C;
extern unsigned char *D_001DCD54;

int mobyIsDynamicClassTag9_Metropolis(unsigned char *moby)
{
    unsigned char *info;

    if (!moby)
        return 0;
    if ((unsigned)moby < (unsigned)D_001DCD4C ||
        (unsigned)moby > (unsigned)D_001DCD54)
        return 0;

    info = *(unsigned char **)(moby + 0x24);
    if (info && info[0x46] == 9)
        return 1;
    return 0;
}
