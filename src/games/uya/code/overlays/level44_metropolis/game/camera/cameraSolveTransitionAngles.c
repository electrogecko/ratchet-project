// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

extern float vecDot3_Metropolis(float *, float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float vecLength_Metropolis(float *);
extern float vaFastArcSin_Metropolis(float);
extern void vecRotateAroundAxis_Metropolis(float *, float *, float *, float);

void cameraSolveTransitionAngles_Metropolis(float *out, float *to, float *from,
    float *forward, float *right, float *up)
{
    float delta[4] __attribute__((aligned(16)));
    float vertical[4] __attribute__((aligned(16)));
    float flat[4] __attribute__((aligned(16)));
    float unit[4] __attribute__((aligned(16)));
    float rotated[4] __attribute__((aligned(16)));
    register float zero __asm__("$f22");
    float dot, length, angle;
    register float pitch __asm__("$f21");

    storeDifferenceXYZ(delta, to, from);
    /* Schedule the EE zero transfer after the VU result is stored. */
    __asm__ ("mtc1 $0,%0" : "=f"(zero) : "m"(*(UyaQuadword *)delta));
    dot = vecDot3_Metropolis(delta, up);
    vecNormalizeToLength_Metropolis(vertical, up, dot);
    storeLoadedDifferenceXYZ(flat, delta, vertical);

    dot = vecDot3_Metropolis(forward, flat);
    length = vecLength_Metropolis(flat);
    if (length == zero)
        length = 0.0001f;
    angle = 1.57079632679f - vaFastArcSin_Metropolis(dot / length);
    vecNormalizeToLength_Metropolis(unit, flat, 1.0f);
    if (vecDot3_Metropolis(right, unit) < zero)
        angle = -angle;
    out[0] = angle;

    vecRotateAroundAxis_Metropolis(rotated, forward, up, angle);
    dot = vecDot3_Metropolis(rotated, delta);
    length = vecLength_Metropolis(delta);
    if (length == zero)
        length = 0.0001f;
    pitch = 1.57079632679f - vaFastArcSin_Metropolis(dot / length);
    vecNormalizeToLength_Metropolis(unit, delta, 1.0f);
    dot = vecDot3_Metropolis(up, unit);
    angle = -pitch;
    if (dot < zero)
        angle = pitch;
    out[1] = angle;
    out[2] = vecLength_Metropolis(delta);
}
