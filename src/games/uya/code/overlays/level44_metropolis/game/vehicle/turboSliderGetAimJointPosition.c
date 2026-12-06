/* shelf-compile-profile: opt_stack */

typedef unsigned int u128 __attribute__((mode(TI)));

struct JointMtx {
    u128 r[4];
};

extern void mobyBuildJointWorldMatrix_Metropolis(void *, int, struct JointMtx *);

void turboSliderGetAimJointPosition_Metropolis(void *moby, u128 *out)
{
    struct JointMtx mtx;

    mobyBuildJointWorldMatrix_Metropolis(moby, 14, &mtx);
    *out = mtx.r[3];
}
