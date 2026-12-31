#ifndef UYA_METROPOLIS_ENDPOINTS_H
#define UYA_METROPOLIS_ENDPOINTS_H

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecCopy4_Metropolis(float *out, const float *src);

typedef struct {
    float speed;
    float width;
    float scale;
    short lifetime;
} OffsetState;

#define PARTICLE_START ((float *)(part + 16))
#define PARTICLE_END ((float *)(part + 32))

static inline void updateParticleEndpoints(unsigned char *part, int slow)
{
    OffsetState *state = (OffsetState *)(part + 48);
    float offset[4] __attribute__((aligned(16)));
    float ratio;
    register UyaQuadword shift __asm__("vf2");

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }
    if (slow && *(short *)(part + 10) < 10)
        state->speed -= 0.0694444478f;

    subtractLoadedOffset(offset, PARTICLE_START, PARTICLE_END);
    offset[3] = 0.0f;
    vecNormalizeToLength_Metropolis(offset, offset, state->speed);
    {
        register UyaQuadword pos __asm__("vf1");
        pos = loadVector(PARTICLE_START);
        shift = loadVector(offset);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(pos) : "j"(shift));
        storeParticleVector(PARTICLE_START, pos);
    }
    /* Type 0x74 retains the first offset in vf2. Type 0x76 normalizes again. */
    if (slow)
        vecNormalizeToLength_Metropolis(offset, offset, state->speed);
    {
        register UyaQuadword pos __asm__("vf1");
        pos = loadVector(PARTICLE_END);
        if (slow)
            shift = loadVector(offset);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(pos) : "j"(shift));
        storeParticleVector(PARTICLE_END, pos);
    }

    /* Both endpoints are copied in place in the original. */
    vecCopy4_Metropolis(PARTICLE_START, PARTICLE_START);
    vecCopy4_Metropolis(PARTICLE_END, PARTICLE_END);

    ratio = (float)*(short *)(part + 10) / state->lifetime;
    PARTICLE_START[3] = state->width * ((state->scale - 1.0f) * ratio + 1.0f);
    if (*(short *)(part + 10) < part[8]) {
        unsigned int alpha = (unsigned int)(int)(((float)*(short *)(part + 10) / part[8]) * 127.0f) << 24;
        *(unsigned int *)(part + 4) = alpha | (*(unsigned int *)(part + 4) & 0xffffff);
        *(unsigned int *)(part + 12) = alpha | (*(unsigned int *)(part + 12) & 0xffffff);
    }
}

#undef PARTICLE_START
#undef PARTICLE_END

#endif
