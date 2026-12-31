// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void vecCopy4_Metropolis(UyaQuadword *out, UyaQuadword *src);

void vaPartType58UpdateAlphaScaleFall_Metropolis(unsigned char *part)
{
    unsigned char *state;
    float *position;
    UyaQuadword point;
    float step[4] __attribute__((aligned(16)));

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    state = (unsigned char *)((unsigned)part + 32);
    position = (float *)(part + 16);
    step[3] = 0;
    *(float *)(state + 24) += *(short *)(state + 22) * 0.000610370014f;
    *(unsigned *)(part + 4) = (*(unsigned *)(part + 4) & 0xFFFFFF) |
                             ((unsigned)(int)*(float *)(state + 24) << 24);

    step[0] = *(float *)(state + 0);
    step[1] = *(float *)(state + 4);
    step[2] = *(float *)(state + 8);
    /* The color input keeps the alpha write ahead of the position load. */
    __asm__ ("lqc2 %0,%1" : "=j"(point)
             : "m"(*(UyaQuadword *)position), "m"(*(unsigned *)(part + 4)));
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(*(UyaQuadword *)step));
    *(UyaQuadword *)position = point;
    *(float *)(state + 8) -= *(float *)(state + 12);

    if (*(float *)(part + 28) != step[3]) {
        if (*(float *)(part + 28) == 2.0f)
            vecCopy4_Metropolis((UyaQuadword *)position, (UyaQuadword *)position);
        *(float *)(part + 28) = 2.0f;
    }
    part[8] += state[21];
    *(float *)(part + 12) += *(float *)(state + 16);
}
