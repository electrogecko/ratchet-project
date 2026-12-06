/* Moby attitude update orchestration (Task 13, semantic reconstruction -- not
 * linked). */
#include "uya_overlay_types.h"

extern void *mobyAttitudeGetController_Metropolis(Moby *m);
extern void mobyAttitudeCheckAnchorObstruction_Metropolis(Moby *m, void *ctl);
extern void mobyAttitudeRefreshGroundContact_Metropolis(Moby *m, void *ctl, float t);
extern void mobyAttitudeCacheMobyPosition_Metropolis(Moby *m, void *unused);
extern void mobyAttitudeUpdateDirectionAndPitch_Metropolis(Moby *m, void *ctl,
                                                           void *arg, void *outA,
                                                           void *outB, float t);
extern void mobyAttitudeApplyDirectionOffset_Metropolis(Moby *m, void *ctl);
extern void mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(Moby *m, void *ctl,
                                                              void *arg);
extern void mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(Moby *m, void *ctl,
                                                                float t);
extern void mobyAttitudeAccumulateFrameStats_Metropolis(void);

extern int g_attitudeFrameStamp;   /* %gp_rel 0x1d5a1c */
extern int g_attitudeTickCounter;  /* 0x2412ac */

/* mobyAttitudeUpdateController  86 instructions
 * contract : (Moby *m, void *arg, float t) -> int, the controller's +0x94 result,
 *            or 8 when the moby has no controller
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The attitude pipeline's entry point. Four of the six stages it calls are declined
 * (VU/COP2), so this function is where the sequence and the guards live even though
 * most of the work is not reconstructable.
 *
 * ## Two different staleness tests against the same field
 *
 * `+0xbc` is compared twice, against two different clocks:
 *
 *   - against `%gp_rel 0x1d5a1c` -- equal means "already run this frame", and the
 *     function returns the **cached** +0x94 without doing anything
 *   - against `0x2412ac` -- a difference of 2 or more means the controller has gone
 *     stale and its contact state is rebuilt from scratch
 *
 * So one field serves as both a same-frame guard and a staleness timestamp, read
 * against two unrelated counters. A reconstruction that unified them would either
 * re-run every frame or never refresh.
 *
 * The stale path has a second condition that is easy to miss: a controller whose
 * +0xbc is **zero** skips the refresh entirely even when the difference is large,
 * because zero means "never run" and there is nothing to rebuild.
 *
 * ## The previous result is saved before the new one is cleared
 *
 * `+0x98 = +0x94` then `+0x94 = 0`, in that order, so a caller reading +0x98 sees
 * the prior frame's answer for the whole of this one. Clearing first would lose it.
 *
 * ## The obstruction check is gated on a flag, and runs before the refresh
 *
 * Bit 8 of +0x38 suppresses `mobyAttitudeCheckAnchorObstruction`. It runs before
 * the staleness test, so an obstructed controller is detected even on a frame where
 * everything else is skipped.
 */
int mobyAttitudeUpdateController_Metropolis(Moby *m, void *arg, float t)
{
    unsigned char *ctl = (unsigned char *)mobyAttitudeGetController_Metropolis(m);
    void *scratchA[4];
    void *scratchB[4];

    if (ctl == 0) {
        return 8;
    }

    if (g_attitudeFrameStamp == *(int *)(ctl + 0xBC)) {
        return *(int *)(ctl + 0x94);   /* already run this frame */
    }

    *(int *)(ctl + 0x98) = *(int *)(ctl + 0x94);
    *(int *)(ctl + 0x94) = 0;

    if (!(*(unsigned int *)(ctl + 0x38) & 0x100)) {
        mobyAttitudeCheckAnchorObstruction_Metropolis(m, ctl);
    }

    if (g_attitudeTickCounter - *(int *)(ctl + 0xBC) >= 2
        || *(int *)(ctl + 0xBC) == 0) {
        int i;

        mobyAttitudeRefreshGroundContact_Metropolis(m, ctl, 0.0f);

        *(unsigned int *)(ctl + 0x9C) &= ~3u;
        *(float *)(ctl + 0xB4) = 0.0f;
        ctl[0xEA] = 0xFF;
        for (i = 0; i < 4; i++) {
            *(int *)(ctl + 0xA0 + i * 4) = 0;
        }
        *(int *)(ctl + 0x80) = 0;
    }

    *(int *)(ctl + 0xBC) = g_attitudeTickCounter;

    mobyAttitudeCacheMobyPosition_Metropolis(m, ctl);
    mobyAttitudeUpdateDirectionAndPitch_Metropolis(m, ctl, arg,
                                                   scratchA, scratchB, t);
    mobyAttitudeApplyDirectionOffset_Metropolis(m, ctl);
    mobyAttitudeEvaluateLimitsAndAnimation_Metropolis(m, ctl, arg);
    mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(m, ctl, t);
    mobyAttitudeAccumulateFrameStats_Metropolis();

    return *(int *)(ctl + 0x94);
}
