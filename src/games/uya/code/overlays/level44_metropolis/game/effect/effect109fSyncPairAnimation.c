/* shelf-compile-profile: opt_stack */

struct Effect109fPairMoby;
struct Effect109fPairPVar {
    unsigned char pad[624];
    struct Effect109fPairMoby *other;
};

struct Effect109fPairMoby {
    unsigned char pad0[67];
    unsigned char anim;
    unsigned char pad1[36];
    struct Effect109fPairPVar *pvar;
};

extern void mobyAnimBlendToSequence_Metropolis(struct Effect109fPairMoby *, int, int, int);

void effect109fSyncPairAnimation_Metropolis(struct Effect109fPairMoby *moby, int anim, int a2, int a3)
{
    struct Effect109fPairPVar *pv = moby->pvar;

    if (moby->anim != anim)
    {
        mobyAnimBlendToSequence_Metropolis(moby, anim, a2, a3);
    }
    moby = pv->other;
    if (moby->anim != anim)
    {
        mobyAnimBlendToSequence_Metropolis(moby, anim, a2, a3);
    }
}
