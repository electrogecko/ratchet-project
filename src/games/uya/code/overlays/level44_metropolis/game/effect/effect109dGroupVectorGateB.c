// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
extern float vecDistance3_Metropolis(float *, float *);
extern float vaFastArcTan_Metropolis(float, float);
extern float angleAbsDelta_Metropolis(float, float);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);

int effect109dGroupVectorGateB_Metropolis(float *origin, float *target, float radius, float heading)
{
    Vector delta, edge;
    float distance, left, right, width, a, b;

    storeLoadedDifferenceXYZ(edge, origin, target);
    *(UyaQuadword *)delta = *(UyaQuadword *)edge;
    distance = vecDistance3_Metropolis(origin, target);
    if (distance > radius * 3.0f)
        radius *= 1.5f;
    else if (distance > radius * 1.5f)
        radius *= 2.0f;
    else {
        float angle = vaFastArcTan_Metropolis(target[0] - origin[0], target[1] - origin[1]);
        if (angleAbsDelta_Metropolis(angle, heading) >= 1.57079637f)
            return 0;
        return 1;
    }

    edge[0] = -delta[1];
    edge[1] = delta[0];
    edge[2] = 0.0f;
    vecNormalizeToLength_Metropolis(edge, edge, radius);
    storeLoadedSumXYZ(edge, edge, target);
    left = vaFastArcTan_Metropolis(edge[0] - origin[0], edge[1] - origin[1]);

    edge[0] = delta[1];
    edge[1] = -delta[0];
    edge[2] = 0.0f;
    vecNormalizeToLength_Metropolis(edge, edge, radius);
    addOffset(edge, edge, target);
    right = vaFastArcTan_Metropolis(edge[0] - origin[0], edge[1] - origin[1]);

    width = angleAbsDelta_Metropolis(left, right);
    a = angleAbsDelta_Metropolis(left, heading);
    b = angleAbsDelta_Metropolis(right, heading);
    if (a > b)
        b = a;
    return b < width;
}
