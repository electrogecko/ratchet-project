// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector pos, point;
    float phase, scale, step, speed;
} Trail;

extern void vecScale_Metropolis(float *, const float *, float);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern void quatSineHalfAngle_Metropolis(float *, const float *, float);
extern void vecRotateByQuatVector_Metropolis(float *, const float *, const float *);

void fluxRifleShotUpdateTrailSegment_Metropolis(Trail *trail, int index)
{
    Vector up, offset, delta, axis;

    *(UyaQuadword *)up = 0;
    up[2] = 1.0f;

    if ((float)index == 0.0f || __builtin_fabsf(trail[index].phase) < 0.00001f) {
        vecScale_Metropolis(offset, up, trail[index].scale);
    } else {
        storeLoadedDifferenceXYZ(delta, trail[index].point, trail[index - 1].point);
        vecNormalizeToLength_Metropolis(axis, delta, 1.0f);
        quatSineHalfAngle_Metropolis(axis, axis, trail[index].phase);
        vecRotateByQuatVector_Metropolis(offset, up, axis);
        vecScale_Metropolis(offset, offset, trail[index].scale);
    }

    storeLoadedSumXYZ(trail[index].pos, trail[index].point, offset);
    trail[index].pos[3] = 0.15f;
}
