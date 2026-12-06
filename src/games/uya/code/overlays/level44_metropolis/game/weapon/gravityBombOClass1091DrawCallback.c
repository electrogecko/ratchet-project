/* shelf-compile-profile: opt_stack */

typedef unsigned int u128 __attribute__((mode(TI)));

struct GravDrawVec {
    float x;
    float y;
    float z;
    float w;
};

struct GravDrawPVar {
    unsigned char pad[40];
    int handle;
};

struct GravDrawMoby {
    u128 pad0;
    u128 pos;
    unsigned char pad1[72];
    struct GravDrawPVar *pvar;
    unsigned char pad2[62];
    short oclass;
};

extern int mobyValidateOClassEffectHandle_Metropolis(int, int);
extern void vaMobyDeleteFunc_Metropolis(struct GravDrawMoby *);
extern int fastBsphereCheck_Metropolis(struct GravDrawVec *, float);
extern void gravityBombOClass1091DrawPassA_Metropolis(struct GravDrawMoby *);
extern void gravityBombOClass1091DrawPassB_Metropolis(struct GravDrawMoby *);

void gravityBombOClass1091DrawCallback_Metropolis(struct GravDrawMoby *moby)
{
    struct GravDrawPVar *pv = moby->pvar;

    if (pv != 0)
    {
        if (mobyValidateOClassEffectHandle_Metropolis(moby->oclass, pv->handle) == 0)
        {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
        {
            struct GravDrawVec v;

            *(u128 *)&v = moby->pos;
            v.w = 2.0f;
            if (fastBsphereCheck_Metropolis(&v, 100.0f) != -1)
            {
                gravityBombOClass1091DrawPassA_Metropolis(moby);
                gravityBombOClass1091DrawPassB_Metropolis(moby);
            }
        }
    }
}
