// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_quadword.h"

/* Return the full packed EE register. The four color bytes occupy the low word. */

UyaQuadword vaColorLerpFunc_Metropolis(unsigned int x, unsigned int y, float t)
{
    register UyaQuadword zero __asm__("$0");
    register int bits __asm__("$1");
    register UyaQuadword weight __asm__("vf1");
    register UyaQuadword a __asm__("vf2");
    register UyaQuadword b __asm__("vf3");
    register UyaQuadword result __asm__("$2");

    register UyaQuadword left __asm__("$4");
    register UyaQuadword right __asm__("$5");

    /* Treat the argument registers as packed operands for the two expansions. */
    __asm__ ("" : "=r"(zero), "=r"(left), "=r"(right) : "1"(x), "2"(y));
    left = __builtin_pextlb(zero, left);
    __asm__ ("mfc1 %0,%1" : "=r"(bits) : "f"(t));
    left = __builtin_pextlh(zero, left);
    right = __builtin_pextlb(zero, right);
    right = __builtin_pextlh(zero, right);

    __asm__ ("qmtc2 %1,%0" : "=j"(weight) : "r"(bits));
    __asm__ ("qmtc2 %1,%0" : "=j"(a) : "r"(left));
    __asm__ ("qmtc2 %1,%0" : "=j"(b) : "r"(right));
    __asm__ ("vsubx.w %0,vf0,%0x" : "+j"(weight));
    __asm__ ("vitof0.xyzw %0,%0" : "+j"(a));
    __asm__ ("vitof0.xyzw %0,%0" : "+j"(b));
    __asm__ ("vmulaw.xyzw ACC,%1,%0w\n\t"
             "vmaddx.xyzw %0,%2,%0x" : "+j"(weight) : "j"(a), "j"(b));
    __asm__ ("vftoi0.xyzw %0,%0" : "+j"(weight));
    __asm__ ("qmfc2 %0,%1" : "=r"(result) : "j"(weight));
    result = __builtin_ppach(zero, result);
    return __builtin_ppacb(zero, result);
}
