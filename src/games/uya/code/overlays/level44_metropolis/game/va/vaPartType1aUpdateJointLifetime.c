// shelf-compile-profile: g8_opt_stack_vu0_noczd_ps2eeas

#include "metropolis_joint_offset.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);
extern int randomIntRangeInclusive_Metropolis(int low, int high);
extern void mobyGetJointWorldPosition_Metropolis(void *moby, int joint, float *out);

typedef struct {
    signed char *moby;
    short lifetime;
    short joint;
    int duration;
    int alpha;
} AnchorState;

void func_0048E360(unsigned char *part)
{
    AnchorState *state;
    float joint[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));

    if (!part)
        return;
    state = (AnchorState *)(part + 0x20);
    if (vaFastDecTimeShort_Metropolis(&state->lifetime) || !state->moby || state->moby[0x20] < 0) {
        vaDeletePart_Metropolis(part);
        return;
    }
    if (state->lifetime < state->duration / 5) {
        int fade = state->alpha * state->lifetime / (state->duration / 3);
        *(unsigned int *)(part + 4) = (*(unsigned int *)(part + 4) & 0xFFFFFF) + ((unsigned int)fade << 24);
    }
    part[8] = randomIntRangeInclusive_Metropolis(0, 255);
    if (state->joint == -1) {
        *(UyaQuadword *)(part + 0x10) = *(UyaQuadword *)(state->moby + 0x10);
        return;
    }
    mobyGetJointWorldPosition_Metropolis(state->moby, state->joint, joint);
    jointReferenceDelta(delta, joint);
    vecNormalizeToLength_Metropolis(delta, delta, 0.4f);
    addOffset((float *)(part + 0x10), joint, delta);
}
