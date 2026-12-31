// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D7DF4

#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern unsigned char *D_002930A0[];
/* The GP relocation resolves to 0x243684 at runtime. */
extern float D_001D7DF4;

typedef struct {
    float velocity[4];
    float floor;
    unsigned char spin;
    float gravity;
} ParticleMotion;

void vaPartType32UpdateMoveFrameCull_Metropolis(unsigned char *part)
{
    ParticleMotion *motion = (ParticleMotion *)(part + 32);
    float *position;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10)))
        motion->velocity[2] -= motion->gravity;

    position = (float *)(part + 16);
    {
        register UyaQuadword pos __asm__("vf1");
        register UyaQuadword velocity __asm__("vf2");
        /* Keep the position and velocity loads together for VU0. */
        __asm__ ("lqc2 %0,%2\n\t"
                 "lqc2 %1,%3\n\t"
                 "vadd.xyz %0,%0,%1"
                 : "=j"(pos), "=j"(velocity)
                 : "m"(*(UyaQuadword *)position), "m"(*(UyaQuadword *)motion->velocity) : "memory");
        storeParticleVector(position, pos);
    }

    part[8] += motion->spin;
    if (part[2] == D_002930A0[0][0])
        *(float *)(part + 12) += D_001D7DF4 * (1.0f / 60.0f) * 210000.0f;
    if (*(float *)(part + 24) < motion->floor)
        vaDeletePart_Metropolis(part);
}
