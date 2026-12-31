// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern int vaCollLineFix_Metropolis(float *start, float *end, int mask, void *ignore, int flags);
extern float D_00249FC0[4];
extern float D_0025BA20[4];
extern unsigned char D_001FE1A0[];
extern void randomScatterVectorWide_Metropolis(unsigned char *out, float min, float max);

void soundAdjustListenerVectorForCollision_Metropolis(float *out, float *listener)
{
    if (!listener)
        listener = D_00249FC0;
    randomScatterVectorWide_Metropolis((unsigned char *)out, 0.5f, 6.0f);
    storeLoadedSumXYZ(out, out, listener);
    if (vaCollLineFix_Metropolis(listener, out, 130, *(void **)(D_001FE1A0 + 68), 0)) {
        UyaQuadword hit, base;
        /* LineFix publishes all four lanes. Use the first lane for the
         * displacement of the 16-byte VU load before any other stores. */
        __asm__ ("lqc2 %0,%1" : "=j"(hit) : "m"(D_0025BA20[0]));
        base = loadVector(listener);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(hit) : "j"(base));
        storeVector(out, hit);
        vecScale_Metropolis(out, out, 0.75f);
        storeLoadedSumXYZ(out, out, listener);
    }
}
