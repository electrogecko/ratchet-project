#ifndef UYA_METROPOLIS_DAMPED_PARTICLE_H
#define UYA_METROPOLIS_DAMPED_PARTICLE_H

#include "metropolis_vector.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void vecCopy4_Metropolis(float *out, const float *src);
extern float vaFastSinf_Metropolis(float angle);
extern float angleAddWrapPi_Metropolis(float angle, float delta);
extern int D_002412AC;
extern float D_00249E80[];

typedef struct {
    float velocity[4];
    unsigned char reserved[4];
    short fade;
    unsigned char spin;
    unsigned char reserved23[5];
    float phase;
} DampedState;

static inline void updateDampedParticle(unsigned char *part, int type79)
{
    DampedState *state = (DampedState *)(part + 32);
    float *pos = (float *)(part + 16);
    float impulse[4] __attribute__((aligned(16)));

    unsigned int color;

    vecCopy4_Metropolis(pos, pos);
    vecScale_Metropolis(state->velocity, state->velocity, 0.9f);
    state->velocity[2] -= state->velocity[3];
    storeSumXYZ(pos, pos, state->velocity);
    if (type79)
        vecCopy4_Metropolis(pos, pos);

    if (D_002412AC % 10 == 0) {
        float magnitude;
        state->phase = angleAddWrapPi_Metropolis(state->phase, 1.0f);
        magnitude = vaFastSinf_Metropolis(state->phase) * 0.0075f;
        vecNormalizeToLength_Metropolis(impulse, D_00249E80, magnitude);
        addOffset(state->velocity, state->velocity, impulse);
    }

    if (type79) {
        int life, fade;
        life = *(short *)(part + 10);
        fade = state->fade;
        if (life < fade)
            color = 0x204040 | ((unsigned int)(int)(((float)life / fade) * 128.0f) << 24);
        else
            color = 0x4f204040;
    } else {
        int life;
        register int fade __asm__("$3");
        fade = state->fade;
        life = *(short *)(part + 10);
        if (fade >= 160) {
            if (life < fade) {
                unsigned int alpha = (unsigned int)(int)(((float)life / fade) * 128.0f) << 24;
                /* Keep the two fade calculations on separate branches. */
                __asm__ ("" : "+r"(alpha));
                color = 0x353535 | alpha;
            } else {
                color = 0x9f353535;
            }
        } else {
            if (life < fade)
                color = 0x909090 | ((unsigned int)(int)(((float)life / fade) * 64.0f) << 24);
            else
                color = 0x40909090;
        }
    }

    *(unsigned int *)(part + 4) = color;
    {
        int spin = state->spin;
        register short *timer __asm__("$4");
        /* Keep the timer setup between the spin and angle loads. */
        __asm__ ("" ::: "memory");
        timer = (short *)(part + 10);
        __asm__ ("" : "+r"(timer) :: "memory");
        part[8] = spin + part[8];
        if (vaFastDecTimeShort_Metropolis(timer))
            vaDeletePart_Metropolis(part);
    }
}

#endif
