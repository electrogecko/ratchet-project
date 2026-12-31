// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern float D_0024130C;

void transformHistoryExtrapolatePositionWithAcceleration_Metropolis(
    float *out, int *stamp, int base, const float *velocity, const float *acceleration,
    const float *position, int first, int last, float minimum)
{
    float accel[4] __attribute__((aligned(16)));
    float linear[4] __attribute__((aligned(16)));
    float quadratic[4] __attribute__((aligned(16)));
    float temp[4] __attribute__((aligned(16)));
    UyaQuadword result;
    register UyaQuadword sum __asm__("vf1");
    float elapsed, frequency;
    int duration = last - first;

    if (duration < (int)minimum)
        duration = (int)minimum;

    /* Save acceleration before the position copy can overwrite it. */
    *(UyaQuadword *)accel = *(const UyaQuadword *)acceleration;
    *stamp = base + duration;
    frequency = D_0024130C * 1000.0f;
    *(UyaQuadword *)out = *(const UyaQuadword *)position;
    elapsed = (*stamp - last) / frequency;
    vecScale_Metropolis(linear, velocity, elapsed);
    vecScale_Metropolis(quadratic, accel, elapsed * 0.5f * elapsed);

    result = loadVector(out);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(loadVector(linear)));
    /* Publish the quadratic term before the intermediate position. */
    __asm__ ("sqc2 %2,%0\n\tsqc2 %3,%1"
             : "=m"(*(UyaQuadword *)temp), "=m"(*(UyaQuadword *)out)
             : "j"(loadVector(quadratic)), "j"(result));

    sum = loadVector(out);
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(sum) : "j"(loadVector(temp)));
    storeVector(out, sum);
}
