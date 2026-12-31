// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vector[4] __attribute__((aligned(16)));
extern void vecNormalizeToLength_Metropolis(float *, float *, float);

void cameraResolveOcclusionCorrection_Metropolis(
    u8 *camera, float *out, float *point, float *hit, float *origin, float radius, float length)
{
    Vector difference, push, direction, end, start;
    u8 *p = *(u8 **)(camera + 112);

    storeLoadedDifferenceXYZ(difference, point, hit);
    vecNormalizeToLength_Metropolis(push, difference, radius);
    {
        register UyaQuadword offset __asm__("vf2") = loadVector(push);
        UyaQuadword pos = loadVector(point);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(pos) : "j"(offset));
        storeVector(point, pos);
    }

    storeLoadedDifferenceXYZ(direction, point, (float *)(p + 176));
    vecNormalizeToLength_Metropolis(direction, direction, length);

    /* Stage both endpoints together before computing the final correction.
     * The extra inputs preserve the VU0 load order and the lifetime of length. */
    {
        register UyaQuadword focus __asm__("vf2") = loadVector((float *)(p + 176));
        UyaQuadword vector = *(UyaQuadword *)direction;
        UyaQuadword source;
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(focus) : "j"(vector));
        __asm__ ("lqc2 %0,%1" : "=j"(source) : "m"(*(UyaQuadword *)origin), "j"(focus));
        __asm__ ("sqc2 %2,%0\n\tsqc2 %3,%1"
                 : "=m"(*(UyaQuadword *)start), "=m"(*(UyaQuadword *)end)
                 : "j"(source), "j"(focus));
    }
    {
        UyaQuadword a = loadVector(end);
        UyaQuadword b;
        __asm__ ("lqc2 %0,%1" : "=j"(b) : "m"(*(UyaQuadword *)start), "j"(a), "f"(length));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(a) : "j"(b));
        storeVector(out, a);
    }
}
