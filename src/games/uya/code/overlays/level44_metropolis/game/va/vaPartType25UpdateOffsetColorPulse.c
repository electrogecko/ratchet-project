// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern void vecScale_Metropolis(float *out, const float *src, float scale);
extern float vecLength_Metropolis(const float *v);
extern unsigned int colorLerpFuncWrapper_Metropolis(unsigned int from, unsigned int to, float t);

extern float D_00249FC0[4];

typedef struct {
    float origin[4];
    unsigned int color;
    int midpoint;
} OffsetState;

void func_0048FAB0(unsigned char *part)
{
    OffsetState *state = (OffsetState *)((unsigned)part + 32);
    float delta[4] __attribute__((aligned(16)));
    int half, distance;
    float fraction;

    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA))) {
        vaDeletePart_Metropolis(part);
        return;
    }

    {
        UyaQuadword source;
        UyaQuadword pos = loadVector(state->origin);

        /* The low relocation addresses the first lane of an aligned vector load. */
        __asm__ ("lqc2 %0,%1" : "=j"(source) : "m"(D_00249FC0[0]));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(source) : "j"(pos));
        storeVector(delta, source);
    }

    if (vecLength_Metropolis(delta) > 5.0f)
        vecNormalizeToLength_Metropolis(delta, delta, 1.25f);
    else
        vecScale_Metropolis(delta, delta, 0.25f);

    {
        UyaQuadword point = loadVector(state->origin);
        __asm__ ("vadd.xyz %0,%0,%1" : "+j"(point) : "j"(loadVector(delta)));
        __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)(part + 16)) : "j"(point) : "memory");
    }

    /* Retail assumes a nonzero midpoint and peaks there. */
    half = state->midpoint;
    distance = *(short *)(part + 0xA) - half;
    distance = __builtin_abs(distance);
    fraction = (float)(half - distance) / half;
    *(unsigned int *)(part + 4) = colorLerpFuncWrapper_Metropolis(0, state->color, fraction);
}
