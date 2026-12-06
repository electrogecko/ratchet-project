/* shelf-compile-profile: shared */

typedef unsigned int u128 __attribute__((mode(TI)));

struct EffectPathMoby {
    unsigned char pad[104];
    u128 *pvar;
};

extern void effectPathVisualDrawCore_Metropolis(struct EffectPathMoby *, u128 *);

void effectPathVisualDeferredDraw_Metropolis(struct EffectPathMoby *moby)
{
    u128 tmp = *moby->pvar;

    effectPathVisualDrawCore_Metropolis(moby, &tmp);
}
