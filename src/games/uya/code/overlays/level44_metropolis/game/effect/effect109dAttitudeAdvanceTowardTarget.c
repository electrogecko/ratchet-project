#include "metropolis_quadword.h"

extern float vecDistance3_Metropolis(const float *, const float *);
extern int D_002412AC;
extern unsigned char *mobyAttitudeGetController_Metropolis(void *moby);
extern void mobyAttitudeRefreshGroundContact_Metropolis(void *, void *, float);
extern void effect109dApplyAttitudeControllerOffset_Metropolis(
    unsigned char *, unsigned char *, const float *, float *);
extern void mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(void *, void *, float *);
extern void mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(void *, void *, float);
extern void mobyAttitudeAccumulateFrameStats_Metropolis(void);

int effect109dAttitudeAdvanceTowardTarget_Metropolis(unsigned char *moby, float *target, float angle)
{
    float scratch[2][4] __attribute__((aligned(16)));
    unsigned char *state = mobyAttitudeGetController_Metropolis(moby);
    int frame;
    int flags;

    /* Retail reads the threshold at +0x34 before testing the controller pointer. */
    if (vecDistance3_Metropolis((float *)(moby + 16), target) < *(float *)(state + 52))
        return 0;
    if (!state)
        return 8;
    frame = D_002412AC;
    if (frame == *(int *)(state + 188))
        return *(int *)(state + 148);

    flags = *(int *)(state + 56);
    *(int *)(state + 56) = flags | 4;
    *(float *)(state + 168) = 0.0f;
    *(int *)(state + 152) = *(int *)(state + 148);
    *(int *)(state + 148) = 0;

    *(UyaQuadword *)scratch[0] = *(UyaQuadword *)(moby + 16);
    if (frame - *(int *)(state + 188) > 1 || !*(int *)(state + 188)) {
        mobyAttitudeRefreshGroundContact_Metropolis(moby, state, 0.0f);
        *(float *)(state + 180) = 0.0f;
        state[234] = 255;
        *(int *)(state + 156) &= ~2;
        *(int *)(state + 128) = 0;
    }

    *(int *)(state + 188) = D_002412AC;
    effect109dApplyAttitudeControllerOffset_Metropolis(moby, state, scratch[0], scratch[1]);
    mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(moby, state, target);
    mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(moby, state, angle);
    mobyAttitudeAccumulateFrameStats_Metropolis();
    *(int *)(state + 56) = flags;
    return *(int *)(state + 148);
}
