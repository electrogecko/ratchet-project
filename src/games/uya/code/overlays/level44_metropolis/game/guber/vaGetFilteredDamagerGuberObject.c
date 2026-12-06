/* shelf-compile-profile: shared */

struct DamagerGuber {
    unsigned char pad[3];
    unsigned char flags;
};

extern struct DamagerGuber *vaGetDamager_Metropolis(void *);

struct DamagerGuber *vaGetFilteredDamagerGuberObject_Metropolis(void *arg)
{
    struct DamagerGuber *g = vaGetDamager_Metropolis(arg);

    if (g != 0 && (g->flags & 0xf) == 0)
    {
        return g;
    }
    return 0;
}
