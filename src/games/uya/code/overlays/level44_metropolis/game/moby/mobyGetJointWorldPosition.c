// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern void mobyBuildJointPoseMatrices_Metropolis(const unsigned char *moby, int count,
                                                   const int *joints, float *matrices);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);

void mobyGetJointWorldPosition_Metropolis(const unsigned char *moby, int joint, float *out)
{
    float pose[16] __attribute__((aligned(16)));
    int joints[1];
    float scale = *(const float *)(moby + 0x2C) * (1.0f / 1024.0f);

    joints[0] = joint;
    mobyBuildJointPoseMatrices_Metropolis(moby, 1, joints, pose);
    vecScale_Metropolis(out, pose + 12, scale);
    vecTransformByMatrix3_Metropolis(out, out, moby + 0xC0);
    storeSumXYZ(out, out, (const float *)(moby + 0x10));
}
