// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef float Vec[4] __attribute__((aligned(16)));
extern void mobyBuildJointScratchPose_Metropolis(u8 *, int, unsigned int);
extern void vecFromPackedShorts_Metropolis(float *, unsigned long);
extern void vecTransformByMatrix4_Metropolis(float *, const float *, const void *);
extern void vecScale_Metropolis(float *, const float *, float);
extern void vecTransformByMatrix3_Metropolis(float *, const float *, const void *);
extern float vecDistance_Metropolis(const float *, const float *);

void mobyBuildBangleSegmentCenter_Metropolis(u8 *obj, int index, float *out)
{
    register float half __asm__("$f12");
    register float *dst __asm__("$4");
    register float *src __asm__("$5");
    Vec first, second, origin;
    u8 *model = *(u8 **)(obj + 36);
    short *pair = (short *)(model + 16 * model[44]);
    int joint;

    pair += 32 + 8 * index;
    joint = pair[3];

    if (joint < pair[7])
        joint = pair[7];
    if (joint >= 0)
        mobyBuildJointScratchPose_Metropolis(obj, joint + 1, 0x80000000);

    vecFromPackedShorts_Metropolis(first, *(unsigned long *)pair);
    vecFromPackedShorts_Metropolis(second, *(unsigned long *)(pair + 4));
    second[3] = first[3] = 1.0f;
    if (joint >= 0) {
        vecTransformByMatrix4_Metropolis(first, first, (void *)(0x70000000 + pair[3] * 64));
        vecTransformByMatrix4_Metropolis(second, second, (void *)(0x70000000 + pair[7] * 64));
    }

    vecScale_Metropolis(first, first, *(float *)(obj + 44) * (1.0f / 1024.0f));
    vecScale_Metropolis(second, second, *(float *)(obj + 44) * (1.0f / 1024.0f));
    vecTransformByMatrix3_Metropolis(first, first, obj + 192);
    vecTransformByMatrix3_Metropolis(second, second, obj + 192);

    /* Translate both endpoints with the same saved origin. */
    {
        UyaQuadword p = loadVector(first);
        UyaQuadword pos = loadVector((float *)(obj + 16));
        __asm__ volatile ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)origin) : "j"(pos));
        __asm__ volatile ("vadd.xyz %0,%0,%1" : "+j"(p) : "j"(pos));
        storeVector(first, p);
    }
    {
        register UyaQuadword q __asm__("vf2");
        UyaQuadword offset;

        /* Keep the scale arguments interleaved with the VU loads and add.
         * The offset load carries dst through unchanged. */
        half = 0.5f;
        __asm__ volatile ("lqc2 %0,%1" : "=j"(q) : "m"(*(UyaQuadword *)second), "f"(half));
        dst = out;
        __asm__ volatile ("lqc2 %0,%2" : "=j"(offset), "+r"(dst) : "m"(*(UyaQuadword *)origin));
        src = out;
        __asm__ volatile ("vadd.xyz %0,%0,%1" : "+j"(q) : "j"(offset), "r"(src));
        storeVector(second, q);
    }

    storeSumXYZ(out, first, second);
    vecScale_Metropolis(dst, src, half);
    out[3] = vecDistance_Metropolis(out, first);
}
