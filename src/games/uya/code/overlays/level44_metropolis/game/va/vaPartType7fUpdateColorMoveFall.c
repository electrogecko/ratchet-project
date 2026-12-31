// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern unsigned vaColorLerpFunc_Metropolis(unsigned a, unsigned b, float t);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecCopy4_Metropolis(UyaQuadword *out, UyaQuadword *src);
extern void guiResolvePlayerRelativeVector_Metropolis(void *ctx, float *position, float *out);
extern int D_00242B3C;

void vaPartType7fUpdateColorMoveFall_Metropolis(unsigned char *part)
{
    unsigned char *state;
    float *position;
    float offset[4] __attribute__((aligned(16)));

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    state = (unsigned char *)((unsigned)part + 32);
    position = (float *)(part + 16);
    *(unsigned *)(part + 4) = vaColorLerpFunc_Metropolis(
        *(unsigned *)(state + 28), *(unsigned *)(state + 24),
        *(short *)(part + 10) * *(float *)(state + 12));

    {
        UyaQuadword next, velocity;

        /* Keep the paired VU0 loads and XYZ add together before the self-copy. */
        __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvadd.xyz %0,%0,%1"
                 : "=j"(next), "=j"(velocity)
                 : "m"(*(UyaQuadword *)position), "m"(*(UyaQuadword *)state) : "memory");
        storeParticleVector(position, next);
    }
    vecCopy4_Metropolis((UyaQuadword *)position, (UyaQuadword *)position);

    if (!D_00242B3C) {
        *(float *)(state + 8) -= *(short *)(state + 22) * 0.0078125f * 0.00027777778f;
    } else {
        guiResolvePlayerRelativeVector_Metropolis(0, position, offset);
        vecNormalizeToLength_Metropolis(offset, offset,
            -(*(short *)(state + 22) * 0.0078125f * 0.00027777778f));
        addOffset(position, position, offset);
    }
    part[8] += state[20];
    *(float *)(part + 12) += *(float *)(state + 16);
}
