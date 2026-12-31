// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void mobyBuildJointPoseMatrices_Metropolis(const unsigned char *moby, int count,
                                                   const int *joints, float *matrices);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void matrixCopy3x3To4x4_Metropolis(float *out, const void *src);
extern void matrixMultiply4x4_Metropolis(float *out, const float *a, const float *b);

void mobyBuildJointWorldMatrix_Metropolis(const unsigned char *moby, int joint, float *out)
{
    float orientation[16] __attribute__((aligned(16)));
    int joints[1];
    float scale = *(const float *)(moby + 0x2C) * (1.0f / 1024.0f);

    joints[0] = joint;
    mobyBuildJointPoseMatrices_Metropolis(moby, 1, joints, out);
    vecScale_Metropolis(out + 12, out + 12, scale);
    matrixCopy3x3To4x4_Metropolis(orientation, moby + 0xC0);
    matrixMultiply4x4_Metropolis(out, orientation, out);
    storeSumXYZ(out + 12, out + 12, (const float *)(moby + 0x10));
}
