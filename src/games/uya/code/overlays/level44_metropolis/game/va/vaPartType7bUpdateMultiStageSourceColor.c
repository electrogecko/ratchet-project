// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D7E50 D_001D7E54 D_001D7E58 D_001D7E5C D_001D7E60 D_001D7E64

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern int lerpIntRound_Metropolis(int a, int b, float t);
extern float lerpFloat_Metropolis(float a, float b, float t);
extern unsigned vaColorLerpFunc_Metropolis(unsigned a, unsigned b, float t);
extern unsigned D_001D7E50, D_001D7E54, D_001D7E58;
extern float D_001D7E5C;
extern int D_001D7E60, D_001D7E64;

void vaPartType7bUpdateMultiStageSourceColor_Metropolis(unsigned char *part)
{
    unsigned char *state = part + 32;
    float step[4] __attribute__((aligned(16)));
    /* Preserve the spin operands and the fraction carried across helper calls. */
    register int speed __asm__("$2");
    register float life __asm__("$f20");
    register int spin __asm__("$3");
    int next;
    unsigned from, to;
    float size, blend;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 48))) {
        /* The byte wraps before retail adds one again for duration selection. */
        int stage = ++state[20] + 1;
        int ticks;

        if (stage == 0)
            ticks = state[21];
        else if (stage == 1)
            ticks = state[22];
        else
            ticks = state[23];
        *(short *)(state + 16) = ticks;
        *(short *)(state + 18) = ticks;
    }

    if (state[20] == 0) {
        storeLoadedSumXYZ((float *)(part + 16), (float *)(part + 16), (float *)state);
        spin = part[8];
        if (!(((int)part >> 8) & 1))
            speed = spin - D_001D7E60;
        else
            speed = spin + D_001D7E60;
        part[8] = speed;
    } else if (state[20] == 1) {
        life = *(short *)(state + 16);
        life /= *(short *)(state + 18);
        vecScale_Metropolis(step, (float *)state, life);
        speed = lerpIntRound_Metropolis(D_001D7E64, D_001D7E60, life);
        {
            UyaQuadword delta, point;
            __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvadd.xyz %1,%1,%0"
                     : "=&j"(delta), "=j"(point)
                     : "m"(*(UyaQuadword *)step), "m"(*(UyaQuadword *)(part + 16)) : "memory");
            storeParticleVector((float *)(part + 16), point);
        }
        spin = part[8];
        next = !(((int)part >> 8) & 1) ? spin - speed : spin + speed;
        part[8] = next;
        size = lerpFloat_Metropolis(*(float *)(state + 24), D_001D7E5C, life);
        from = D_001D7E54;
        /* Keep the first color load ahead of the blend argument setup. */
        __asm__ ("" : : "r"(from) : "memory");
        blend = life;
        to = D_001D7E50;
        goto apply;
    } else if (state[20] == 2) {
        life = *(short *)(state + 16);
        life /= *(short *)(state + 18);
        speed = lerpIntRound_Metropolis(0, D_001D7E64, life);
        spin = part[8];
        next = !(((int)part >> 8) & 1) ? spin - speed : spin + speed;
        part[8] = next;
        size = lerpFloat_Metropolis(*(float *)(state + 24) * 0.5f, *(float *)(state + 24), life);
        blend = life;
        from = D_001D7E58;
        to = D_001D7E54;
apply:
        *(float *)(part + 12) = size;
        *(unsigned *)(part + 4) = vaColorLerpFunc_Metropolis(from, to, blend);
    } else {
        vaDeletePart_Metropolis(part);
    }
}
