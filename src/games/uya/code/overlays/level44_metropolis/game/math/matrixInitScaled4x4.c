// shelf-compile-profile: g8_opt_stack_nosched1_ps2eeas

#include "metropolis_quadword.h"

void matrixInitScaled4x4_Metropolis(float scale, float *matrix)
{
    UyaQuadword *out = (UyaQuadword *)matrix;
    register UyaQuadword right __asm__("vf1");
    register UyaQuadword up __asm__("vf2");
    register UyaQuadword forward __asm__("vf3");
    register UyaQuadword origin __asm__("vf4");
    register UyaQuadword factor __asm__("vf5");
    register int bits __asm__("$1");

    __asm__ ("mfc1 %0,%2\n\t"
             "qmtc2 %0,%1" : "=r"(bits), "=j"(factor) : "f"(scale));
    __asm__ ("vmulx.xyzw %0,vf0,vf0x" : "=j"(right));
    __asm__ ("vmulx.xyzw %0,vf0,vf0x" : "=j"(up));
    __asm__ ("vmulx.xyzw %0,vf0,vf0x" : "=j"(forward));
    __asm__ ("vmove.xyzw %0,vf0" : "=j"(origin));
    __asm__ ("vaddx.x %0,%0,%1x" : "+j"(right) : "j"(factor));
    __asm__ ("vaddx.y %0,%0,%1x" : "+j"(up) : "j"(factor));
    __asm__ ("vaddx.z %0,%0,%1x" : "+j"(forward) : "j"(factor));
    out[0] = right;
    out[1] = up;
    out[2] = forward;
    out[3] = origin;
}
