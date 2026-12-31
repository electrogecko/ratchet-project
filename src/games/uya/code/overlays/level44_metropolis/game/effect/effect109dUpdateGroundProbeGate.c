// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;

extern void randomScatterVectorSmall_Metropolis(float *, float, float);
extern float collSampleRaisedPointLineHit_Metropolis(float *, int, float, int);
extern float vecDistance_Metropolis(float *, float *);
extern float effect109dLineProbeVisibilityFraction_Metropolis(float *, float *, int, u8 *, float);

int effect109dUpdateGroundProbeGate_Metropolis(u8 *obj)
{
    u8 *data = *(u8 **)(obj + 104);
    float scatter[4] __attribute__((aligned(16)));
    float *point = (float *)(data + 912);
    float *position = (float *)(obj + 16);

    randomScatterVectorSmall_Metropolis(scatter, 1.5f, 2.5f);
    scatter[2] = 0.0f;
    storeLoadedSumXYZ(point, scatter, (float *)(data + 864));
    *(float *)(data + 920) += 1.0f;
    *(float *)(data + 920) = collSampleRaisedPointLineHit_Metropolis(point, 0, 0.5f, 0) + 0.5f;

    if (vecDistance_Metropolis(point, position) > 7.0f) {
        *(int *)(data + 688) = 0;
        return 0;
    }
    if (effect109dLineProbeVisibilityFraction_Metropolis(position, point, 0, obj,
            *(float *)(data + 112)) > 0.9f) {
        *(int *)(data + 688) = 1;
        return 1;
    }
    *(int *)(data + 688) = 0;
    return 0;
}
