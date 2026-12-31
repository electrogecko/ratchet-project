// shelf-compile-profile: g8_opt_stack_ps2eeas

#include "metropolis_quadword.h"

extern void vaDeletePart_Metropolis(void *part);

typedef struct {
    unsigned char *parent;
    float scale;
    float bias;
    float fade;
    float alphaScale;
    float fadeStep;
} FollowState;

static inline int roundParticleValue(float input)
{
    float rounded;
    int result;

    __asm__ ("cvt.w.s %0,%1" : "=&f"(rounded) : "f"(input));
    __asm__ ("mfc1 %0,%1" : "=r"(result) : "f"(rounded));
    return result;
}

void func_0048DCE0(unsigned char *part)
{
    FollowState *state;
    unsigned char *parent;
    unsigned int alpha;

    if (!part)
        return;
    state = (FollowState *)(part + 0x20);
    parent = state->parent;
    if (!parent || (parent[1] & 0x80)) {
        vaDeletePart_Metropolis(part);
        return;
    }
    *(UyaQuadword *)(part + 0x10) = *(UyaQuadword *)(parent + 0x10);
    part[8] = parent[8];
    *(float *)(part + 0xC) = *(float *)(parent + 0xC) * state->scale + state->bias;

    state->fade += state->fadeStep;
    if (state->fade < 0.0f) {
        state->fade = 0.0f;
        return;
    }
    if (state->fade > 1.0f)
        state->fade = 1.0f;
    alpha = roundParticleValue((state->parent[7] * (state->alphaScale / 256.0f) + state->fade) * 256.0f);
    *(unsigned int *)(part + 4) = (*(unsigned int *)(part + 4) & 0xFFFFFF) | (alpha << 24);
}
