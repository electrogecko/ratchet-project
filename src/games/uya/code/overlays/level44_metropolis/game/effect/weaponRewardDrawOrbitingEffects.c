/* The per-file profile keeps CVT.S.W and DIV.S together for the blend. */
extern void vecScale_Metropolis(float *out, const float *src, float scale);

extern int D_002412AC;
extern float D_001DC0EC, D_001DC0F0;
extern int D_001DC0F8, D_001DC0F4;
extern int vaColorLerpFunc_Metropolis(int color, int end, float blend);
extern void *vaPartType3bSpawnFollowedLifetime_Metropolis(float *, int, unsigned char, int, int, int, int, int, float);

static inline float absolute(float value)
{
    float result;
    __asm__ ("abs.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}

void weaponRewardDrawOrbitingEffects_Metropolis(unsigned char *moby)
{
    float pos[4] __attribute__((aligned(16)));
    int i;

    vecScale_Metropolis(pos, (float *)moby, 0.0009765625f);
    for (i = 0; i < 4; ++i) {
        int tick = 255 - ((D_002412AC + i * 20) & 255);
        int color = vaColorLerpFunc_Metropolis(
            0x200ad7ec, 0x5ae9f8, absolute(0.5f - tick / 255.0f));
        int phase = (unsigned char)D_002412AC;
        float size = (D_001DC0EC + i * D_001DC0F0) *
                     (*(float *)(moby + 44) / *(float *)(*(unsigned char **)(moby + 36) + 36));

        /* The second pair runs at twice the rate. Reverse each odd phase. */
        if (i & 2)
            phase *= 2;
        if (i & 1)
            phase = 255 - phase;
        vaPartType3bSpawnFollowedLifetime_Metropolis(pos, color, phase, D_001DC0F8, D_001DC0F4, 2, 0, 0, size);
    }
}
