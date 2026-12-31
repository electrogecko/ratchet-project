// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);

void vaPartType1cUpdatePulsingAlphaMove_Metropolis(unsigned char *part)
{
    float *state = (float *)(part + 32);

    if (state[3] > 0.0f)
        state[1] += state[3] * 0.007f;
    else if (state[1] > 0.03f)
        state[1] += state[3] * 0.007f;
    else {
        state[1] += state[3] * 0.007f * 0.2f;
        *(float *)(part + 12) += 5460.0f;
    }

    if (state[1] <= 0.0244f || vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }
    if (state[1] >= 0.12f) {
        state[3] = -state[3];
        state[1] += state[3] * 0.007f;
    }

    *(float *)(part + 12) += 5460.0f;
    *(unsigned *)(part + 4) = (*(unsigned *)(part + 4) & 0xFFFFFF) |
                             ((unsigned)(int)(state[1] * 255.0f) << 24);
    state[2] += 0.002f;
    if (state[2] > 1.0f)
        state[2] -= 1.0f;
    part[8] = (int)(state[2] * 255.0f);

    {
        UyaQuadword velocity = loadParticleVector(state + 4);
        UyaQuadword position = loadParticleVector((float *)(part + 16));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(position) : "j"(velocity));
        storeParticleVector((float *)(part + 16), position);
    }
}
