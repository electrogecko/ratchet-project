// shelf-compile-profile: g8_opt_stack_nosched12_nodelay_ps2eeas

#include "metropolis_quadword.h"

/* Sum all four products in the order used by the VU accumulator. */
static inline UyaQuadword lengthSquared4(UyaQuadword value, UyaQuadword ones)
{
    register UyaQuadword squares __asm__("vf5");
    __asm__ ("vmul.xyzw %0,%1,%1" : "=j"(squares) : "j"(value));
    __asm__ ("vadday.x ACC,%0,%0y\n\t"
             "vmaddaz.x ACC,%1,%0z\n\t"
             "vmaddw.x %0,%1,%0w" : "+j"(squares) : "j"(ones));
    return squares;
}

void func_00452B18(float *out, const float *left, const float *right, float t)
{
    register int bits __asm__("$1");
    register UyaQuadword a __asm__("vf1");
    register UyaQuadword b __asm__("vf2");
    register UyaQuadword weights __asm__("vf3");
    register UyaQuadword blend __asm__("vf4");
    register UyaQuadword squared __asm__("vf5");
    register UyaQuadword dot __asm__("vf6");
    register UyaQuadword ones __asm__("vf7");
    register long pair __asm__("$9");

    __asm__ ("mfc1 %0,%1" : "=r"(bits) : "f"(t));
    __asm__ ("qmtc2 %1,%0" : "=j"(weights) : "r"(bits));
    a = *(const UyaQuadword *)left;
    b = *(const UyaQuadword *)right;
    __asm__ ("vsubx.w %0,vf0,%0x" : "+j"(weights));
    __asm__ ("vaddw.xyz %0,vf0,vf0w" : "=j"(ones));
    __asm__ ("vmulw.xyzw %0,%0,%1w" : "+j"(a) : "j"(weights));
    __asm__ ("vmulx.xyzw %0,%0,%1x" : "+j"(b) : "j"(weights));

    __asm__ ("vadd.xyzw %0,%1,%2" : "=j"(blend) : "j"(a), "j"(b));
    __asm__ ("vmul.xyzw %0,%1,%2" : "=j"(dot) : "j"(a), "j"(b));
    __asm__ ("vmul.xyzw %0,%1,%1" : "=j"(squared) : "j"(blend));
    __asm__ ("vaddax.y ACC,%0,%0x\n\t"
             "vmaddaz.y ACC,%1,%0z\n\t"
             "vmaddw.y %0,%1,%0w" : "+j"(dot) : "j"(ones));
    __asm__ ("vadday.x ACC,%0,%0y\n\t"
             "vmaddaz.x ACC,%1,%0z\n\t"
             "vmaddw.x %0,%1,%0w" : "+j"(squared) : "j"(ones));

    /* The sign of Y is the sign bit of the low pair. Flip the
     * second contribution for a negative weighted dot product. */
    __asm__ ("qmfc2 %0,%1" : "=r"(pair) : "j"(dot));
    if (pair < 0) {
        __asm__ ("vsub.xyzw %0,%1,%2" : "=j"(blend) : "j"(a), "j"(b));
        squared = lengthSquared4(blend, ones);
        __asm__ (".p2align 3" : "+j"(squared));
    }
    /* The shared normalization path has two idle cycles before VRSQRT. */
    __asm__ ("nop\n\tnop\n\t"
             "vrsqrt Q,vf0w,%2x\n\t"
             "vwaitq\n\t"
             "vmulq.xyzw %0,%1,Q" : "=j"(a) : "j"(blend), "j"(squared));
    *(UyaQuadword *)out = a;
}
