// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_particle.h"

extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern unsigned int colorLerpFuncWrapper_Metropolis(unsigned int start, unsigned int end, float fraction);

typedef struct {
    unsigned int *colors;
    short *sizes;
    short *times;
    short last;
    short reserved;
    short duration;
    float drag;
} Keyframes;

typedef struct {
    float velocity[4];
    Keyframes *keys;
    short index;
    short reserved;
    unsigned char spin;
} AnimatedMotion;

void func_004959A0(unsigned char *part)
{
    AnimatedMotion *state = (AnimatedMotion *)(part + 0x20);
    Keyframes *keys = state->keys;
    short age;
    float fraction;

    vecScale_Metropolis(state->velocity, state->velocity, keys->drag);
    advanceParticle((float *)(part + 0x10), (float *)(part + 0x10), state->velocity);
    part[8] += state->spin;
    age = keys->duration - *(short *)(part + 0xA);
    if (age > keys->times[state->index + 1] && state->index < keys->last)
        ++state->index;

    fraction = (float)(age - keys->times[state->index]) /
               (keys->times[state->index + 1] - keys->times[state->index]);
    *(unsigned int *)(part + 4) = colorLerpFuncWrapper_Metropolis(
        keys->colors[state->index], keys->colors[state->index + 1], fraction);
    *(float *)(part + 0xC) =
        (keys->sizes[state->index] +
         fraction * (keys->sizes[state->index + 1] - keys->sizes[state->index])) * 1000.0f;
    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA)))
        vaDeletePart_Metropolis(part);
}
