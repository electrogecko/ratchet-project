// shelf-compile-profile: g8_opt_stack_vu0_fpu2_divconst_ps2eeas
// shelf-hoist-only: D_001D7DB8 D_001D7DBC D_001D7DA8 D_001D7DAC D_001D7D88 D_001D7D8C

#include "metropolis_vector.h"
#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern float vecLength_Metropolis(const float *vector);
extern float D_001D7DB8;
extern float D_001D7DBC;
extern float D_001D7DA8;
extern float D_001D7DAC;
extern float D_001D7D88;
extern float D_001D7D8C;
extern unsigned vaColorLerpFunc_Metropolis(unsigned a, unsigned b, float t);
extern float springFloatToTarget_Metropolis(float *value, float *speed, float target, float low, float step, float high);

void func_0048C070(unsigned char *part)
{
    unsigned char *state = part + 32;
    float speed;
    register float life __asm__("$f12");
    register float from __asm__("$f1");
    register float to __asm__("$f0");

    part[8] += state[30];
    {
        UyaQuadword velocity, current;

        __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvadd.xyz %1,%1,%0"
                 : "=j"(velocity), "=j"(current)
                 : "m"(*(UyaQuadword *)(part + 32)), "m"(*(UyaQuadword *)(part + 16)) : "memory");
        storeParticleVector((float *)(part + 16), current);
    }

    speed = -vecLength_Metropolis((float *)state);
    springFloatToTarget_Metropolis((float *)(part + 48), &speed, 0.0f, 0.0f,
                                   D_001D7DB8 * 0.00027777778f, speed);
    vecNormalizeToLength_Metropolis((float *)state, (float *)state, -speed);
    *(float *)(part + 24) += D_001D7DBC * 0.016666668f;
    {
        register float ticks __asm__("$f2") = *(short *)(part + 10);
        register float duration __asm__("$f0") = state[29];

        life = ticks / duration;
    }
    if (state[31] & 1) {
        to = D_001D7DAC;
        from = D_001D7DA8;
    } else {
        to = D_001D7D8C;
        from = D_001D7D88;
    }
    /* Keep the selected endpoints in their branch result registers. */
    __asm__ ("" : "+f"(from), "+f"(to));
    *(float *)(part + 12) = ((from - to) * life + to) * 210000.0f;
    *(unsigned *)(part + 4) = vaColorLerpFunc_Metropolis(
        *(unsigned *)(state + 24), *(unsigned *)(state + 20), life);

    /* Retail allows factors above one for ticks 11 through 14. */
    if (*(short *)(part + 10) < 15) {
        unsigned color = *(unsigned *)(part + 4);

        *(unsigned *)(part + 4) = vaColorLerpFunc_Metropolis(
            color & 0xffffff, color, (float)*(short *)(part + 10) / 10.0f);
    }

    if (*(float *)(part + 16) < 2.0f || *(float *)(part + 16) > 1021.0f ||
        *(float *)(part + 20) < 2.0f || *(float *)(part + 20) > 1021.0f ||
        *(float *)(part + 24) < 2.0f || *(float *)(part + 24) > 1021.0f ||
        vaFastDecTimeShort_Metropolis((short *)(part + 10))) {
        vaDeletePart_Metropolis(part);
        return;
    }
    if (*(float *)(state + 16) < 0.01f)
        --*(short *)(part + 10);
}
