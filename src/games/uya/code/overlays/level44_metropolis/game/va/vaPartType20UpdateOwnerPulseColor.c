// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_quadword.h"

extern void vaDeletePart_Metropolis(unsigned char *part);
extern unsigned packColorRgba8_Metropolis(float r, float g, float b, float a);

void func_0048F030(unsigned char *part)
{
    float *state;
    unsigned char *owner;
    register unsigned char *current __asm__("$3");

    if (!part)
        return;

    state = (float *)(part + 32);
    owner = *(unsigned char **)state;
    if (!owner || (owner[32] & 0xF0) == 0xF0)
        goto invalid;
    *(UyaQuadword *)(part + 16) = *(UyaQuadword *)(owner + 16);
    state[1] += state[2];
    if (state[1] < 0.0f) {
invalid:
        vaDeletePart_Metropolis(part);
        return;
    }
    if (state[1] > 0.6f) {
        state[2] = -state[2];
        state[1] += state[2];
    }

    state[4] += -0.0174f;
    if (state[4] < 0.0f)
        state[4] = 0.0f;
    state[5] += -0.01446f;
    if (state[5] < 0.0f)
        state[5] = 0.0f;
    state[6] += -0.0015f;
    if (state[6] < 0.0f)
        state[6] = 0.0f;
    *(unsigned *)(part + 4) = packColorRgba8_Metropolis(state[4], state[5], state[6], state[1]);

    state[3] += 0.0011f;
    if (state[3] > 1.0f)
        state[3] -= 1.0f;
    part[8] = (int)(state[3] * 255.0f);

    current = *(unsigned char **)state;
    *(float *)(part + 12) = *(float *)(current + 44) * 100000.0f * 30.0f + 50000.0f;
}
