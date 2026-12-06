/* shelf-compile-profile: opt_stack */

extern void *vaGuberGetObjectByMoby_Metropolis(void *);
extern void *guberEventFindQueued_Metropolis(void *, int, int);

void *guberEventFindQueuedForMoby_Metropolis(void *moby, int a, int b)
{
    void *g = vaGuberGetObjectByMoby_Metropolis(moby);

    if (g != 0)
    {
        return guberEventFindQueued_Metropolis(g, a, b);
    }
    return 0;
}
