// shelf-compile-profile: g8_opt_stack_vu0_nosched1_ps2eeas_g0

#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern unsigned int vecToPackedBytes_Metropolis(const float *vector);

void vecDecodePiScaledVector_Metropolis(const float *vector, unsigned int *packet)
{
    float temp[2][4] __attribute__((aligned(16)));

    *(UyaQuadword *)temp[1] = 0;
    temp[1][1] = temp[1][0] = temp[1][2] = 3.1415925f;

    {
        UyaQuadword bias = loadVector(temp[1]);
        UyaQuadword value = loadVector(vector);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(value) : "j"(bias));
        storeVector(temp[0], value);
    }
    vecScale_Metropolis(temp[0], temp[0], 40.5845108f);
    *packet = vecToPackedBytes_Metropolis(temp[0]);
}
