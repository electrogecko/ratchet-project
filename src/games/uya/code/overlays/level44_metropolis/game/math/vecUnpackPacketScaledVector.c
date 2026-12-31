// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void vecFromPackedBytes_Metropolis(float *out, unsigned int packed);
extern void vecScale_Metropolis(float *out, const float *src, float scale);

void vecUnpackPacketScaledVector_Metropolis(float *out, const unsigned int *packet)
{
    float bias[4] __attribute__((aligned(16)));

    *(UyaQuadword *)bias = 0;
    bias[2] = bias[1] = bias[0] = 3.1415925f;
    vecFromPackedBytes_Metropolis(out, *packet);
    vecScale_Metropolis(out, out, 0.0246399418f);
    subtractOffset(out, out, bias);
}
