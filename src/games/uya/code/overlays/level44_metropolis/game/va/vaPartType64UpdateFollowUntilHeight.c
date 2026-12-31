// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D7DF4

#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern unsigned char *D_00293168[];
/* The GP relocation resolves to 0x243684 at runtime. */
extern float D_001D7DF4;

typedef struct {
    float velocity[4];
    float floor;
    unsigned char spin;
    float gravity;
    float *offset;
} ParticleMotion;

void vaPartType64UpdateFollowUntilHeight_Metropolis(unsigned char *part)
{
    ParticleMotion *motion = (ParticleMotion *)(part + 32);
    float *position;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10)))
        motion->velocity[2] -= motion->gravity;

    position = (float *)(part + 16);
    advanceLoadedParticle(position, position, motion->velocity);
    if (motion->offset)
        advanceParticle(position, position, motion->offset);

    part[8] += motion->spin;
    if (part[2] == D_00293168[0][0])
        *(float *)(part + 12) += D_001D7DF4 * (1.0f / 60.0f) * 210000.0f;
    if (*(float *)(part + 24) < motion->floor)
        vaDeletePart_Metropolis(part);
}
