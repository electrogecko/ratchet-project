// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001D7E44

#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern float D_001D7E44;
extern int vaFastDecTimeShort_Metropolis(short *);
extern void vaDeletePart_Metropolis(void *);

void vaPartType60DampVelocity_Metropolis(unsigned char *part)
{
    unsigned char *state = part + 32;
    float *velocity = (float *)state;
    int life;
    int fade;
    unsigned color;
    register short *timer __asm__("$4");

    vecScale_Metropolis(velocity, velocity, D_001D7E44);
    velocity[2] -= *(float *)(state + 28);
    storeLoadedSumXYZ((float *)(part + 16), (float *)(part + 16), (float *)(part + 32));

    /* Finish the position store before sampling the fade counters. */
    __asm__ ("" : : : "memory");
    life = *(short *)(part + 10);
    fade = *(int *)(state + 16);
    if (life < fade)
        color = ((unsigned)(int)((float)life / fade * 64.0f) << 24) | 0x808080;
    else
        color = 0x40808080;
    *(unsigned *)(part + 4) = color;

    /* Retail forms the timer address between the two spin byte loads. */
    {
        unsigned spin = state[20];
        __asm__ ("" : "+r"(spin), "+r"(part));
        timer = (short *)(part + 10);
        __asm__ ("" : "+r"(timer) : : "memory");
        part[8] += spin;
    }
    if (vaFastDecTimeShort_Metropolis(timer))
        vaDeletePart_Metropolis(part);
}
