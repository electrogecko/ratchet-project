// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_quadword.h"

/* Three packed groups of four halfwords expand into three VU registers. */

void guiAnimDecodePackedPoseMatrix_Metropolis(const unsigned long *packed, float *out)
{
    UyaQuadword *rows = (UyaQuadword *)out;
    register UyaQuadword zero __asm__("$0");
    register UyaQuadword rotation __asm__("$1");
    register UyaQuadword scale __asm__("$2");
    register UyaQuadword translation __asm__("$3");
    register UyaQuadword q __asm__("vf1");
    register UyaQuadword s __asm__("vf2");
    register UyaQuadword t __asm__("vf3");

    /* Read the hardwired zero register as a quadword. */
    __asm__ ("" : "=r"(zero));
    __asm__ ("ld %0,%1" : "=r"(rotation) : "m"(packed[0]));
    __asm__ (".p2align 3" : "+r"(rotation));
    __asm__ ("ld %0,%1" : "=r"(scale) : "m"(packed[1]));
    rotation = __builtin_pextlh(rotation, zero);
    __asm__ ("ld %0,%1" : "=r"(translation) : "m"(packed[2]));
    __asm__ ("psraw %0,%0,16" : "+r"(rotation));
    scale = __builtin_pextlh(scale, zero);
    __asm__ ("qmtc2 %1,%0" : "=j"(q) : "r"(rotation));
    __asm__ ("psrlw %0,%0,13" : "+r"(scale));
    /* The transfer to constant vf0 occupies an issue slot. */
    __asm__ volatile ("qmtc2 $0,vf0");
    translation = __builtin_pextlh(translation, zero);
    __asm__ ("qmtc2 %1,%0" : "=j"(s) : "r"(scale));
    __asm__ ("psraw %0,%0,16" : "+r"(translation));
    __asm__ ("qmtc2 %1,%0" : "=j"(t) : "r"(translation));

    /* Rotation uses signed Q15. Scale uses unsigned values divided by 4096.
     * Only XYZ are converted for scale and translation. */
    __asm__ ("vitof15.xyzw %0,%0" : "+j"(q));
    __asm__ ("vitof15.xyz %0,%0" : "+j"(s));
    __asm__ ("vitof0.xyz %0,%0" : "+j"(t));
    rows[0] = q;
    rows[1] = s;
    __asm__ (".p2align 3" : "+j"(t));
    rows[2] = t;
}
