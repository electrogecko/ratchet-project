// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_particle.h"
#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern int randomIntMod_Metropolis(int limit);
extern unsigned char *D_00293140[];

void vaPartType5aUpdateRandomTickLifetime_Metropolis(unsigned char *part)
{
    float saved[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    float prev[4] __attribute__((aligned(16)));
    float *velocity = (float *)(part + 48);
    float *head;
    int ticks;
    int fade;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    head = (float *)(part + 16);
    part[2] = D_00293140[0][randomIntMod_Metropolis(2)];
    /* Preserve the previous head before applying the velocity. */
    *(UyaQuadword *)saved = *(UyaQuadword *)head;
    {
        register UyaQuadword original __asm__("vf1") = loadParticleVector(saved);
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)prev) : "j"(original) : "memory");
    }
    {
        register UyaQuadword step __asm__("vf1") = loadParticleVector(velocity);
        register UyaQuadword pos __asm__("vf2") = loadParticleVector(head);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(pos) : "j"(step));
        storeParticleVector(head, pos);
    }
    {
        register UyaQuadword start __asm__("vf2") = loadParticleVector(prev);
        register UyaQuadword end __asm__("vf1") = loadParticleVector(head);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(end) : "j"(start));
        storeVector(delta, end);
    }
    vecNormalizeToLength_Metropolis(delta, delta, 0.9f);
    {
        register UyaQuadword end __asm__("vf1") = *(UyaQuadword *)head;
        register UyaQuadword step __asm__("vf2") = loadParticleVector(delta);
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(end) : "j"(step));
        storeVector((float *)(part + 32), end);
    }
    *(float *)(part + 44) = 2.0f;
    velocity[2] -= velocity[3];
    ticks = *(short *)(part + 10);
    fade = part[8];
    if (ticks < fade) {
        unsigned int alpha = (unsigned int)(int)(((float)ticks / fade) * 127.0f) << 24;
        *(unsigned int *)(part + 4) = alpha | (*(unsigned int *)(part + 4) & 0xffffff);
        *(unsigned int *)(part + 12) = alpha | (*(unsigned int *)(part + 12) & 0xffffff);
    }
}
