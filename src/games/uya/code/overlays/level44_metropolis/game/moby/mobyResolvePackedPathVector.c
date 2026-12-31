// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_quadword.h"

extern unsigned char D_262680[];

void mobyResolvePackedPathVector_Metropolis(void *moby, float *out)
{
    register unsigned int packed __asm__("$4");
    register unsigned char *base __asm__("$6");
    register unsigned int from __asm__("$1");
    register unsigned int to __asm__("$2");
    register int blend __asm__("$3");
    register UyaQuadword first __asm__("vf1");
    register UyaQuadword second __asm__("vf2");
    register UyaQuadword weight __asm__("vf3");
    register unsigned char *left __asm__("$1");
    register unsigned char *right __asm__("$2");

    __asm__ ("ld %0,%1" : "=r"(packed) : "m"(*(unsigned long *)((unsigned char *)moby + 0x38)));
    base = D_262680;
    __asm__ (".p2align 3" : "+r"(base));

    /* Each 64-byte path record stores its position at offset 16. */
    from = packed & 255;
    to = (unsigned int)packed >> 8;
    blend = (unsigned int)packed >> 16;
    __asm__ ("andi %0,%0,255" : "+r"(to));
    blend &= 255;
    from <<= 6;
    to <<= 6;
    if (blend <= 0) {
        __asm__ ("add %0,%1,%2" : "=r"(left) : "r"(from), "r"(base));
        __asm__ ("lqc2 %0,%1" : "=j"(first) : "m"(*(UyaQuadword *)(left + 16)));
        *(UyaQuadword *)out = first;
        return;
    }

    /* Convert the byte to a fraction of 256 via VU0's 12-bit fixed
     * point conversion. Interpolate XYZ and retain the first W. */
    blend <<= 4;
    __asm__ ("add %0,%1,%2" : "=r"(left) : "r"(from), "r"(base));
    __asm__ ("qmtc2 %1,%0" : "=j"(weight) : "r"(blend));
    __asm__ ("add %0,%1,%2" : "=r"(right) : "r"(to), "r"(base));
    first = *(UyaQuadword *)(left + 16);
    second = *(UyaQuadword *)(right + 16);
    __asm__ ("vitof12.x %0,%0" : "+j"(weight));
    __asm__ ("vsubx.w %0,vf0,%0x" : "+j"(weight));
    __asm__ ("vmulaw.xyz ACC,%0,%2w\n\t"
             "vmaddx.xyz %0,%1,%2x" : "+j"(first) : "j"(second), "j"(weight));
    *(UyaQuadword *)out = first;
}
