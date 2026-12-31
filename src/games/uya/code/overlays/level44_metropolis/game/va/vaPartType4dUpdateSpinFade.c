// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);

void func_004944B0(unsigned char *part)
{
    float step[4] __attribute__((aligned(16)));
    float *position = (float *)(part + 0x10);
    float fraction;
    UyaQuadword delta;
    register float opacity __asm__("$f2");
    float spin;
    unsigned int alpha;
    register int rotation __asm__("$3");
    register float rounded __asm__("$f1");

    /* The W component divides the remaining timer value. Only XYZ contribute to motion. */
    *(UyaQuadword *)step = *(UyaQuadword *)(part + 0x20);
    fraction = *(short *)(part + 0xA) / step[3];
    step[3] = 0.0f;
    delta = *(UyaQuadword *)step;
    opacity = fraction * 38.0f;
    spin = fraction * 33.0f;

    /* Convert both scaled values through the same EE scratch register. */
    __asm__ ("cvt.w.s %2,%4\n\t"
             "mfc1 %0,%2\n\t"
             "cvt.w.s %2,%3\n\t"
             "mfc1 %1,%2"
             : "=r"(alpha), "=r"(rotation), "=&f"(rounded)
             : "f"(spin), "f"(opacity));
    alpha = (alpha << 24) | 0x808080;
    __asm__ ("" : "+r"(rotation), "+r"(alpha));
    part[8] = rotation;
    *(unsigned int *)(part + 4) = alpha;

    {
        UyaQuadword result = loadParticleVector(position);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(result) : "j"(delta));
        storeParticleVector(position, result);
    }
    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA)))
        vaDeletePart_Metropolis(part);
}
