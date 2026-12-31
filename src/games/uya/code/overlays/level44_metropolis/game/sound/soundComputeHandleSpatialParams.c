// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));

extern float D_0024A3C0[];
extern void matrixTranspose3x3To4x4_Metropolis(float *, const float *);
extern void vecTransformByMatrix4_Metropolis(float *, const float *, const float *);
extern float vaFastArcTan_Metropolis(float, float);
extern float vecLength3_Metropolis(const float *);
extern float angleSubWrapPi_Metropolis(float, float);
extern float angleAddWrapPi_Metropolis(float, float);

int soundComputeHandleSpatialParams_Metropolis(float *handle, const float *source)
{
    Vector matrix[4], eye, delta, local;
    float angle;
    UyaQuadword neg;

    matrixTranspose3x3To4x4_Metropolis(matrix[0], D_0024A3C0);
    *(UyaQuadword *)eye = *(UyaQuadword *)((char *)D_0024A3C0 - 896);
    neg = loadVector(eye);
    __asm__ ("vsub.xyz %0,$vf0,%0" : "+j"(neg));
    storeVector(eye, neg);
    eye[3] = 1.0f;
    vecTransformByMatrix4_Metropolis(matrix[3], eye, matrix[0]);

    *(UyaQuadword *)local = *(UyaQuadword *)source;
    local[3] = 1.0f;
    vecTransformByMatrix4_Metropolis(local, local, matrix[0]);

    angle = -vaFastArcTan_Metropolis(local[0], local[1]);
    if (angle < 0)
        angle += 6.283185307f;

    /* Retail passes sp+80 here without first assigning this vector. */
    if (vecLength3_Metropolis(delta) < 2.0f) {
        if (handle[20] >= 0) {
            float change = angleSubWrapPi_Metropolis(angle, handle[20]);
            if (change > 0.2f)
                angle = angleAddWrapPi_Metropolis(handle[20], 0.2f);
            else if (change < -0.2f)
                angle = angleSubWrapPi_Metropolis(handle[20], 0.2f);
        }
        handle[20] = angle;
    } else {
        handle[20] = -1.0f;
    }

    return (int)(angle * 180.0f * 0.318309886f);
}
