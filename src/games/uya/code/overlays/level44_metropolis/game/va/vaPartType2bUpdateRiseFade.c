// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern void vaDeletePart_Metropolis(unsigned char *part);

void func_00490FB8(unsigned char *part)
{
    unsigned char *state = part + 32;
    int age = ++*(short *)(part + 10);
    int duration = *(short *)(state + 24);
    float t;
    unsigned char red, green, blue, alpha;

    if (age > duration) {
        vaDeletePart_Metropolis(part);
        return;
    }

    t = (float)age / duration;
    t = 1.0f - t;
    red = (int)(state[20] + t * -0.001f);
    green = (int)(state[21] + t * -0.0011f);
    blue = (int)(state[22] + t * -0.00111f);

    /* Retail assumes a nonzero fade interval once age reaches 30. */
    if (age < 30) {
        t = (float)age / 30.0f;
        alpha = (int)(state[23] * t);
    } else {
        t = (float)(age - 30) / (duration - 30);
        t = 1.0f - t;
        alpha = (int)(state[23] * t);
    }

    *(unsigned *)(part + 4) = ((unsigned)alpha << 24) | (blue << 16) | (green << 8) | red;
    part[8]++;
    advanceLoadedParticle((float *)(part + 16), (float *)(part + 16), (float *)state);
    *(float *)(state + 8) += 0.0005f;
}
