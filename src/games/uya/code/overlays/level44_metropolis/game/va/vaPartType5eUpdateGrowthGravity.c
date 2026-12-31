// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);

void func_00496BC8(unsigned char *part)
{
    float step[4] __attribute__((aligned(16)));
    float *state = (float *)((unsigned)part + 32);

    state[4] += 0.001f;
    state[2] -= 0.003f;
    *(float *)(part + 12) = state[5] * state[4] * 210000.0f;
    *(UyaQuadword *)step = *(UyaQuadword *)state;

    {
        UyaQuadword point, offset;
        __asm__ ("lqc2 %1,%3\n\tlqc2 %0,%2"
                 : "=j"(point), "=j"(offset)
                 : "m"(*(UyaQuadword *)(part + 16)), "m"(*(UyaQuadword *)step) : "memory");
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(offset));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(part + 16)) : "j"(point) : "memory");
    }

    /* Alpha uses the timer before the decrement. */
    *(unsigned *)(part + 4) = ((unsigned)*(short *)(part + 10) << 24) | 0xFFD2D2;
    part[8] += *((unsigned char *)state + 24);
    if (vaFastDecTimeShort_Metropolis((short *)(part + 10)))
        vaDeletePart_Metropolis(part);
}
