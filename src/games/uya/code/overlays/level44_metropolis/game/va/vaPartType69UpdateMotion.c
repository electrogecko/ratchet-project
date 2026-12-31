// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_particle.h"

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

void func_00497BF8(unsigned char *part)
{
    ParticleMotion *motion;
    float offset[4] __attribute__((aligned(16)));
    float *position;
    int color;
    unsigned int alpha;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA))) {
        vaDeletePart_Metropolis(part);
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
    part[8] += motion->spin;
    *(float *)(part + 0xC) += motion->growth;
}
