// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);

/* Runtime position vector D_00249FC0. The VU0 load takes a signed low half. */
#define REFERENCE_POSITION 0x00249FC0u

typedef struct {
    unsigned char spin;
    int fading;
    unsigned char *parent;
} FollowState;

static inline int roundScaledAlpha(float input, float scale)
{
    int result;

    __asm__ ("mul.s %0,%0,%1\n\tcvt.w.s %1,%0" : "+f"(input), "+f"(scale));
    __asm__ ("mfc1 %0,%1" : "=r"(result) : "f"(scale));
    return result;
}

static inline UyaQuadword loadReferencePosition(void)
{
    unsigned int high;
    UyaQuadword vector;

    high = (REFERENCE_POSITION + 0x8000u) & 0xFFFF0000u;
    __asm__ ("lqc2 %0,%1(%2)" : "=j"(vector)
             : "i"((short)REFERENCE_POSITION), "r"(high) : "memory");
    return vector;
}

void func_0048C560(unsigned char *part)
{
    FollowState *state = (FollowState *)(part + 0x20);
    float delta[4] __attribute__((aligned(16)));
    float *position;
    unsigned int alpha;

    part[8] += state->spin;
    if (!state->fading) {
        position = (float *)(part + 0x10);
        *(UyaQuadword *)position = *(UyaQuadword *)(state->parent + 0x10);
        {
            UyaQuadword pos = loadVector(position);
            UyaQuadword source = loadReferencePosition();
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(source) : "j"(pos));
            storeVector(delta, source);
        }
        vecNormalizeToLength_Metropolis(delta, delta, 0.01f);
        storeSumXYZ(position, position, delta);
        return;
    }
    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA))) {
        vaDeletePart_Metropolis(part);
        return;
    }
    alpha = roundScaledAlpha(*(short *)(part + 0xA), 127.0f / 6.0f);
    *(unsigned int *)(part + 4) = (alpha << 24) | 0xFFFFFF;
}
