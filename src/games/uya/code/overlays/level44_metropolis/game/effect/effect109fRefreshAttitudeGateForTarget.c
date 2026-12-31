#include "metropolis_quadword.h"

extern float vecDistance3_Metropolis(const float *, const float *);
extern int D_002412AC;
extern unsigned char *mobyAttitudeGetController_Metropolis(void *moby);
extern void mobyAttitudeCheckAnchorObstruction_Metropolis(void *, void *);
extern void mobyAttitudeRefreshGroundContact_Metropolis(void *, void *, float);
extern void effect109fUpdateControllerYawAndDelta_Metropolis(void *, void *, float *, float, float *, float *);
extern void effect109fResolveAttitudeControllerOffset_Metropolis(
    unsigned char *, unsigned char *, const float *, float *);
extern void mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(void *, void *, float *);
extern void mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(void *, void *, float);
extern void mobyAttitudeAccumulateFrameStats_Metropolis(void);

int effect109fRefreshAttitudeGateForTarget_Metropolis(unsigned char *moby, float *target, int mode, float angle)
{
    float scratch[3][4] __attribute__((aligned(16)));
    unsigned char *state = mobyAttitudeGetController_Metropolis(moby);
    int flags;

    /* Retail reads the threshold at +0x34 before testing the controller pointer. */
    if (vecDistance3_Metropolis((float *)(moby + 16), target) < *(float *)(state + 52))
        return 0;
    if (!state)
        return 8;
    if (D_002412AC == *(int *)(state + 188))
        return *(int *)(state + 148);

    flags = *(int *)(state + 56);
    *(int *)(state + 56) = flags | 4;
    *(float *)(state + 168) = 0.0f;
    *(int *)(state + 152) = *(int *)(state + 148);
    *(int *)(state + 148) = 0;
    if (!(*(int *)(state + 56) & 0x100))
        mobyAttitudeCheckAnchorObstruction_Metropolis(moby, state);

    *(UyaQuadword *)scratch[0] = *(UyaQuadword *)(moby + 16);
    if (D_002412AC - *(int *)(state + 188) > 1 || !*(int *)(state + 188)) {
        mobyAttitudeRefreshGroundContact_Metropolis(moby, state, 0.0f);
        *(float *)(state + 180) = 0.0f;
        state[234] = 255;
        *(int *)(state + 156) &= ~2;
        *(int *)(state + 128) = 0;
    }

    *(int *)(state + 188) = D_002412AC;
    if (mode == 1)
        effect109fUpdateControllerYawAndDelta_Metropolis(moby, state, target, angle, scratch[1], scratch[2]);
    effect109fResolveAttitudeControllerOffset_Metropolis(moby, state, scratch[0], scratch[2]);
    mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(moby, state, target);
    mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(moby, state, angle);
    mobyAttitudeAccumulateFrameStats_Metropolis();
    *(int *)(state + 56) = flags;
    return *(int *)(state + 148);
}
