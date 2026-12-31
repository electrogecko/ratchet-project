// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern float vecLength_Metropolis(const float *vector);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern unsigned colorLerpFuncWrapper_Metropolis(unsigned first, unsigned last, float ratio);
extern float randomFloatRange_Metropolis(float low, float high);
extern int randomIntRangeInclusive_Metropolis(int low, int high);
extern void *vaPartType15Spawn_Metropolis(const void *pos, const void *vel, unsigned int colorA, unsigned int colorB, int count, int extra, float alpha);
extern int D_002412AC;

void vaPartType15UpdateColorLerpMoveShrink_Metropolis(unsigned char *part)
{
    unsigned char *state = part + 32;
    float *pos;
    float *velocity = (float *)state;
    float copy[4] __attribute__((aligned(16)));
    float child[4] __attribute__((aligned(16)));
    float random[4] __attribute__((aligned(16)));
    float speed, inverse;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }
    inverse = 1.0f / *(short *)(state + 24);
    *(float *)(part + 12) = *(short *)(part + 10) * *(float *)(state + 28) * inverse;
    pos = (float *)(part + 16);
    *(unsigned *)(part + 4) = colorLerpFuncWrapper_Metropolis(*(unsigned *)(state + 20),
        *(unsigned *)(state + 16), *(short *)(part + 10) * inverse);
    advanceParticle(pos, pos, velocity);
    velocity[2] -= 0.001f;

    /* Retail snapshots the updated position on the stack even when unused. */
    *(UyaQuadword *)copy = *(UyaQuadword *)(part + 16);

    if (*(short *)(state + 26) && (D_002412AC & 1)) {
        *(UyaQuadword *)random = 0;
        random[0] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        random[1] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        random[2] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        *(UyaQuadword *)child = *(UyaQuadword *)random;

        speed = vecLength_Metropolis(velocity);
        vecNormalizeToLength_Metropolis(child, child, speed * randomFloatRange_Metropolis(0.21f, 0.25f));
        storeLoadedSumXYZ(child, child, (float *)(part + 32));
        vecScale_Metropolis(child, child, randomFloatRange_Metropolis(0.75f, 0.95f));
        vaPartType15Spawn_Metropolis(pos, child, *(unsigned *)(part + 4), *(unsigned *)(state + 20),
            randomIntRangeInclusive_Metropolis(15, 20), 0, *(float *)(part + 12));
    } else {
        vecScale_Metropolis(velocity, velocity, 0.96f);
    }
}
