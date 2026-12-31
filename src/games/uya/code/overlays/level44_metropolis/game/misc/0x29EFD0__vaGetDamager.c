// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
extern void **vaGetMobyFunctions_Metropolis(void *moby);

void *vaGetDamager_Metropolis(char *moby)
{
    void *res = 0;
    void **fns;
    if (vaGetMobyFunctions_Metropolis(moby) != 0)
    {
        res = ((void *(*)(void *))vaGetMobyFunctions_Metropolis(moby)[8])(moby);
        if (res != 0)
        {
            return res;
        }
    }
    while (*(char **)(moby + 0xB8) != 0)
    {
        moby = *(char **)(moby + 0xB8);
    }
    fns = vaGetMobyFunctions_Metropolis(moby);
    if (fns != 0)
    {
        res = ((void *(*)(void *))fns[1])(moby);
    }
    return res;
}
