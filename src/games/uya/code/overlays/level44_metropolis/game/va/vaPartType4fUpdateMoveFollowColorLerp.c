// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern unsigned vaColorLerpFunc_Metropolis(unsigned a, unsigned b, float t);

void vaPartType4fUpdateMoveFollowColorLerp_Metropolis(unsigned char *part)
{
    unsigned char *state = (unsigned char *)((unsigned)part + 32);

    if (*(unsigned char **)(state + 28)) {
        *(float *)(state + 0) += *(float *)(state + 16);
        *(float *)(state + 4) += *(float *)(state + 20);
        *(float *)(state + 8) += *(float *)(state + 24);
        storeLoadedSumXYZ((float *)(part + 16),
                          (float *)(*(unsigned char **)(state + 28) + 16), (float *)state);
    } else {
        *(float *)(part + 16) += *(float *)(state + 16);
        *(float *)(part + 20) += *(float *)(state + 20);
        *(float *)(part + 24) += *(float *)(state + 24);
    }

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    /* Linked particles keep their RGB as alpha fades. */
    if (*(unsigned char **)(state + 28))
        *(unsigned *)(part + 4) = vaColorLerpFunc_Metropolis(
            *(unsigned *)(part + 4) & 0xFFFFFF, *(unsigned *)(part + 4),
            (float)(*(short *)(part + 10) - 1) / *(short *)(part + 10));
    else
        *(unsigned *)(part + 4) = vaColorLerpFunc_Metropolis(
            0, *(unsigned *)(part + 4),
            (float)(*(short *)(part + 10) - 1) / *(short *)(part + 10));
}
