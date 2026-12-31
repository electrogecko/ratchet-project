// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_quadword.h"

/* Clamp the converted words to signed 16-bit limits before packing. */

UyaQuadword vecToPackedShortsScaled_Metropolis(const float *src, float scale)
{
    register UyaQuadword zero __asm__("$0");
    register UyaQuadword v __asm__("vf1") = *(const UyaQuadword *)src;
    register UyaQuadword high __asm__("$2");
    register UyaQuadword low __asm__("$3");
    register int bits __asm__("$1");
    register UyaQuadword factor __asm__("vf2");
    register UyaQuadword words __asm__("$1");

    __asm__ ("ori %0,$0,32767" : "=r"(high));
    __asm__ ("mfc1 %0,%1" : "=r"(bits) : "f"(scale));
    high = __builtin_pextlw(high, high);
    __asm__ ("qmtc2 %1,%0" : "=j"(factor) : "r"(bits));
    high = __builtin_pextlw(high, high);
    __asm__ ("vmulx.xyzw %0,%0,%1x" : "+j"(v) : "j"(factor));
    __asm__ ("addi %0,$0,-32768" : "=r"(low));
    low = __builtin_pextlw(low, low);
    low = __builtin_pextlw(low, low);
    __asm__ ("vftoi0.xyzw %0,%0" : "+j"(v));
    __asm__ (".p2align 3" : "+j"(v));
    __asm__ ("qmfc2 %0,%1" : "=r"(words) : "j"(v));
    __asm__ (".p2align 3" : "+r"(words));
    words = __builtin_pminw(words, high);
    words = __builtin_pmaxw(words, low);
    /* Read the hardwired zero register as a full 128-bit operand. */
    __asm__ ("" : "=r"(zero));
    return __builtin_ppach(zero, words);
}
