// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
extern u8 D_24A040[][1120];
extern int cameraResolveAdjustedAnchor_Metropolis(u8 *, float *, int);
extern float vecDot3_Metropolis(float *, float *);
extern void vecScale_Metropolis(float *, float *, float);

/* Track both input ranges when reloading the projected position.
 * The store barrier keeps the following VU reads distinct. */
static inline void sumTracking(float *out, float *a, float *b)
{
    UyaQuadword x, y;
    __asm__ ("lqc2 %0,%1" : "=j"(y) : "m"(*(UyaQuadword *)b));
    __asm__ ("lqc2 %0,%1" : "=j"(x) : "m"(*(UyaQuadword *)a), "m"(*(UyaQuadword *)b));
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(y));
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(x) : "memory");
}

/* Each offset sum reads both vectors again and keeps the offset w. */
static inline void sumOffset(float *out, float *a, float *b)
{
    UyaQuadword x, y;
    __asm__ ("lqc2 %0,%1" : "=j"(x) : "m"(*(UyaQuadword *)a), "m"(*(UyaQuadword *)b));
    __asm__ ("lqc2 %0,%1" : "=j"(y) : "m"(*(UyaQuadword *)b), "m"(*(UyaQuadword *)a));
    __asm__ ("vadd.xyz %0,%0,%1" : "+j"(x) : "j"(y));
    __asm__ ("sqc2 %1,%0" : "=m"(*(UyaQuadword *)out) : "j"(x) : "memory");
}

void cameraInitializeTrackingState_Metropolis(u8 *ctx)
{
    float anchor[4] __attribute__((aligned(16)));
    float projection[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    u8 *camera = D_24A040[*(int *)(ctx + 148)];
    u8 *data = *(u8 **)(ctx + 112);
    float *axis = (float *)(camera + 144);
    u8 *state = data + 96;
    u8 *other = data + 384;
    float *forward;
    float dot;

    cameraResolveAdjustedAnchor_Metropolis(camera, anchor, 0);
    forward = (float *)(camera + 128);
    dot = vecDot3_Metropolis(anchor, axis);
    vecScale_Metropolis(projection, axis, dot);
    storeLoadedDifferenceXYZ((float *)state, anchor, projection);
    *(UyaQuadword *)(data + 112) = *(UyaQuadword *)projection;
    sumTracking((float *)state, (float *)state, (float *)(state + 16));

    vecScale_Metropolis(offset, forward, *(float *)(state + 208));
    sumOffset((float *)(state + 64), offset, (float *)state);
    sumOffset((float *)(state + 176), offset, (float *)state);

    clearQuadword(state + 192);
    *(float *)(state + 232) = 1.0f;
    state[229] = 0;
    *(short *)(state + 230) = 0;
    state[228] = 0;
    clearQuadword(state + 144);
    clearQuadword(state + 160);
    *(UyaQuadword *)(data + 192) = *(UyaQuadword *)state;

    vecScale_Metropolis(offset, forward, *(float *)(other + 48));
    sumTracking((float *)(state + 80), offset, (float *)state);
}
