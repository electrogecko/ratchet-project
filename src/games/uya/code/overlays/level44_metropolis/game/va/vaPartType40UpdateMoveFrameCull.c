// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D7E10

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern int D_001D7E10;
extern int randomIntMod_Metropolis(int range);
extern float randomFloatRange_Metropolis(float low, float high);
extern int randomIntRangeInclusive_Metropolis(int low, int high);
extern unsigned char *vaPartType0fSpawnColorLerpMoveSpin_Metropolis(
    const UyaQuadword *position, const UyaQuadword *velocity, unsigned color, unsigned endColor,
    int duration, int step, int texture, int blend, int frame, float size);

void vaPartType40UpdateMoveFrameCull_Metropolis(unsigned char *part)
{
    float *velocity = (float *)(part + 32);
    float *position;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10)))
        velocity[2] -= velocity[5];

    position = (float *)(part + 16);
    {
        UyaQuadword point, step;
        /* Keep the VU0 loads together after the scalar update. */
        __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvadd.xyz %0,%0,%1"
                 : "=j"(point), "=&j"(step)
                 : "m"(*(UyaQuadword *)position), "m"(*(UyaQuadword *)velocity) : "memory");
        storeParticleVector(position, point);
    }
    part[8] += 2;

    if (*(float *)(part + 24) < velocity[4]) {
        if (randomIntMod_Metropolis(D_001D7E10 - 1) == 0) {
            *(float *)(part + 24) = velocity[4];
            velocity[0] *= randomFloatRange_Metropolis(1.0f, 3.5f);
            velocity[1] *= randomFloatRange_Metropolis(1.0f, 3.5f);
            velocity[2] *= randomFloatRange_Metropolis(-1.0f, -1.5f);
            vaPartType0fSpawnColorLerpMoveSpin_Metropolis(
                (UyaQuadword *)position, (UyaQuadword *)velocity,
                *(unsigned *)(part + 4), *(unsigned *)(velocity + 6),
                randomIntRangeInclusive_Metropolis(60, 120), 0, part[2], part[3], 0,
                *(float *)(part + 12) * 0.5f);
        } else {
            *(float *)(part + 24) = velocity[4];
            velocity[0] += randomFloatRange_Metropolis(-5.0f, 5.0f) * 0.016666667f;
            velocity[1] += randomFloatRange_Metropolis(-5.0f, 5.0f) * 0.016666667f;
            velocity[2] *= randomFloatRange_Metropolis(-0.5f, -1.0f);
            vaPartType0fSpawnColorLerpMoveSpin_Metropolis(
                (UyaQuadword *)position, (UyaQuadword *)velocity,
                *(unsigned *)(part + 4), *(unsigned *)(velocity + 6),
                randomIntRangeInclusive_Metropolis(30, 60), 0, part[2], part[3], 0,
                *(float *)(part + 12) * 0.25f);
        }
        vaDeletePart_Metropolis(part);
    }
}
