// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_quadword.h"

void vecRotateAroundAxis_Metropolis(float *out, const float *src, const float *axis, float angle)
{
    register UyaQuadword q __asm__("vf8") = *(const UyaQuadword *)axis;
    register unsigned int halfBits __asm__("$2") = 0x3f000000;
    register unsigned int exponent __asm__("$1");
    register UyaQuadword one __asm__("vf20");
    register UyaQuadword norm __asm__("vf9");
    register UyaQuadword half __asm__("vf11");
    register UyaQuadword radians __asm__("vf10");
    register UyaQuadword v __asm__("vf1");

    __asm__ ("mfc1 %0,%1" : "=r"(exponent) : "f"(angle));
    __asm__ ("vaddw.xyz %0,vf0,vf0w" : "=j"(one));
    __asm__ ("vmul.xyz %0,%1,%1" : "=j"(norm) : "j"(q));
    __asm__ ("qmtc2 %1,%0" : "=j"(half) : "r"(halfBits));
    __asm__ ("qmtc2 %1,%0" : "=j"(radians) : "r"(exponent));
    exponent >>= 23;
    __asm__ volatile ("vadday.x ACC,%0,%0y" : : "j"(norm));
    exponent &= 255;
    __asm__ volatile ("vmaddz.x %0,%1,%0z" : "+j"(norm) : "j"(one));
    __asm__ (".p2align 3" : "+j"(norm));
    __asm__ ("vmul.x %0,%1,%2" : "=j"(v) : "j"(radians), "j"(half));
    __asm__ ("addi %0,%0,-113" : "+r"(exponent));

    /* For |angle| below 2^-13, copy all four lanes unchanged. */
    if ((int)exponent > 0) {
        register unsigned int sync __asm__("$1");
        register UyaQuadword twice __asm__("vf9");
        register UyaQuadword w __asm__("vf10");
        register UyaQuadword x __asm__("vf11");
        register UyaQuadword y __asm__("vf12");
        register UyaQuadword z __asm__("vf13");
        register UyaQuadword colX __asm__("vf14");
        register UyaQuadword colY __asm__("vf15");
        register UyaQuadword colZ __asm__("vf16");
        register UyaQuadword xy __asm__("vf5");
        register UyaQuadword xz __asm__("vf6");
        register UyaQuadword yz __asm__("vf7");

        /* Form the unit quaternion using the half-angle sine and cosine. */
        __asm__ volatile ("vcallms 0xDB0" : "+j"(v));
        __asm__ volatile ("qmfc2.i %0,%1" : "=r"(sync) : "j"(v));
        __asm__ volatile ("vrsqrt Q,%0x,%1x" : : "j"(v), "j"(norm));
        __asm__ ("vmul.x %0,%1,%2" : "=j"(v) : "j"(radians), "j"(half));
        __asm__ volatile ("vcallms 0xDA0" : "+j"(v));
        __asm__ volatile ("qmfc2.i %0,%1" : "=r"(sync) : "j"(v));
        __asm__ volatile ("vmulq.xyz %0,%0,Q" : "+j"(q));
        __asm__ ("vmulx.w %0,vf0,%1x" : "+j"(q) : "j"(v));

        /* Doubled quaternion products supply all three rotation columns. */
        __asm__ ("vadd.xyzw %0,%1,%1" : "=j"(twice) : "j"(q));
        v = *(const UyaQuadword *)src;
        __asm__ ("vmulw.xyz %0,%1,%2w" : "=j"(w) : "j"(twice), "j"(q));
        __asm__ ("vmulx.xyz %0,%1,%2x" : "=j"(x) : "j"(twice), "j"(q));
        __asm__ ("vmuly.yz %0,%1,%2y" : "=j"(y) : "j"(twice), "j"(q));
        __asm__ ("vmulz.z %0,%1,%2z" : "=j"(z) : "j"(twice), "j"(q));

        __asm__ ("vaddz.y %0,vf0,%1z" : "=j"(colX) : "j"(w));
        __asm__ ("vaddx.z %0,vf0,%1x" : "=j"(colY) : "j"(w));
        __asm__ ("vaddy.x %0,vf0,%1y" : "=j"(xy) : "j"(x));
        __asm__ ("vaddz.x %0,vf0,%1z" : "=j"(xz) : "j"(x));
        __asm__ ("vaddz.y %0,vf0,%1z" : "=j"(yz) : "j"(y));
        __asm__ ("vsuby.z %0,vf0,%1y" : "+j"(colX) : "j"(w));
        __asm__ ("vsubx.y %0,%1,%2x" : "+j"(colY) : "j"(one), "j"(x));
        __asm__ ("vsubx.z %0,%1,%2x" : "=j"(colZ) : "j"(one), "j"(x));
        __asm__ ("vsuby.x %0,%1,%2y" : "+j"(colX) : "j"(one), "j"(y));
        __asm__ (".p2align 3" : "+j"(colX));
        __asm__ ("vsubz.x %0,%1,%2z" : "+j"(colY) : "j"(xy), "j"(w));
        __asm__ ("vaddy.x %0,%1,%2y" : "+j"(colZ) : "j"(xz), "j"(w));
        __asm__ ("vadd.yz %0,%0,%1" : "+j"(colX) : "j"(x));
        __asm__ ("vaddz.z %0,%0,%1z" : "+j"(colY) : "j"(y));
        __asm__ ("vsubx.y %0,%1,%2x" : "+j"(colZ) : "j"(yz), "j"(w));
        __asm__ ("vsubz.x %0,%0,%1z" : "+j"(colX) : "j"(z));
        __asm__ ("vsubz.y %0,%0,%1z" : "+j"(colY) : "j"(z));
        __asm__ ("vsuby.z %0,%0,%1y" : "+j"(colZ) : "j"(y));

        /* Rotate XYZ while retaining the source W lane. */
        __asm__ ("vmulax.xyz ACC,%1,%0x\n\t"
                 "vmadday.xyz ACC,%2,%0y\n\t"
                 "vmaddz.xyz %0,%3,%0z"
                 : "+j"(v) : "j"(colX), "j"(colY), "j"(colZ));
        *(UyaQuadword *)out = v;
        return;
    }
    /* Keep the copy load on the small-angle path. */
    __asm__ volatile ("" : : : "memory");
    v = *(const UyaQuadword *)src;
    __asm__ ("nop" : "+j"(v));
    *(UyaQuadword *)out = v;
}
