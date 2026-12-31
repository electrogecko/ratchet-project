// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DC938 D_001DC93C

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern int randomIntMod_Metropolis(int limit);
extern float randomFloatRange_Metropolis(float low, float high);
extern unsigned char *vaAllocPart_Metropolis(int type);
extern int func_0019D650(void);
extern float D_002481C8;
extern float D_001DC938, D_001DC93C;
extern unsigned char *D_00293004[];

unsigned char *vaPartType0bSpawn_Metropolis(
    const float *position, const float *velocity, unsigned color, unsigned target,
    int ticks, int spin, int mode, int frameArg, float scale, float spread)
{
    register int frame __asm__("$20") = frameArg;
    float delta[4] __attribute__((aligned(16)));
    float jitter[4] __attribute__((aligned(16)));
    unsigned char *part;

    if (!ticks)
        return 0;
    /* The first absolute load and the later D_001DC938 reads share an address at runtime. */
    if ((D_002481C8 > 0.85f || D_001DC93C > 0.85f) && !randomIntMod_Metropolis(3))
        return 0;
    if ((D_001DC938 > 0.9f || D_001DC93C > 0.9f) && !randomIntMod_Metropolis(2))
        return 0;
    if ((D_001DC938 > 1.0f || D_001DC93C > 1.0f) && !randomIntMod_Metropolis(1))
        return 0;

    part = vaAllocPart_Metropolis(11);
    if (part) {
        unsigned char *state;

        *(UyaQuadword *)(part + 16) = *(const UyaQuadword *)position;
        *(unsigned *)(part + 4) = color;
        part[9] = 164;
        part[3] = randomIntMod_Metropolis(100) < 20 ? 68 : 72;
        part[1] = 0;
        *(float *)(part + 12) = 0;
        part[8] = func_0019D650();
        part[2] = D_00293004[0][0];

        state = part + 32;
        *(UyaQuadword *)jitter = 0;
        jitter[0] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        jitter[1] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        jitter[2] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        *(UyaQuadword *)delta = *(UyaQuadword *)jitter;
        vecNormalizeToLength_Metropolis(delta, delta, spread);
        storeLoadedSumXYZ((float *)state, velocity, delta);

        *(float *)(state + 12) = spread * 0.75f;
        *(short *)(part + 10) = ticks;
        state[27] = ticks;
        state[24] = spin;
        *(float *)(state + 28) = scale;
        *(unsigned *)(state + 16) = color;
        *(unsigned *)(state + 20) = target;
        state[26] = mode;
        state[25] = frame;
    }
    return part;
}
