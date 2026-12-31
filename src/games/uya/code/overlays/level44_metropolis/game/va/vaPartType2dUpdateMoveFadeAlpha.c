// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D7DF0

#include "metropolis_vector.h"

extern float D_001D7DF0;
extern void vaDeletePart_Metropolis(unsigned char *part);

void vaPartType2dUpdateMoveFadeAlpha_Metropolis(unsigned char *part)
{
    unsigned char *state = (unsigned char *)((unsigned)part + 0x20);
    float *height;

    storeLoadedSumXYZ((float *)(part + 16), (float *)(part + 16), (float *)state);
    if (*(float *)(part + 16) < 2.0f || *(float *)(part + 16) > 1021.0f ||
        *(float *)(part + 20) < 2.0f || *(float *)(part + 20) > 1021.0f ||
        *(float *)(part + 24) < 2.0f || *(float *)(part + 24) > 1021.0f) {
        vaDeletePart_Metropolis(part);
        return;
    }

    *(float *)(part + 12) += *(float *)(state + 16);
    part[8]++;

    height = *(float **)(state + 20);
    if (height)
        *(float *)(part + 24) = *height + D_001D7DF0;

    if (--*(short *)(part + 0xA) == 0) {
        *(unsigned *)(part + 4) -= 0x01000000;
        *(short *)(part + 0xA) = 4;
    }
    if (!(*(unsigned *)(part + 4) & 0xFF000000))
        vaDeletePart_Metropolis(part);
}
