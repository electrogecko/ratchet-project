#ifndef UYA_METROPOLIS_MATRIX_H
#define UYA_METROPOLIS_MATRIX_H

#include "metropolis_quadword.h"

/* VU0 hardwires vf0 to (0, 0, 0, 1). */
register UyaQuadword homogeneousOrigin __asm__("vf0");

static inline void initIdentity(UyaQuadword *out, int full)
{
    register UyaQuadword right __asm__("vf1");
    register UyaQuadword up __asm__("vf2");
    register UyaQuadword forward __asm__("vf3");
    register UyaQuadword origin __asm__("vf4");

    __asm__ ("vmulx.xyzw %0,vf0,vf0x" : "=j"(right));
    __asm__ ("vmulx.xyzw %0,vf0,vf0x" : "=j"(up));
    __asm__ ("vmr32.xyzw %0,vf0" : "=j"(forward));
    if (full)
        __asm__ ("vmove.xyzw %0,vf0" : "=j"(origin));
    __asm__ ("vaddw.x %0,%0,vf0w" : "+j"(right));
    __asm__ ("vaddw.y %0,%0,vf0w" : "+j"(up));
    out[0] = right;
    out[1] = up;
    out[2] = forward;
    if (full)
        out[3] = origin;
}

/* Euler microprogram returns four columns in vf20 through vf23.
 * The interlocked transfer waits for VU0 before the stores. */
static inline void fromEuler(UyaQuadword *out, const UyaQuadword *angles, int full)
{
    register UyaQuadword input __asm__("vf1");
    register UyaQuadword right __asm__("vf20");
    register UyaQuadword up __asm__("vf21");
    register UyaQuadword forward __asm__("vf22");
    register UyaQuadword origin __asm__("vf23");
    register int interlock __asm__("$1");

    input = *angles;
    __asm__ volatile ("vcallms 0xC80"
                      : "=j"(right), "=j"(up), "=j"(forward), "=j"(origin)
                      : "j"(input));
    __asm__ volatile ("qmfc2.i %0,%1" : "=r"(interlock) : "j"(right) : "memory");
    out[0] = right;
    out[1] = up;
    out[2] = forward;
    if (full)
        out[3] = origin;
}

/* The direction microprogram takes vf8 and produces vf14 through vf16. */
static inline void fromDirection(const UyaQuadword *direction, UyaQuadword *out, int full)
{
    register UyaQuadword input __asm__("vf8");
    register UyaQuadword right __asm__("vf14");
    register UyaQuadword up __asm__("vf15");
    register UyaQuadword forward __asm__("vf16");

    input = *direction;
    __asm__ volatile ("vcallms 0xE98\n\tvnop"
                      : "=j"(right), "=j"(up), "=j"(forward)
                      : "j"(input));
    out[0] = right;
    out[1] = up;
    out[2] = forward;
    if (full)
        out[3] = homogeneousOrigin;
}

#endif
