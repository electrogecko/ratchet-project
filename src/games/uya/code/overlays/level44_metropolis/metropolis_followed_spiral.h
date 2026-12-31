#ifndef UYA_METROPOLIS_FOLLOWED_SPIRAL_H
#define UYA_METROPOLIS_FOLLOWED_SPIRAL_H

#include "metropolis_joint_offset.h"

extern unsigned char *D_0029304C[];
extern unsigned char *D_002930CC[];

typedef struct {
    signed char *moby;
    float alpha;
    float phase;
    short frame;
    short joint;
    float step;
    float distance;
} FollowedSpiral;

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);
extern void mobyGetJointWorldPosition_Metropolis(const void *moby, int joint, float *out);
extern void vecNormalizeToLength_Metropolis(float *out, const float *src, float length);

static inline void updateFollowedSpiral(unsigned char *part, int optionalJoint)
{
    float joint[4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    FollowedSpiral *state;
    float limit, alpha;

    if (!part)
        return;

    state = (FollowedSpiral *)(part + 32);
    if (!vaFastDecTimeShort_Metropolis((short *)(part + 10)) && state->moby && state->moby[32] >= 0) {
        state->frame = (state->frame + 1) & 15;
        if (*(float *)(part + 12) < 159600.0f) {
            *(float *)(part + 12) += 3989.99976f;
            if (*(float *)(part + 12) > 159600.0f)
                *(float *)(part + 12) = 159600.0f;
        } else if (*(float *)(part + 12) > 159600.0f) {
            *(float *)(part + 12) -= 15959.999f;
            if (*(float *)(part + 12) < 159600.0f)
                *(float *)(part + 12) = 159600.0f;
        }

        state->phase += 0.001f;
        part[8] = (int)(state->phase * 255.0f);
        part[2] = (optionalJoint ? D_0029304C : D_002930CC)[0][state->frame];
        if (*(float *)(part + 12) <= 159600.0f || state->step > 0.0f)
            state->alpha += state->step;

        /* Loading alpha in each branch preserves the EE delay slot. */
        if (*(float *)(part + 12) <= 159600.0f) {
            alpha = state->alpha;
            limit = 0.3f;
        } else {
            alpha = state->alpha;
            limit = 0.15f;
        }
        if (alpha > limit)
            goto reverse;
        if (!(alpha < 0.0f))
            goto update;
    }
    vaDeletePart_Metropolis(part);
    return;

reverse:
    state->step = -state->step;
    state->alpha = alpha + state->step;

update:
    *(unsigned int *)(part + 4) = (*(unsigned int *)(part + 4) & 0xffffff) +
                                  ((unsigned int)(int)(state->alpha * 256.0f) << 24);
    state->distance += (1.0f - state->distance) * 0.175f;
    /* Only slot 29 accepts -1 as a request to skip the joint lookup. */
    if (!optionalJoint || state->joint != -1) {
        mobyGetJointWorldPosition_Metropolis(state->moby, state->joint, joint);
        jointReferenceDelta(offset, joint);
        vecNormalizeToLength_Metropolis(offset, offset, state->distance);
        addOffset((float *)(part + 16), joint, offset);
    }
}

#endif
