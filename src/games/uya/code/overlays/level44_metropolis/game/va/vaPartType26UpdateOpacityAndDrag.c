// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void vecScale_Metropolis(float *out, const float *src, float scale);

typedef struct {
    float velocity[4];
    float growth;
    float opacity;
} FadeMotion;

/* Reuse the scale register for the EE rounded integer result. */
static inline int roundScaledOpacity(float input, float scale)
{
    int result;

    __asm__ ("mul.s %0,%0,%1\n\tcvt.w.s %1,%0" : "+f"(input), "+f"(scale));
    __asm__ ("mfc1 %0,%1" : "=r"(result) : "f"(scale));
    return result;
}

void func_0048FBC0(unsigned char *part)
{
    FadeMotion *state = (FadeMotion *)(part + 0x20);

    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA)))
        goto expire;

    *(float *)(part + 0xC) += state->growth;
    ++part[8];
    state->opacity -= 0.01f;
    state->opacity = state->opacity < 0.0f ? 0.0f : state->opacity;
    *(unsigned int *)(part + 4) &= 0xFFFFFF;
    *(unsigned int *)(part + 4) |= (unsigned int)roundScaledOpacity(state->opacity, 255.0f) << 24;

    if (state->opacity <= 0.0f) {
expire:
        vaDeletePart_Metropolis(part);
        return;
    }
    storeLoadedSumXYZ((float *)(part + 0x10), (float *)(part + 0x10), state->velocity);
    vecScale_Metropolis(state->velocity, state->velocity, 0.98f);
}
