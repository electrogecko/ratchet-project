// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeInt_Metropolis(int *time);
extern void mobyBuildJointWorldMatrix_Metropolis(const unsigned char *moby, int joint, float *out);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void gatlingTurretDrawMuzzleFlashQuads_Metropolis(void *moby);

void gatlingTurretMaybeDrawMuzzleFlash_Metropolis(unsigned char *moby)
{
    float matrix[16] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    unsigned char *state = *(unsigned char **)(moby + 0x68);

    if (!vaFastDecTimeInt_Metropolis((int *)(state + 0x270))) {
        mobyBuildJointWorldMatrix_Metropolis(moby, 3, matrix);
        vecNormalizeToLength_Metropolis(offset, matrix + 4, 0.3f);
        /* Retail updates the local translation before the draw call. */
        storeLoadedSumXYZ(matrix + 12, matrix + 12, offset);
        gatlingTurretDrawMuzzleFlashQuads_Metropolis(moby);
    }
}
