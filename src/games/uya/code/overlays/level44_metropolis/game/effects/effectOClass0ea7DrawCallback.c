/* shelf-compile-profile: g8_opt_stack_fast */
extern void effectOClass0ea7DrawEffectTex_Metropolis(float, const float *, unsigned int, unsigned int, void *);

void effectOClass0ea7DrawCallback_Metropolis(unsigned char *moby)
{
    unsigned char *pvar = *(unsigned char **)(moby + 0x0068);
    effectOClass0ea7DrawEffectTex_Metropolis(
        *(float *)(moby + 0x002C) * 90.0f,
        (const float *)(moby + 0x0010),
        *(unsigned int *)(pvar + 0x40), *(unsigned int *)(pvar + 0x44), moby);
}
