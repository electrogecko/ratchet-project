// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_particle.h"

extern int randomIntMod_Metropolis(int range);
extern void vaPartType2dSpawnMoveFadeAlpha_Metropolis(float *position, float scale,
                                                     float size, int mode, int flags);
extern void vecCopy4_Metropolis(float *dst, const float *src);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);

typedef struct {
    float velocity[3];
    float gravity;
    float growth;
    unsigned char alphaStep;
    unsigned char spin;
} ParticleMotion;

void func_004988F0(unsigned char *part)
{
    ParticleMotion *motion;
    float offset[4] __attribute__((aligned(16)));
    float *position;
    int color;
    unsigned int alpha;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA))) {
        vaDeletePart_Metropolis(part);
        if (randomIntMod_Metropolis(10) == 1)
            vaPartType2dSpawnMoveFadeAlpha_Metropolis((float *)(part + 0x10),
                                                     0.4f, 31500.001953125f, 0, -1);
        return;
    }
    motion = (ParticleMotion *)(part + 0x20);
    color = *(int *)(part + 4);
    alpha = (color >> 24) + motion->alphaStep;
    *(unsigned int *)(part + 4) = (color & 0xFFFFFF) | (alpha << 24);

    offset[0] = motion->velocity[0];
    offset[1] = motion->velocity[1];
    offset[2] = motion->velocity[2];
    offset[3] = 0.0f;
    position = (float *)(part + 0x10);
    {
        UyaQuadword result;
        UyaQuadword step;

        /* Keep the position read after the X step has been stored. */
        __asm__ ("lqc2 %0,%1" : "=j"(result)
                 : "m"(*(const UyaQuadword *)position), "m"(offset[0]));
        step = *(const UyaQuadword *)offset;
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(step));
        storeParticleVector(position, result);
    }
    /* Retail calls the copy routine with both pointers set to the position. */
    vecCopy4_Metropolis(position, position);
    motion->velocity[2] -= motion->gravity;
    if (*(float *)(part + 0x1C) != 0.0f) {
        if (*(float *)(part + 0x1C) == 2.0f)
            vecCopy4_Metropolis(position, position);
        *(float *)(part + 0x1C) = 2.0f;
    }
    part[8] += motion->spin;
    *(float *)(part + 0xC) += motion->growth;
}
