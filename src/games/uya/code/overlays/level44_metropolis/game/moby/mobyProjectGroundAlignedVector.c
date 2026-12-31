// shelf-compile-profile: g16_opt_stack_vu0_ps2eeas_g0

#include "metropolis_vector.h"

extern int D_00249178;
extern int D_0024917C;
extern float D_00249180[4];
extern int worldTestContainingVolumeMask_Metropolis(float *height, float *normal, float x, float y, float z);
extern float vecDistance3_Metropolis(const float *a, const float *b);

static inline void setUpNormal(float *normal)
{
    UyaQuadword axis;
    __asm__ ("vmr32.xyzw %0,vf0" : "=j"(axis));
    storeVector(normal, axis);
}

float mobyProjectGroundAlignedVector_Metropolis(const float *point, float *normal)
{
    float height;
    float diff;

    if (D_00249178) {
        height = point[2];
        if (worldTestContainingVolumeMask_Metropolis(&height, normal, point[0], point[1], point[2]))
            return height;
    }

    /* The fallback uses strict height and distance limits. */
    if (D_0024917C) {
        diff = point[2] - D_00249180[2];
        __asm__ ("abs.s %0,%0" : "+f"(diff));
        if (diff < 0.5f && vecDistance3_Metropolis(point, D_00249180) < D_00249180[3]) {
            if (normal)
                setUpNormal(normal);
            return D_00249180[2];
        }
    }
    if (normal)
        setUpNormal(normal);
    return point[2];
}
