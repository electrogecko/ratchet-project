// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void vecFromPackedBytes_Metropolis(float *out, unsigned int packed);
extern void vecScale_Metropolis(float *out, const float *src, float scale);

void vecUnpackSignedUnitVector_Metropolis(float *out, const unsigned int *packet)
{
    float temp[2][4] __attribute__((aligned(16)));
    float factor;

    *(UyaQuadword *)temp[1] = 0;
    temp[1][2] = temp[1][1] = temp[1][0] = 127.0f;
    vecFromPackedBytes_Metropolis(temp[0], *packet);
    factor = temp[0][3] * 0.0001f;
    subtractLoadedOffset(temp[0], temp[0], temp[1]);
    vecScale_Metropolis(out, temp[0], factor);
}
