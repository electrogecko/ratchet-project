// shelf-compile-profile: g8_opt_stack_vu0_fpu2_eeas_loop6_g0

#include "metropolis_particle.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern float vecLength3_Metropolis(const float *v);
extern int mobyDecrementPackedTimerByte_Metropolis(void *color, int rate);

typedef struct {
    float velocity[4];
    unsigned char reserved[2];
    unsigned char spin;
    float growth;
    int unknown;
    int fadeRate;
} DampedMotion;

void func_00494360(unsigned char *part)
{
    DampedMotion *state = (DampedMotion *)(part + 0x20);
    float *position = (float *)(part + 0x10);
    float speed, damping;

    part[8] += state->spin;
    advanceLoadedParticle(position, position, state->velocity);
    state->velocity[2] -= 0.003f;
    speed = vecLength3_Metropolis(state->velocity);
    damping = (speed * 0.97f) / speed;
    state->velocity[0] *= damping;
    state->velocity[1] *= damping;

    if (!vaFastDecTimeShort_Metropolis((short *)(part + 0xA))) {
        *(float *)(part + 0xC) += state->growth * 2.0f;
        if (*(float *)(part + 0xC) < 15000.0f)
            *(float *)(part + 0xC) = 15000.0f;
    } else if (mobyDecrementPackedTimerByte_Metropolis(part + 4, state->fadeRate)) {
        *(float *)(part + 0xC) = 0.0f;
        vaDeletePart_Metropolis(part);
    }
}
