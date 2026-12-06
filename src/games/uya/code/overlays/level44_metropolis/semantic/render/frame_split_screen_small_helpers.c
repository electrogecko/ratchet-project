/* Small frame-step and split-screen gameplay helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern volatile int g_renderVu1TimingCounter_Metropolis;      /* 0x10000800 */
extern int g_renderFovCalibrationMode_Metropolis;             /* 0x1a5990 */
extern signed char g_frameMode2PadUpdateBlocked_Metropolis;   /* 0x2591e1 */
extern int vaGSFrame_Metropolis;                              /* 0x248048 */
extern int g_modeHudUpdatesEnabled_Metropolis;                /* 0x242b80 */
extern float g_splitScreenViewFrameAges_Metropolis[4];        /* 0x247e90 */
extern unsigned char *vaPlayerStructArray_Metropolis[8];      /* 0x2494a0 */

extern void padUpdateAllControllers_Metropolis(void);
extern void modeUpdateLevelStreamFade_Metropolis(void);
extern void playerSoundUpdateAllPatternOutputs_Metropolis(void);
extern void func_0x00139e08(int value);
extern void padUpdateFromCachedPacket_Metropolis(void *padState);
extern void modeUpdateGameplay_Metropolis(void);

/* frameStepRenderAltMode2_Metropolis  32 instructions
 * contract : optionally refresh pads/fade after the timing threshold, then
 *            update sound, present/finish the frame, and increment GS frame
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : timing counter is a memory-mapped volatile word; globals are trusted
 *
 * ## CALIBRATION MODE SELECTS 0X2D00 INSTEAD OF 0X2580
 *
 * Crossing the threshold is not sufficient: signed byte 0x2591e1 must also be
 * zero. The sound/present/frame-counter tail runs on every path.
 */
void frameStepRenderAltMode2_Metropolis(void)
{
    int threshold = g_renderFovCalibrationMode_Metropolis != 0
        ? 0x2D00 : 0x2580;

    if (g_renderVu1TimingCounter_Metropolis > threshold &&
        g_frameMode2PadUpdateBlocked_Metropolis == 0) {
        padUpdateAllControllers_Metropolis();
        modeUpdateLevelStreamFade_Metropolis();
    }
    playerSoundUpdateAllPatternOutputs_Metropolis();
    func_0x00139e08(0);
    ++vaGSFrame_Metropolis;
}

/* splitScreenRankViewSlotsByFrameAge_Metropolis  36 instructions
 * contract : rank all four view slots from smallest age to largest, write their
 *            indices, and poison each selected age with 1,000,000
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : outSlots must hold four ints; NaNs preserve retail's -1 hazard
 *
 * ## REQUESTED SLOT COUNT IS A RETAIL-DEAD ARGUMENT
 *
 * `$a0` is overwritten by the inner-loop index before any read. Retail always
 * writes four indices, even when callers pass two or three. If every remaining
 * candidate compares unordered (for example, all NaN), bestSlot remains -1 and
 * the final store writes before the age table; this routine intentionally keeps
 * that behavior.
 */
void splitScreenRankViewSlotsByFrameAge_Metropolis(
    int requestedSlotCount, int *outSlots)
{
    int rank;

    (void)requestedSlotCount;
    for (rank = 0; rank < 4; ++rank) {
        float bestAge = 1000000.0f;
        int bestSlot = -1;
        int slot;

        for (slot = 0; slot < 4; ++slot) {
            float age = g_splitScreenViewFrameAges_Metropolis[slot];

            if (age < bestAge) {
                bestAge = age;
                bestSlot = slot;
            }
        }
        outSlots[rank] = bestSlot;
        g_splitScreenViewFrameAges_Metropolis[bestSlot] = 1000000.0f;
    }
}

/* splitScreenRenderGameplayPass_Metropolis  33 instructions
 * contract : update live controllers or each cached player controller, then run
 *            one gameplay-mode update and refresh every player sound pattern
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player +0x2534 is trusted as a pad-state pointer
 *
 * ## ZERO GLOBAL MEANS EIGHT CACHED-PACKET UPDATES, NOT NO PAD UPDATE
 */
void splitScreenRenderGameplayPass_Metropolis(void)
{
    if (g_modeHudUpdatesEnabled_Metropolis != 0) {
        padUpdateAllControllers_Metropolis();
    } else {
        int playerSlot;

        for (playerSlot = 0; playerSlot < 8; ++playerSlot) {
            unsigned char *player = vaPlayerStructArray_Metropolis[playerSlot];

            if (player != 0) {
                void *padState = *(void **)(player + 0x2534);

                if (padState != 0)
                    padUpdateFromCachedPacket_Metropolis(padState);
            }
        }
    }
    modeUpdateGameplay_Metropolis();
    playerSoundUpdateAllPatternOutputs_Metropolis();
}
