// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

extern float vecLength_Metropolis(const float *vector);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern float angleAddWrapPi_Metropolis(float angle, float delta);
extern float vaFastSinf_Metropolis(float angle);
extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern unsigned colorLerpFuncWrapper_Metropolis(unsigned from, unsigned to, float t);
extern float D_00249FC0[4];

typedef struct {
    int *active;
    float angle;
    float threshold;
    unsigned color;
    float origin[4];
} PulseState;

void vaPartType24UpdateDistanceToGlobalPoint_Metropolis(unsigned char *part)
{
    PulseState *state = (PulseState *)((unsigned)part + 32);
    float delta[4] __attribute__((aligned(16)));
    float pulse;
    UyaQuadword source;

    /* The low relocation addresses the first lane of an aligned vector load. */
    __asm__ ("lqc2 %0,%1" : "=j"(source) : "m"(D_00249FC0[0]));
    __asm__ ("vsub.xyz %0,%0,%1" : "+j"(source) : "j"(loadVector(state->origin)));
    storeVector(delta, source);
    if (vecLength_Metropolis(delta) > 1.0f)
        vecNormalizeToLength_Metropolis(delta, delta, 0.25f);
    else
        vecScale_Metropolis(delta, delta, 0.25f);
    storeLoadedSumXYZ((float *)(part + 16), state->origin, delta);

    state->angle = angleAddWrapPi_Metropolis(state->angle, state->origin[3]);
    pulse = vaFastSinf_Metropolis(state->angle);
    if ((vaFastDecTimeShort_Metropolis((short *)(part + 10)) &&
         (pulse < state->threshold || pulse < -0.9f)) || !*state->active) {
        *state->active = 0;
        vaDeletePart_Metropolis(part);
        return;
    }

    if (pulse > state->threshold)
        *(unsigned *)(part + 4) = colorLerpFuncWrapper_Metropolis(
            0, state->color, (pulse - state->threshold) / (1.0f - state->threshold));
    else
        *(unsigned *)(part + 4) = 0;
}
