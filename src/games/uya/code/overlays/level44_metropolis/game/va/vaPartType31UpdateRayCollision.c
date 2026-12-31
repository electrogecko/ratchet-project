// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern int vaCollLineFix_Metropolis(float *a, float *b, int mask, void *ignore, int flag);
extern UyaQuadword D_0025BA20;

typedef struct {
    float velocity[3];
    void *ignore;
} ParticleRay;

void func_00491A90(unsigned char *part)
{
    float step[4] __attribute__((aligned(16)));
    float copy[4] __attribute__((aligned(16)));
    float saved[4] __attribute__((aligned(16)));
    float *a = (float *)(part + 16);
    float *b = (float *)(part + 32);
    ParticleRay *ray = (ParticleRay *)((unsigned)part + 48);

    register float x __asm__("$f1");
    register float y __asm__("$f2");
    UyaQuadword position;

    /* The step supplies W for the first endpoint. The second retains its own W. */
    __asm__ ("sw $0,%0" : "=m"(step[3]) : "m"(*ray));
    position = loadParticleVector(a);
    x = *(float *)(part + 48);
    y = ray->velocity[1];
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)saved) : "j"(position), "f"(x), "f"(y) : "memory");
    step[0] = x;
    step[1] = y;
    step[2] = ray->velocity[2];
    {
        UyaQuadword tmp = *(UyaQuadword *)step;
        UyaQuadword offset;

        offset = loadParticleVector(step);
        storeVector(copy, tmp);
        tmp = *(UyaQuadword *)saved;
        __asm__ ("vadd.xyz %0,%1,%0" : "+j"(offset) : "j"(tmp));
        storeParticleVector(a, offset);
    }
    {
        register UyaQuadword point __asm__("vf1") = loadVector(b);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(loadVector(copy)));
        storeParticleVector(b, point);
    }

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    /* A hit moves the first endpoint and defers expiry to the timer. */
    if (vaCollLineFix_Metropolis(b, a, 16, ray->ignore, 0)) {
        *(UyaQuadword *)a = D_0025BA20;
        *(short *)(part + 10) = 0;
    }
}
