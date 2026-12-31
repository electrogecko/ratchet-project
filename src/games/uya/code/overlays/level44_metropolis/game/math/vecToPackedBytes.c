// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_quadword.h"

/* Truncate each component and retain its low byte. The upper lanes are zero. */

UyaQuadword vecToPackedBytes_Metropolis(const float *src)
{
    register UyaQuadword zero __asm__("$0");
    register UyaQuadword v __asm__("vf1") = *(const UyaQuadword *)src;
    register UyaQuadword words __asm__("$1");
    register UyaQuadword halves __asm__("$2");

    __asm__ (".p2align 3" : "+j"(v));
    __asm__ ("vftoi0.xyzw %0,%0" : "+j"(v));
    __asm__ (".p2align 3" : "+j"(v));
    __asm__ ("qmfc2 %0,%1" : "=r"(words) : "j"(v));
    __asm__ (".p2align 3" : "+r"(words));
    /* The transfer to constant vf0 occupies the retail issue slot. */
    __asm__ volatile ("qmtc2 $0,vf0");
    /* Read the hardwired zero register as a full 128-bit operand. */
    __asm__ ("" : "=r"(zero));
    halves = __builtin_ppach(zero, words);
    return __builtin_ppacb(zero, halves);
}
