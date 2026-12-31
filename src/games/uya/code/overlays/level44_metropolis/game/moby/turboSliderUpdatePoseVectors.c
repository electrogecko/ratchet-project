// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern int vaCollLineFix_Metropolis(float *from, float *to, int flags, void *ignore, int mode);
extern float D_0025BA40[4];
extern void vecCross_Metropolis(float *out, const float *a, const float *b);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *matrix, float *angles);

void turboSliderUpdatePoseVectors_Metropolis(unsigned char *moby)
{
    float v[3][4] __attribute__((aligned(16)));
    float *up = (float *)(moby + 224);
    UyaQuadword position = *(UyaQuadword *)(moby + 16);

    *(UyaQuadword *)v[1] = position;
    storeLoadedSumXYZ(v[1], v[1], up);
    /* Keep the original position live through the first endpoint store. */
    __asm__ ("" : "+r"(position) : "m"(*(UyaQuadword *)v[1]));
    *(UyaQuadword *)v[2] = position;
    vecScale_Metropolis(v[0], up, -2.0f);
    storeLoadedSumXYZ(v[2], v[2], v[0]);

    if (vaCollLineFix_Metropolis(v[1], v[2], 4, moby, 0)) {
        float *forward = (float *)(moby + 192);
        float *side = (float *)(moby + 208);

        vecNormalizeToLength_Metropolis(v[0], D_0025BA40, 1.0f);
        *(UyaQuadword *)up = *(UyaQuadword *)v[0];
        vecCross_Metropolis(side, forward, up);
        vecCross_Metropolis(forward, up, side);
        matrixExtractEulerLikeRotation_Metropolis(forward, (float *)(moby + 240));
    }
}
