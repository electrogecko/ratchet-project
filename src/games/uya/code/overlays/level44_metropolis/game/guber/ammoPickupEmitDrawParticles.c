/* The per-file profile keeps CVT.S.W and DIV.S together for the blend. */
extern void vecScale_Metropolis(float *out, const float *src, float scale);

extern int D_002412AC;
extern float D_001DB248, D_001DB24C;
extern int D_001DB254, D_001DB250;
extern int vaColorLerpFunc_Metropolis(int color, int end, float blend);
extern void *vaPartType3bSpawnFollowedLifetime_Metropolis(float *, int, unsigned char, int, int, int, int, int, float);

static inline float absolute(float value)
{
    float result;
    __asm__ ("abs.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}

void ammoPickupEmitDrawParticles_Metropolis(unsigned char *moby)
{
    float pos[4] __attribute__((aligned(16)));
    int i;
    unsigned char *state = *(unsigned char **)(moby + 104);
    vecScale_Metropolis(pos, (float *)moby, 0.0009765625f);
    for (i = 0; i < 4; ++i) {
        int tick = 255 - ((D_002412AC + i * 20) & 255);
        int color = vaColorLerpFunc_Metropolis(
            *(int *)(state + 40), *(int *)(state + 44), absolute(0.5f - tick / 255.0f));
        int phase = (unsigned char)D_002412AC;
        float size = (D_001DB248 + i * D_001DB24C) *
                     (*(float *)(moby + 44) / *(float *)(*(unsigned char **)(moby + 36) + 36));

        /* The second pair runs at twice the rate. Reverse each odd phase. */
        if (i & 2)
            phase *= 2;
        if (i & 1)
            phase = 255 - phase;
        vaPartType3bSpawnFollowedLifetime_Metropolis(pos, color, phase, D_001DB254, D_001DB250, 2, 0, 0, size);
    }
}
