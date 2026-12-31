// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern unsigned int vaColorLerpFunc_Metropolis(float fraction, unsigned int start, unsigned int end);

typedef struct {
    float velocity[4];
    float rate;
    unsigned int end;
    unsigned int start;
    unsigned char spin;
} ColorMotion;

void func_004919F0(unsigned char *part)
{
    ColorMotion *motion = (ColorMotion *)(part + 0x20);
    float *position = (float *)(part + 0x10);
    float fraction;

    part[8] += motion->spin;
    advanceLoadedParticle(position, position, motion->velocity);
    fraction = *(short *)(part + 0xA) * motion->rate - 1.0f;
    __asm__ ("abs.s %0,%1" : "=f"(fraction) : "f"(fraction));
    *(unsigned int *)(part + 4) = vaColorLerpFunc_Metropolis(fraction, motion->start, motion->end);
    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA)))
        vaDeletePart_Metropolis(part);
}
