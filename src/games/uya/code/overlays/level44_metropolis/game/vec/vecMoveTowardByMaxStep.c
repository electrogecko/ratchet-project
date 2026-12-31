// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern float vecLength_Metropolis(const float *vector);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);

float vecMoveTowardByMaxStep_Metropolis(float *pos, const float *target, float maxStep)
{
    float step[4] __attribute__((aligned(16)));
    float temp[4] __attribute__((aligned(16)));
    float distance, amount;
    UyaQuadword result;

    storeLoadedDifferenceXYZ(temp, target, pos);
    *(UyaQuadword *)step = *(UyaQuadword *)temp;
    amount = vecLength_Metropolis(step);
    distance = amount;
    if (amount > maxStep)
        amount = maxStep;
    else if (amount < -maxStep)
        amount = -maxStep;
    vecNormalizeToLength_Metropolis(step, step, amount);

    result = loadVector(pos);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(loadVector(step)));
    storeVector(pos, result);
    /* Keep the second copy of the updated position on the stack. */
    *(UyaQuadword *)temp = result;
    return distance - amount;
}
