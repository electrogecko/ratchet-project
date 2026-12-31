// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern int randomIntMod_Metropolis(int limit);
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

extern void *vaPartType2dSpawnMoveFadeAlpha_Metropolis(
    Vec4 *position, int extra, int color, float size, float rate);
extern unsigned char *vaPartType23SpawnGroundProbeFade_Metropolis(
    const UyaQuadword *position, const UyaQuadword *velocity, int mode, int value);

void vaPartType53UpdateRiseFrameCull_Metropolis(unsigned char *part)
{
    float *state = (float *)((unsigned)part + 32);
    float *position = (float *)(part + 16);

    state[4] += 0.0075f;
    state[2] -= state[3];
    *(float *)(part + 12) = state[5] * state[4] * 210000.0f;
    part[8] += ((unsigned char *)state)[26];
    advanceLoadedParticle(position, position, state);

    if (*(float *)(part + 24) <= state[7] && randomIntMod_Metropolis(6) == 1)
        vaPartType2dSpawnMoveFadeAlpha_Metropolis((Vec4 *)position, 0, -1, 0.4f, 31500.002f);
    if (randomIntMod_Metropolis(6) == 1 && *(short *)(state + 6) >= 50)
        vaPartType23SpawnGroundProbeFade_Metropolis(
            (const UyaQuadword *)(part + 16), (const UyaQuadword *)state, 1, 20);

    ++*(short *)(state + 6);
    if (vaFastDecTimeShort_Metropolis((short *)(part + 10)))
        vaDeletePart_Metropolis(part);
}
