// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

typedef unsigned char u8;

extern u8 *mobyGetPVarStateObject_Metropolis(u8 *);
/* Interleave EE integer and float arguments in the order used by this caller. */
extern void emitGuardedImpact(u8 *, int, float *, float, float, float, float, u8,
    float, float, int, int, int, int, float, int, int, float)
    __asm__("effectEmitImpactBurst_Metropolis");

void mobySpawnImpactEffectUnlessStateObjectActive_Metropolis(u8 *moby, int mask, float *offset, int emit, int effect,
    float scale, float low, float high,
    float minZ, float maxZ, u8 sound, float gravity, float spin, int timer, int extra)
{
    u8 *state = mobyGetPVarStateObject_Metropolis(moby);

    if (!state || state[14] != 2)
        emitGuardedImpact(moby, mask, offset, low, high, minZ, maxZ, sound, gravity, spin,
            timer, extra, emit, effect, scale, 0, 3, 1.0f);
}
