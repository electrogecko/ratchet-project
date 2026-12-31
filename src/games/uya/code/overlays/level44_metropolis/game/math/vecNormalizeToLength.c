// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_quadword.h"

/* Normalize XYZ, retaining W. Zero length clears only the active lanes. */
void vecNormalizeToLength_Metropolis(float *out, const float *src, float length)
{
    register UyaQuadword value __asm__("vf1") = *(const UyaQuadword *)src;
    register UyaQuadword squared __asm__("vf2");
    register UyaQuadword factor __asm__("vf3");
    register unsigned long raw __asm__("$1");

    __asm__ ("vaddw.xyz %0,vf0,vf0w" : "=j"(factor));
    __asm__ ("vmul.xyz %0,%1,%1" : "=j"(squared) : "j"(value));
    __asm__ ("vadday.x ACC,%0,%0y\n\t"
             "vmaddz.x %0,%1,%0z" : "+j"(squared) : "j"(factor));
    __asm__ ("mfc1 %0,%1" : "=r"(raw) : "f"(length));
    __asm__ ("qmtc2 %1,%0" : "=j"(factor) : "r"(raw));
    __asm__ volatile ("vrsqrt Q,%0x,%1x" : : "j"(factor), "j"(squared));
    __asm__ ("qmfc2 %0,%1" : "=r"(raw) : "j"(squared));

    /* Inspect the low lane only. The divide runs in parallel with this test. */
    raw <<= 32;
    if (raw) {
        __asm__ volatile ("vwaitq\n\tvmulq.xyz %0,%0,Q" : "+j"(value));
        *(UyaQuadword *)out = value;
        return;
    }
    __asm__ ("vadd.xyz %0,vf0,vf0" : "+j"(value));
    /* Align the return and its delay slot as a pair. */
    __asm__ (".p2align 3" : "+j"(value));
    *(UyaQuadword *)out = value;
}
