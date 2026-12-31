// shelf-compile-profile: g8_opt_stack_vu0_nogcse_ps2eeas

#include "metropolis_joint_offset.h"

extern void vaDeletePart_Metropolis(void *part);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern int mobyDecrementPackedTimerByte_Metropolis(void *color, int amount);
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint, float *out);

typedef struct {
    unsigned char *moby;
    short reserved;
    short joint;
    unsigned char pad[3];
    signed char maxAlpha;
} JointFade;

void func_00495B20(unsigned char *part)
{
    JointFade *state;
    unsigned char *moby;
    int color, alpha, limit;
    float joint[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));

    if (!part)
        return;
    ++part[8];
    state = (JointFade *)(part + 0x20);
    moby = state->moby;
    if (!moby || moby[0x20] == 0xFE || moby[0x20] == 0xFD) {
        if (mobyDecrementPackedTimerByte_Metropolis(part + 4, 4))
            vaDeletePart_Metropolis(part);
        return;
    }
    alpha = *(int *)(part + 4) >> 24;
    limit = state->maxAlpha;
    color = *(int *)(part + 4);
    if (moby[0x31] && !(*(unsigned short *)(moby + 0x34) & 2)) {
        if (alpha < limit) {
            alpha += 4;
            if (alpha > limit)
                alpha = limit;
        }
    } else {
        alpha -= 4;
        if (alpha < 0)
            alpha = 0;
    }
    *(unsigned int *)(part + 4) = (color & 0xFFFFFF) | ((unsigned int)alpha << 24);
    if (state->joint == -1) {
        *(UyaQuadword *)(part + 0x10) = *(UyaQuadword *)(state->moby + 0x10);
        return;
    }
    mobyGetJointWorldPosition_Metropolis(state->moby, state->joint, joint);
    jointReferenceDelta(delta, joint);
    vecNormalizeToLength_Metropolis(delta, delta, 0.4f);
    addOffset((float *)(part + 0x10), joint, delta);
}
