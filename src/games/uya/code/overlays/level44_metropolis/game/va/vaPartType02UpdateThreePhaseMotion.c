// shelf-compile-profile: g8_opt_stack_vu0_fpu2_cvtsrc_ps2eeas

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern int D_002412AC;
extern void vecUnpackSignedUnitVector_Metropolis(float *out, const void *packed);
extern unsigned vaColorLerpFunc_Metropolis(unsigned a, unsigned b, float t);
extern void vecLerp3_Metropolis(float *out, const float *a, const float *b, float t);

static __inline__ void advancePosition(unsigned char *part, float *delta)
{
    UyaQuadword point, offset;

    __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvadd.xyz %0,%0,%1"
             : "=j"(point), "=j"(offset)
             : "m"(*(UyaQuadword *)(part + 16)), "m"(*(UyaQuadword *)delta) : "memory");
    storeParticleVector((float *)(part + 16), point);
}

void func_0048A790(unsigned char *part)
{
    unsigned char *state = part + 32;
    float delta[4] __attribute__((aligned(16)));
    float start[4] __attribute__((aligned(16)));
    float end[4] __attribute__((aligned(16)));

    if (D_002412AC & 1)
        part[8]++;

    if (*(short *)(state + 16)) {
        /* Retail clears the EE timer 0 count during the first phase. */
        *(volatile unsigned *)0x10000000 = 0;
        vecUnpackSignedUnitVector_Metropolis(delta, state);
        advancePosition(part, delta);
        *(unsigned *)(part + 4) = vaColorLerpFunc_Metropolis(
            *(unsigned *)(state + 8) & 0xffffff, *(unsigned *)(state + 8),
            1.0f - (float)*(short *)(part + 10) / *(short *)(state + 16));
        *(float *)(part + 12) = *(short *)(state + 22) * 1000;
        if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
            *(short *)(state + 16) = 0;
            *(short *)(part + 10) = *(short *)(state + 18);
        }
    } else if (*(short *)(state + 18)) {
        float t;

        vecUnpackSignedUnitVector_Metropolis(start, state);
        vecUnpackSignedUnitVector_Metropolis(end, part + 36);
        t = (float)*(short *)(part + 10) / *(short *)(state + 18);
        vecLerp3_Metropolis(delta, end, start, t);
        advancePosition(part, delta);
        *(float *)(part + 12) = ((*(short *)(state + 22) - *(short *)(state + 24)) * t +
                                *(short *)(state + 24)) * 1000.0f;
        *(unsigned *)(part + 4) = vaColorLerpFunc_Metropolis(
            *(unsigned *)(state + 12), *(unsigned *)(state + 8), t);
        if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
            *(short *)(state + 18) = 0;
            *(short *)(part + 10) = *(short *)(state + 20);
        }
    } else {
        vecUnpackSignedUnitVector_Metropolis(delta, part + 36);
        advancePosition(part, delta);
        *(unsigned *)(part + 4) = vaColorLerpFunc_Metropolis(
            *(unsigned *)(state + 12) & 0xffffff, *(unsigned *)(state + 12),
            (float)*(short *)(part + 10) / *(short *)(state + 20));
        *(float *)(part + 12) = *(short *)(state + 24) * 1000;
        if (vaFastDecTimeShort_Metropolis((short *)(part + 10)))
            vaDeletePart_Metropolis(part);
    }
}
