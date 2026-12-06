/* shelf-compile-profile: shared */

extern void *vaGuberGetObjectByUID_Metropolis(int);

void *mobyGetDamagerFromUid90_Metropolis(unsigned char *moby)
{
    if (moby != 0)
    {
        return vaGuberGetObjectByUID_Metropolis(*(int *)(moby + 144));
    }
    return 0;
}
