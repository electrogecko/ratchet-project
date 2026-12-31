// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_particle.h"
#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecCopy4_Metropolis(float *dst, const float *src);
extern unsigned char *D_293194[];

void func_00498780(unsigned char *part)
{
    float saved[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float prev[4] __attribute__((aligned(16)));
    float *velocity = (float *)(part + 48);
    register float *head __asm__("$17");
    register float *tail __asm__("$16");
    int ticks;
    int fade;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    head = (float *)(part + 16);
    tail = (float *)(part + 32);
    part[2] = D_293194[0][0];
    /* Preserve the previous head before applying the velocity. */
    *(UyaQuadword *)saved = *(UyaQuadword *)head;
    {
        register UyaQuadword original __asm__("vf1") = loadParticleVector(saved);
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)prev) : "j"(original) : "memory");
    }
    advanceParticle(head, head, velocity);
    {
        register UyaQuadword end __asm__("vf1") = loadVector(head);
        UyaQuadword start = *(UyaQuadword *)prev;
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(end) : "j"(start));
        storeVector(delta, end);
    }
    /* The fourth motion component sets the target trail length. */
    vecNormalizeToLength_Metropolis(delta, delta, velocity[3] * 1.35f);
    {
        register UyaQuadword end __asm__("vf1") = loadVector(head);
        register UyaQuadword step __asm__("vf2") = loadVector(delta);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(end) : "j"(step));
        storeVector(tail, end);
    }
    /* Both same-address calls are present in the original update. */
    vecCopy4_Metropolis(head, head);
    vecCopy4_Metropolis(tail, tail);

    ticks = *(short *)(part + 10);
    fade = part[8];
    if (ticks < fade) {
        unsigned int alpha = (unsigned int)(int)(((float)ticks / fade) * 127.0f) << 24;
        *(unsigned int *)(part + 4) = alpha | (*(unsigned int *)(part + 4) & 0xffffff);
        *(unsigned int *)(part + 12) = alpha | (*(unsigned int *)(part + 12) & 0xffffff);
    }
}
