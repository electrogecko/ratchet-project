// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecTransformByMatrix4_Metropolis(float *out, const float *src, const float *matrix);
extern void matrixFromEuler4x4_Metropolis(float *matrix, const float *angles);
extern void matrixMultiply4x4_Metropolis(float *out, const float *a, const float *b);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *matrix, float *angles);

void transformRotateAboutPivotOffset_Metropolis(unsigned char *object, const float *pivot, float x, float y, float z)
{
    struct {
        float pivot[4], before[4], after[4], shift[4];
        float basis[16], rotation[16], angles[4];
    } temp __attribute__((aligned(16)));
    float *angles = (float *)(object + 176);
    float *position = (float *)(object + 160);

    *(UyaQuadword *)temp.pivot = *(const UyaQuadword *)pivot;
    matrixFromEuler4x4_Metropolis(temp.basis, angles);
    vecTransformByMatrix4_Metropolis(temp.before, temp.pivot, temp.basis);
    temp.angles[0] = x;
    temp.angles[1] = y;
    temp.angles[2] = z;
    matrixFromEuler4x4_Metropolis(temp.rotation, temp.angles);
    matrixMultiply4x4_Metropolis(temp.basis, temp.basis, temp.rotation);
    vecTransformByMatrix4_Metropolis(temp.after, temp.pivot, temp.basis);

    /* Cancel the pivot displacement caused by the new rotation. */
    storeLoadedDifferenceXYZ(temp.shift, temp.before, temp.after);
    storeLoadedSumXYZ(position, position, temp.shift);
    matrixExtractEulerLikeRotation_Metropolis(temp.basis, angles);
}
