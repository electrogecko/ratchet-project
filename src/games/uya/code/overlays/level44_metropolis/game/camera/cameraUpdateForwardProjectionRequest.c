// shelf-compile-profile: g8_opt_stack_vu0_fpu2_divzero_ps2eeas_g8

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct { u8 bytes[1120]; } View;
extern View D_24A0A0[];
extern float vecDot3_Metropolis(float *, float *);
extern void vecScale_Metropolis(float *, float *, float);
extern float vecLength_Metropolis(float *);
extern float vaFastArcSin_Metropolis(float);
extern void vecCross_Metropolis(float *, float *, float *);
extern float angleSubWrapPi_Metropolis(float, float);
extern float func_00475208(float, float, float, float, float);

float cameraUpdateForwardProjectionRequest_Metropolis(u8 *camera, float *forward, float limit)
{
    u8 *view = D_24A0A0[*(int *)(camera + 148)].bytes;
    u8 *p = *(u8 **)(camera + 112);
    float *spring = (float *)(p + 384);
    float *axis = (float *)(view + 32);
    u8 *request = p + 480;
    float projection[4] __attribute__((aligned(16)));
    float a[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    float cross[4] __attribute__((aligned(16)));
    float result = 0.f;
    float dot, length, angle, sign, amount;

    vecScale_Metropolis(projection, axis, vecDot3_Metropolis(forward, axis));
    storeLoadedDifferenceXYZ(a, forward, projection);
    vecScale_Metropolis(projection, axis, vecDot3_Metropolis(spring, axis));
    {
        register UyaQuadword right __asm__("vf2") = loadVector(projection);
        UyaQuadword left = loadVector(spring);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(left) : "j"(right));
        storeVector(b, left);
    }

    dot = vecDot3_Metropolis(a, b);
    length = vecLength_Metropolis(a);
    if (length == 0.f)
        return result;
    length *= vecLength_Metropolis(b);
    if (length == 0.f)
        return result;

    angle = 1.57079633f - vaFastArcSin_Metropolis(dot / length);
    vecCross_Metropolis(cross, a, axis);
    sign = -1.f;
    if (vecDot3_Metropolis(cross, b) >= 0.f)
        sign = 1.f;
    result = angleSubWrapPi_Metropolis(3.14159265f, angle);
    if (limit != 0.f && __builtin_fabsf(result) > limit)
        return result;

    amount = func_00475208(-1.f, 0.f, 1.f, 0.f, result / 1.57079633f);
    if (amount > 1.f)
        amount = 1.f;
    *(float *)(request + 28) = amount * sign;
    return result;
}
