// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_quadword.h"

void quatMultiply_Metropolis(float *out, const float *left, const float *right)
{
    register UyaQuadword a __asm__("vf1") = *(const UyaQuadword *)left;
    register UyaQuadword b __asm__("vf2") = *(const UyaQuadword *)right;
    register UyaQuadword scalar __asm__("vf3");
    register UyaQuadword dot __asm__("vf4");
    register UyaQuadword scaledB __asm__("vf5");
    register UyaQuadword scaledA __asm__("vf6");
    register UyaQuadword cross __asm__("vf7");
    register UyaQuadword product __asm__("vf8");
    register UyaQuadword ones __asm__("vf9");

    __asm__ ("vaddw.xyz %0,vf0,vf0w" : "=j"(ones));
    __asm__ ("vmul.w %0,%1,%2" : "=j"(scalar) : "j"(b), "j"(a));
    __asm__ ("vmul.xyz %0,%1,%2" : "=j"(dot) : "j"(b), "j"(a));
    __asm__ ("vmulw.xyz %0,%1,%2w" : "=j"(scaledB) : "j"(b), "j"(a));
    __asm__ ("vmulw.xyz %0,%1,%2w" : "=j"(scaledA) : "j"(a), "j"(b));
    __asm__ ("vopmula.xyz ACC,%1,%2\n\t"
             "vopmsub.xyz %0,%2,%1" : "=j"(cross) : "j"(a), "j"(b));
    __asm__ ("vadday.x ACC,%0,%0y\n\t"
             "vmaddz.x %0,%1,%0z" : "+j"(dot) : "j"(ones));

    /* XYZ = a.w*b.xyz + b.w*a.xyz + cross(a.xyz, b.xyz).
     * W = a.w*b.w - dot(a.xyz, b.xyz). */
    __asm__ ("vadd.xyz %0,%1,%2" : "=j"(product) : "j"(scaledB), "j"(scaledA));
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(product) : "j"(cross));
    __asm__ ("vsubx.w %0,%1,%2x" : "+j"(product) : "j"(scalar), "j"(dot));
    *(UyaQuadword *)out = product;
}
