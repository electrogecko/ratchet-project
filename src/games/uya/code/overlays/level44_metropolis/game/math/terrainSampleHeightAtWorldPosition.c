// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

typedef float Vec[4] __attribute__((aligned(16)));
extern unsigned char *D_002484E0;
extern float D_002484A0, D_002484A8, D_002484D0, D_002484D4;
extern volatile float D_002484D8;
extern int D_00242E80;
extern int D_00264E80[];

float terrainSampleHeightAtWorldPosition_Metropolis(const float *position)
{
    Vec pos, cell;
    int sample;

    *(UyaQuadword *)pos = *(const UyaQuadword *)position;
    if (!D_002484E0)
        return 0;
    {
        UyaQuadword v = loadVector(pos), origin;
        __asm__("lqc2 %0,%1" : "=j"(origin) : "m"(D_002484A0));
        __asm__("vsub.xyz %0,%0,%1" : "+j"(v) : "j"(origin));
        storeVector(cell, v);
    }
    cell[0] /= D_002484D0;
    cell[1] /= D_002484D4;
    /* Retail admits exactly 256 on either axis. */
    if (cell[0] < 0 || cell[0] > 256 || cell[1] < 0 || cell[1] > 256)
        return 1023;
    if (D_00242E80 != *D_00264E80)
        return 1023;
    sample = D_002484E0[(int)cell[1] * 256 + (int)cell[0]];
    if (sample == 255)
        return 1023;
    return sample * D_002484D8 + D_002484A8;
}
