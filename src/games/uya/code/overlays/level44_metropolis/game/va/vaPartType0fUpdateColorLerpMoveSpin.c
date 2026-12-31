// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D5A1C

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern float vecLength_Metropolis(const float *vector);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern unsigned colorLerpFuncWrapper_Metropolis(unsigned first, unsigned last, float ratio);
extern void vecCopy4_Metropolis(float *out, float *src);
extern float randomFloatRange_Metropolis(float low, float high);
extern int randomIntRangeInclusive_Metropolis(int low, int high);
extern unsigned char *vaPartType0fSpawnColorLerpMoveSpin_Metropolis(
    const UyaQuadword *position, const UyaQuadword *velocity, unsigned color, unsigned endColor,
    int duration, int step, int texture, int blend, int frame, float size);
extern int D_001D5A1C;
extern int D_00242B3C;
extern void effectMotionGetMovementAxisVector_Metropolis(void *unused, float *axis, int positive);

void vaPartType0fUpdateColorLerpMoveSpin_Metropolis(unsigned char *part)
{
    unsigned char *state = part + 32;
    float *pos;
    float *velocity = (float *)state;
    float copy[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float child[4] __attribute__((aligned(16)));
    float random[4] __attribute__((aligned(16)));
    float speed;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }
    pos = (float *)(part + 16);
    *(float *)(part + 12) = *(short *)(part + 10) * *(float *)(state + 28) / *(short *)(state + 24);
    *(unsigned *)(part + 4) = colorLerpFuncWrapper_Metropolis(*(unsigned *)(state + 20),
        *(unsigned *)(state + 16), (float)*(short *)(part + 10) / *(short *)(state + 24));
    advanceParticle(pos, pos, velocity);
    if (D_00242B3C) {
        /* In this mode the helper scales the existing stack vector. */
        effectMotionGetMovementAxisVector_Metropolis(pos, axis, 0);
        vecScale_Metropolis(axis, axis, velocity[3]);
        advanceParticle(velocity, velocity, axis);
    } else {
        velocity[2] -= velocity[3];
    }

    /* Retail snapshots the updated position on the stack even when unused. */
    *(UyaQuadword *)copy = *(UyaQuadword *)(part + 16);
    if (*(float *)(part + 28) != 0.0f) {
        if (*(float *)(part + 28) == 2.0f)
            vecCopy4_Metropolis(pos, pos);
        *(float *)(part + 28) = 2.0f;
    }

    if (*(short *)(state + 26) && (D_001D5A1C & 1)) {
        *(UyaQuadword *)random = 0;
        random[0] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        random[1] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        random[2] = randomFloatRange_Metropolis(-1.0f, 1.0f);
        *(UyaQuadword *)child = *(UyaQuadword *)random;

        speed = vecLength_Metropolis(velocity);
        vecNormalizeToLength_Metropolis(child, child, speed * randomFloatRange_Metropolis(0.15f, 0.25f));
        storeLoadedSumXYZ(child, child, velocity);
        vecScale_Metropolis(child, child, randomFloatRange_Metropolis(0.75f, 0.95f));
        vaPartType0fSpawnColorLerpMoveSpin_Metropolis((UyaQuadword *)pos, (UyaQuadword *)child,
            *(unsigned *)(part + 4), *(unsigned *)(state + 20), randomIntRangeInclusive_Metropolis(15, 30),
            0, part[2], part[3], (int)*(float *)(part + 28), *(float *)(part + 12));
    } else {
        vecScale_Metropolis(velocity, velocity, 0.96f);
    }
}
