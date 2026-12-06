/* shelf-compile-profile: opt_stack */

struct MobyFuncs {
    int pad;
    void *(*getGuberObject)(void *);
};

extern struct MobyFuncs *vaGetMobyFunctions_Metropolis(void);

void *vaGuberGetObjectByMoby_Metropolis(void *moby)
{
    if (moby == 0)
    {
        return 0;
    }
    return vaGetMobyFunctions_Metropolis()->getGuberObject(moby);
}
