// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_quadword.h"

/* Load both complete poses before writing any of the three blended rows. */

static inline UyaQuadword blendPoseRow(UyaQuadword left, UyaQuadword right, UyaQuadword weight)
{
    __asm__ ("vmulaw.xyzw ACC,%0,%2w\n\t"
             "vmaddx.xyzw %0,%1,%2x" : "+j"(left) : "j"(right), "j"(weight));
    return left;
}

void guiAnimBlendPoseMatrix_Metropolis(float *out, const float *a, const float *b, float t)
{
    const UyaQuadword *left = (const UyaQuadword *)a;
    const UyaQuadword *right = (const UyaQuadword *)b;
    UyaQuadword *rows = (UyaQuadword *)out;
    register unsigned int bits __asm__("$1");
    register UyaQuadword weight __asm__("vf7");
    register UyaQuadword x __asm__("vf1");
    register UyaQuadword y __asm__("vf2");
    register UyaQuadword z __asm__("vf3");
    register UyaQuadword u __asm__("vf4");
    register UyaQuadword v __asm__("vf5");
    register UyaQuadword w __asm__("vf6");

    __asm__ ("mfc1 %0,%1" : "=r"(bits) : "f"(t));
    __asm__ ("qmtc2 %1,%0" : "=j"(weight) : "r"(bits));
    __asm__ ("vsubx.w %0,vf0,%0x" : "+j"(weight));
    __asm__ (".p2align 3" : "+j"(weight));
    x = left[0];
    y = left[1];
    z = left[2];
    u = right[0];
    v = right[1];
    w = right[2];
    x = blendPoseRow(x, u, weight);
    y = blendPoseRow(y, v, weight);
    z = blendPoseRow(z, w, weight);
    rows[0] = x;
    rows[1] = y;
    rows[2] = z;
}
