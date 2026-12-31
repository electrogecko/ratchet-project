// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);

typedef struct {
    float velocity[3];
    float gravity;
    float growth;
    unsigned char alphaStep;
    unsigned char spin;
} ParticleMotion;

void func_00497138(unsigned char *part)
{
    ParticleMotion *motion;
    float offset[4] __attribute__((aligned(16)));
    float *position;
    int color;
    unsigned int alpha;

    motion = (ParticleMotion *)(part + 0x20);
    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA))) {
        vaDeletePart_Metropolis(part);
        return;
    }
    color = *(int *)(part + 4);
    alpha = (color >> 24) + motion->alphaStep;
    *(unsigned int *)(part + 4) = (color & 0xFFFFFF) | (alpha << 24);

    offset[0] = motion->velocity[0];
    offset[1] = motion->velocity[1];
    offset[2] = motion->velocity[2];
    offset[3] = 0.0f;
    position = (float *)(part + 0x10);
    advanceParticle(position, position, offset);
    part[8] += motion->spin;
    *(float *)(part + 0xC) += motion->growth;
    motion->velocity[2] -= motion->gravity;
}
