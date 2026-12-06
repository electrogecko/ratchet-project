/* shelf-compile-profile: opt_stack */

struct MobyHelper18Funcs {
    int pad[6];
    int (*fn)(void *, int, void *);
};

extern struct MobyHelper18Funcs *vaGetMobyFunctionsByOClass_Metropolis(void *);

int mobyCallOClassHelper18_Metropolis(void *moby, int a1)
{
    int buf[4];
    struct MobyHelper18Funcs *f = vaGetMobyFunctionsByOClass_Metropolis(moby);

    if (f != 0 && f->fn != 0)
    {
        return f->fn(moby, a1, buf);
    }
    return 0;
}
