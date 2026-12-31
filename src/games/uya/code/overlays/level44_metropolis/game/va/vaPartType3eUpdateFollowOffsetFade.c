// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: D_001D7DF8

#include "metropolis_quadword.h"

extern float D_001D7DF8;
extern int D_002412A8;
extern void vaDeletePart_Metropolis(void *part);
extern void vecCopy4_Metropolis(UyaQuadword *out, UyaQuadword *src);

void vaPartType3eUpdateFollowOffsetFade_Metropolis(unsigned char *part)
{
    unsigned char *state = (unsigned char *)((unsigned)part + 32);
    int color;
    int alpha;
    int fade;

    if (!state)
        return;

    /* Keep the checked state distinct from the follow data address. */
    __asm__ ("" : "+r"(state));
    if (D_002412A8 == 7) {
        D_001D7DF8 = *(float *)(part + 12);
        *(float *)(part + 12) = 0;
    } else {
        *(float *)(part + 12) = D_001D7DF8;
    }

    if (state[2] != 1) {
        if (state[2] == 2) {
            unsigned char *follow = part + 32;
            *(float *)(part + 16) = *(float *)(*(unsigned char **)(follow + 4) + 16) + *(float *)(follow + 16);
            *(float *)(part + 20) = *(float *)(*(unsigned char **)(follow + 4) + 20) + *(float *)(follow + 20);
            *(float *)(part + 24) = *(float *)(*(unsigned char **)(follow + 4) + 24) + *(float *)(follow + 24);
        }

        /* Retail treats the high byte as signed before subtracting the fade. */
        color = *(int *)(part + 4);
        alpha = color >> 24;
        fade = *(short *)state;
        alpha -= fade;
        if (alpha <= 0) {
            vaDeletePart_Metropolis(part);
            return;
        }
        *(int *)(part + 4) = (color & 0xffffff) | ((unsigned)alpha << 24);
    }
    if (state[3])
        vecCopy4_Metropolis((UyaQuadword *)(part + 16), (UyaQuadword *)(part + 16));
}
