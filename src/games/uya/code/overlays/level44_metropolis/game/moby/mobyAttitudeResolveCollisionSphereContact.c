// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);

extern int vaCollsphereFix_Metropolis(float *center, int flags, void *moby, float radius);
typedef struct {
    unsigned char pad[24];
    void *object;
    int flags;
    float normal[4];
    float point[4];
} Contact;
extern Contact D_0025BA00;

int mobyAttitudeResolveCollisionSphereContact_Metropolis(unsigned char *moby, unsigned char *state)
{
    float center[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float forward[4] __attribute__((aligned(16)));

    int flags;

    if (*(int *)(state + 56) & 0x400) {
        vecNormalizeToLength_Metropolis(offset, (float *)(moby + 224),
                                       *(float *)(state + 4) + *(float *)state);
    } else {
        clearQuadword(offset);
        offset[2] = *(float *)(state + 4) + *(float *)state;
    }
    if (*(float *)(state + 236) != 0.0f) {
        vecNormalizeToLength_Metropolis(forward, (float *)(moby + 192), *(float *)(state + 236));
        storeLoadedSumXYZ(offset, offset, forward);
    }
    flags = *(int *)(state + 56);
    {
        register UyaQuadword displacement __asm__("vf2");
        register UyaQuadword pos __asm__("vf1");
        __asm__ ("lqc2 %0,%1" : "=j"(displacement) : "m"(*(UyaQuadword *)offset));
        /* The flags load precedes the position read. */
        __asm__ ("lqc2 %0,%1" : "=j"(pos) : "m"(*(UyaQuadword *)(moby + 16)), "r"(flags));
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(pos) : "j"(displacement));
        storeVector(center, pos);
    }
    if (vaCollsphereFix_Metropolis(center, (flags & 2) ? 6 : 4, moby, *(float *)state)) {
        *(void **)(state + 132) = D_0025BA00.object;
        *(UyaQuadword *)(state + 96) = *(UyaQuadword *)D_0025BA00.normal;
        if (D_0025BA00.object && D_0025BA00.flags < 0 && D_0025BA00.point[2] > center[2])
            D_0025BA00.point[2] = center[2];

        /* Convert the corrected sphere center back to the object origin. */
        *(UyaQuadword *)center = *(UyaQuadword *)D_0025BA00.point;
        {
            register UyaQuadword contact __asm__("vf1") = loadVector(center);
            register UyaQuadword delta __asm__("vf2");
            __asm__ ("lqc2 %0,%1" : "=j"(delta)
                     : "m"(*(UyaQuadword *)offset), "m"(*(UyaQuadword *)center));
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(contact) : "j"(delta));
            storeVector((float *)(moby + 16), contact);
        }
        return 1;
    }
    return 0;
}
