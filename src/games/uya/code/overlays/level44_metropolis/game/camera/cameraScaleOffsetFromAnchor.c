// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g0

#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern float vecDot3_Metropolis(const float *a, const float *b);
extern void cameraResolveAdjustedAnchor_Metropolis(void *camera, float *out, int active);
extern void cameraCopyPlayerAnchor_Metropolis(void *player, float *out);

void cameraScaleOffsetFromAnchor_Metropolis(unsigned char *camera, float *out, int adjusted, float scale)
{
    float vecs[2][4] __attribute__((aligned(16)));
    float *anchor = (float *)(camera + 0x60);
    float *axis;
    float projection;

    vecScale_Metropolis(vecs[0], anchor + 8, scale);
    if (adjusted)
        cameraResolveAdjustedAnchor_Metropolis(camera, vecs[1], 1);
    else
        cameraCopyPlayerAnchor_Metropolis(*(void **)(camera + 0x50), vecs[1]);

    storeLoadedSumXYZ(vecs[0], vecs[0], vecs[1]);
    axis = anchor + 12;
    projection = vecDot3_Metropolis(axis, vecs[0]);
    vecScale_Metropolis(out, axis, projection);
}
