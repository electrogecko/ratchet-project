// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);
extern int vaFastDecTimeInt_Metropolis(int *timer);
extern void vaMobyDeleteFunc_Metropolis(void *moby);

typedef struct {
    unsigned char *parent;
    float distance;
    int lifetime;
    float scale;
} FadeState;

void func_003BE158(unsigned char *moby)
{
    FadeState *state = *(FadeState **)(moby + 0x68);
    const float *anchor;
    float distance;

    state->distance += 0.26666668f;
    if (vaFastDecTimeInt_Metropolis(&state->lifetime) || state->distance >= 8.8f ||
        !state->parent || *(short *)(state->parent + 0xAA) != 0xA5D ||
        state->parent[0x20] == 0xFE || state->parent[0x20] == 0xFD) {
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }

    anchor = *(const float **)(state->parent + 0x68);
    clearQuadword((float *)(moby + 0x10));
    *(float *)(moby + 0x14) = -state->distance;
    vecTransformByMatrix3_Metropolis((float *)(moby + 0x10), (float *)(moby + 0x10),
                                     state->parent + 0xC0);
    addOffset((float *)(moby + 0x10), (float *)(moby + 0x10), anchor);
    *(UyaQuadword *)(moby + 0xF0) = *(UyaQuadword *)(state->parent + 0xF0);

    distance = state->distance;
    if (distance > 8.0f) {
        float alpha;
        int value;
        float fade = (1.0f - (distance - 8.0f) * 10.0f) * 127.0f;
        __asm__ ("cvt.w.s %0,%1" : "=&f"(alpha) : "f"(fade));
        __asm__ ("mfc1 %0,%1" : "=r"(value) : "f"(alpha));
        moby[0x23] = value;
    }
    *(float *)(moby + 0x2C) = state->scale * 0.1f + state->scale * state->distance * 0.125f;
}
