// shelf-compile-profile: g8_opt_stack_vu0_noczd_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern unsigned vaColorLerpFunc_Metropolis(unsigned a, unsigned b, float t);
extern unsigned char *D_00292FF8[];

void vaPartType08UpdateMoveColorLerpFrame_Metropolis(unsigned char *part)
{
    unsigned char *state = (unsigned char *)((unsigned)part + 32);
    unsigned color;
    int ticks, duration;

    storeLoadedSumXYZ((float *)(part + 16), (float *)(part + 16), (float *)state);
    if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    *(float *)(part + 12) += *(float *)(state + 28);
    color = vaColorLerpFunc_Metropolis(*(unsigned *)(state + 20), *(unsigned *)(state + 16),
                                      (float)*(short *)(part + 10) / *(int *)(state + 24));
    *(unsigned *)(part + 4) = color;
    ticks = *(short *)(part + 10);
    if (ticks < 6)
        *(unsigned *)(part + 4) = (color & 0xFFFFFF) | ((unsigned)(ticks * (int)(color >> 24) / 6) << 24);

    /* Retail assumes a nonzero duration and ten animation frames. */
    duration = *(int *)(state + 24);
    part[2] = D_00292FF8[0][(duration - *(short *)(part + 10)) * 10 / duration];
}
