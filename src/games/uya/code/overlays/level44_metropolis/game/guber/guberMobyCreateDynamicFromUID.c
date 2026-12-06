/* shelf-compile-profile: opt_stack */

struct GuberDynamicMoby {
    unsigned char pad[52];
    unsigned short flags;
};

struct GuberDynamic {
    unsigned char pad0[24];
    struct GuberDynamicMoby *moby;
    short f1c;
    short pad1;
    int f20;
    unsigned char pad2[12];
    unsigned char f30;
};

struct GuberDynamicMobyFuncs {
    int pad[2];
    int f08;
};

extern struct GuberDynamic *guberObjectCreateFromUID_Metropolis(int, int);
extern struct GuberDynamicMoby *vaMobyCreateFunc_Metropolis(int, int);
extern void mobySpawnInitFromSource_Metropolis(struct GuberDynamicMoby *, int);
extern struct GuberDynamicMobyFuncs *vaGetMobyFunctions_Metropolis(struct GuberDynamicMoby *);
extern void guberMobyAttachToMoby_Metropolis(struct GuberDynamic *, struct GuberDynamicMoby *);

struct GuberDynamic *guberMobyCreateDynamicFromUID_Metropolis(int oclass, int uid, int src, int flag)
{
    struct GuberDynamic *g = guberObjectCreateFromUID_Metropolis(uid, -1);

    if (g != 0)
    {
        struct GuberDynamicMoby *m = vaMobyCreateFunc_Metropolis(oclass, 128);

        g->moby = m;
        mobySpawnInitFromSource_Metropolis(m, src);
        g->f1c = g->moby->flags;
        g->f20 = vaGetMobyFunctions_Metropolis(g->moby)->f08;
        guberMobyAttachToMoby_Metropolis(g, g->moby);
        *(unsigned char *)((unsigned char *)g + 44) = flag;
    }
    return g;
}
