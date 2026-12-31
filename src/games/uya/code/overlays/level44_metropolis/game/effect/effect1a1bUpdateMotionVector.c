// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
extern float D_0025BA30[];
extern float vecLength_Metropolis(float *);
extern void vecNormalizeToLength_Metropolis(float *, float *, float);
extern float angleAddWrapPi_Metropolis(float, float);
extern float vaFastSinf_Metropolis(float);
extern int vaCollsphereFix_Metropolis(float *, int, u8 *, float);
extern int effect1a1bVectorWithinArenaBounds_Metropolis(float *);

void effect1a1bUpdateMotionVector_Metropolis(u8 *obj)
{
    float temp[4] __attribute__((aligned(16)));
    u8 *p = *(u8 **)(obj + 104);
    float speed, z;

    speed = vecLength_Metropolis((float *)(p + 688)) - 0.00166666671f;
    if (speed > 0.13333334f)
        speed = 0.13333334f;
    else if (speed < 0.0f)
        speed = 0.0f;

    vecNormalizeToLength_Metropolis((float *)(p + 688), (float *)(p + 688), speed);
    addOffset((float *)(obj + 16), (float *)(obj + 16), (float *)(p + 688));

    *(float *)(p + 564) = angleAddWrapPi_Metropolis(*(float *)(p + 564), *(float *)(p + 572));
    z = *(float *)(p + 504) + *(float *)(p + 568) * vaFastSinf_Metropolis(*(float *)(p + 564));
    if (*(short *)(p + 582))
        z += *(float *)(p + 560);
    z -= *(float *)(obj + 24);
    if (z > 0.0500000045f)
        z = 0.0500000045f;
    else if (z < -0.0500000045f)
        z = -0.0500000045f;
    *(float *)(p + 696) = z;

    *(UyaQuadword *)temp = *(UyaQuadword *)(obj + 16);
    temp[2] += 0.8f;
    if (vaCollsphereFix_Metropolis(temp, 0, obj, 0.8f)) {
        UyaQuadword hit;
        UyaQuadword pos = loadVector((float *)(obj + 16));

        /* Load the aligned contact vector with the symbol offset on lqc2. */
        __asm__ ("lqc2 %0,%1" : "=j"(hit) : "m"(*D_0025BA30));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(hit) : "j"(pos));
        storeVector(temp, hit);

        if (effect1a1bVectorWithinArenaBounds_Metropolis(temp)) {
            if (temp[2] > 0.0500000045f)
                temp[2] = 0.0500000045f;
            else if (temp[2] < -0.0500000045f)
                temp[2] = -0.0500000045f;
            addLoadedOffset((float *)(obj + 16), (float *)(obj + 16), temp);
        }
    }
}
