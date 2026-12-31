// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D7DD4 D_001D7DD8

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern float vecDistance_Metropolis(const float *a, const float *b);
extern float D_001D7DD4, D_001D7DD8;

void func_0048EEB8(unsigned char *part)
{
    float motion[4] __attribute__((aligned(16)));
    float copy[4] __attribute__((aligned(16)));
    float result[4] __attribute__((aligned(16)));
    unsigned char *owner = *(unsigned char **)(part + 48);
    float *front, *back;
    float factor;
    unsigned char *ownerAfterScale;

    if (!owner || owner[32] == 254 || owner[32] == 253 ||
        vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    /* Retail stages both endpoint calculations through a second stack copy. */
    front = (float *)(part + 16);
    back = (float *)(part + 32);
    owner = *(unsigned char **)(part + 48);
    storeLoadedDifferenceXYZ(result, (float *)(owner + 16), front);
    *(UyaQuadword *)motion = *(UyaQuadword *)copy = *(UyaQuadword *)result;
    vecScale_Metropolis(motion, motion, D_001D7DD4);

    factor = D_001D7DD8;
    ownerAfterScale = *(unsigned char **)(part + 48);
    {
        UyaQuadword p = loadVector(motion);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(p) : "j"(loadVector((float *)(ownerAfterScale + 16))));
        storeParticleVector(result, p);
    }
    *(UyaQuadword *)front = *(UyaQuadword *)copy = *(UyaQuadword *)result;

    {
        UyaQuadword offset = loadParticleVector(back);
        UyaQuadword target = loadVector((float *)(ownerAfterScale + 16));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(target) : "j"(offset));
        storeVector(result, target);
    }
    *(UyaQuadword *)motion = *(UyaQuadword *)copy = *(UyaQuadword *)result;
    vecScale_Metropolis(motion, motion, factor);
    owner = *(unsigned char **)(part + 48);
    {
        UyaQuadword p = loadVector(motion);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(p) : "j"(loadVector((float *)(owner + 16))));
        storeParticleVector(result, p);
    }
    *(UyaQuadword *)back = *(UyaQuadword *)copy = *(UyaQuadword *)result;

    if (vecDistance_Metropolis(front, back) < 0.1f ||
        vecDistance_Metropolis(front, (float *)(*(unsigned char **)(part + 48) + 16)) < 1.0f)
        vaDeletePart_Metropolis(part);
}
