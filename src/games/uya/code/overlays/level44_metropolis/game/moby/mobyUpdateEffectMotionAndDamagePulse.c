// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D72AC

typedef struct {
    char pad[24];
    unsigned char pulse, count, motion;
    char pad1[101];
    float samples[1][4];
} Effect;

extern int D_001D72AC;
extern void mobySpawnCollisionProbeA_Metropolis(void *, void *, int);
extern void mobyEmitType47ParticlesFromSurfaceSamples_Metropolis(void *, void *, int, int, int, int, int, int, int, float);
extern void mobySpawnRandomScatterProbe_Metropolis(void *, void *, int, int, int, int);
extern void mobySpawnCollisionProbeB_Metropolis(void *, void *, int);
extern int mobyUpdateEffectMotionStandard_Metropolis(void *, Effect *);
extern int mobyUpdateEffectMotionAlternate_Metropolis(void *, Effect *);

int mobyUpdateEffectMotionAndDamagePulse_Metropolis(void *moby, Effect *effect)
{
    int result = 0;

    /* A spawn callback can change the next pulse test. */
    if (effect->pulse == 1 && effect->count)
        mobySpawnCollisionProbeA_Metropolis(moby, effect->samples, effect->count);
    if (effect->pulse == 2 && effect->count)
        mobyEmitType47ParticlesFromSurfaceSamples_Metropolis(moby, effect->samples, effect->count,
            0x4f804020, 10, 16, 94, 0, 0, 1.2f);
    if (effect->pulse == 3 && effect->count)
        mobySpawnRandomScatterProbe_Metropolis(moby, effect->samples, effect->count, 0x4f804020, 2, 3);
    if (effect->pulse == 4 && effect->count)
        mobySpawnCollisionProbeB_Metropolis(moby, effect->samples, effect->count);

    switch (effect->motion) {
    case 0:
    case 1:
    case 2:
        if (!D_001D72AC)
            result = mobyUpdateEffectMotionStandard_Metropolis(moby, effect);
        else
            result = mobyUpdateEffectMotionAlternate_Metropolis(moby, effect);
        break;
    }
    if (result & 2)
        effect->pulse = 0;
    return result;
}
