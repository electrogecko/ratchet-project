#include "metropolis_quadword.h"

extern int D_002412AC;
extern unsigned char *mobyAttitudeGetController_Metropolis(void *moby);
extern void mobyAttitudeCheckAnchorObstruction_Metropolis(void *, void *);
extern void mobyAttitudeRefreshGroundContact_Metropolis(void *, void *, float);
extern void effect109fUpdateControllerYawAndDelta_Metropolis(void *, void *, float *, float, float *, float *);
extern void mobyAttitudeApplyDirectionOffset_Metropolis(void *, void *);
extern void mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(void *, void *, float *);
extern void mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(void *, void *, float);
extern void mobyAttitudeAccumulateFrameStats_Metropolis(void);

int effect109fRefreshAttitudeControllerState_Metropolis(unsigned char *moby, float *target, float angle)
{
    float scratch[3][4] __attribute__((aligned(16)));
    unsigned char *state = mobyAttitudeGetController_Metropolis(moby);

    if (!state)
        return 8;
    if (D_002412AC == *(int *)(state + 188))
        return *(int *)(state + 148);

    *(int *)(state + 152) = *(int *)(state + 148);
    *(int *)(state + 148) = 0;
    if (!(*(int *)(state + 56) & 0x100))
        mobyAttitudeCheckAnchorObstruction_Metropolis(moby, state);
    *(UyaQuadword *)scratch[0] = *(UyaQuadword *)(moby + 16);

    /* Reset stale contact data on first update or after a missed frame. */
    if (D_002412AC - *(int *)(state + 188) > 1 || !*(int *)(state + 188)) {
        mobyAttitudeRefreshGroundContact_Metropolis(moby, state, 0.0f);
        *(float *)(state + 180) = 0.0f;
        state[234] = 255;
        *(int *)(state + 156) &= ~2;
        clearQuadword(state + 160);
        *(int *)(state + 128) = 0;
    }

    *(int *)(state + 188) = D_002412AC;
    effect109fUpdateControllerYawAndDelta_Metropolis(moby, state, target, angle, scratch[1], scratch[2]);
    mobyAttitudeApplyDirectionOffset_Metropolis(moby, state);
    mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(moby, state, target);
    mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(moby, state, angle);
    mobyAttitudeAccumulateFrameStats_Metropolis();
    return *(int *)(state + 148);
}
