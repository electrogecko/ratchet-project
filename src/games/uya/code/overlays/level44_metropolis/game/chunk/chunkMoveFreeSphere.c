// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);
extern void effectMotionOffsetAlongAxis_Metropolis(
    float *position, float *motion, float *axis, float amount);
extern void matrixBuildRotation3x3FromVector_Metropolis(const float *rotation, void *matrix);
extern void matrixMultiply3x3_Metropolis(void *out, const void *left, const void *right);

void chunkMoveFreeSphere_Metropolis(unsigned char *chunk)
{
    /* Three vectors for the pivot correction, followed by the rotation matrix. */
    float temp[6][4] __attribute__((aligned(16)));
    float *position = (float *)(chunk + 0x10);
    void *basis = chunk + 0xC0;
    float *motion = *(float **)(chunk + 0x68);
    float *pivot = motion + 8;

    effectMotionOffsetAlongAxis_Metropolis(position, motion, motion, motion[18]);
    addLoadedOffset(position, position, motion);

    /* Keep the world-space pivot fixed as the basis rotates. */
    vecTransformByMatrix3_Metropolis(temp[0], pivot, basis);
    matrixBuildRotation3x3FromVector_Metropolis(motion + 4, temp[3]);
    matrixMultiply3x3_Metropolis(basis, temp[3], basis);
    vecTransformByMatrix3_Metropolis(temp[1], pivot, basis);
    storeLoadedDifferenceXYZ(temp[2], temp[1], temp[0]);
    subtractLoadedOffset(position, position, temp[2]);
}
