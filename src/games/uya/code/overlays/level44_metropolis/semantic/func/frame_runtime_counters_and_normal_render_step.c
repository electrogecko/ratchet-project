/* Shared frame counters and the normal-mode render-stage scheduler.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern unsigned char *D_2412E4;
extern int D_244FA8;
extern int D_2412AC;
extern int D_240508;
extern int D_242B14;
extern int D_24145C;
extern int D_2019F8[];
extern int D_248698;
extern int D_2433A0;

extern volatile int g_renderVu1TimingCounter_Metropolis;    /* 0x10000800 */
extern int g_renderFovCalibrationMode_Metropolis;           /* 0x1a5990 */
extern int D_241BC0;
extern int D_241BC4;
extern int g_modeCurrentGameplayMode_Metropolis;            /* 0x2412a8 */
extern signed char g_frameMode2PadUpdateBlocked_Metropolis; /* 0x2591e1 */
extern int vaGSFrame_Metropolis;

extern void padUpdateAllControllers_Metropolis(void);
/* Deliberately old-style: retail does not materialize an argument before this
 * call and forwards the live a0 left by padUpdateAllControllers. */
extern void modeUpdateGameplay_Metropolis();
extern void modeUpdateLevelStreamFade_Metropolis(void);
extern void playerSoundUpdateAllPatternOutputs_Metropolis(void);
extern void func_0x00139e08(int value);

#define FR32(base, offset) (*(int *)((unsigned char *)(base) + (offset)))
#define FRF(base, offset)  (*(float *)((unsigned char *)(base) + (offset)))

/* frameUpdateGameplayCounters_Metropolis  65 instructions
 * contract : maintain idle/frame counters, one indexed activity counter, and a stale-frame latch
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : context pointer and configuration index are trusted; all counters wrap
 *
 * The idle run increments only when +0x1a0 and four exact float fields are zero;
 * NaNs therefore reset it. Both global frame counters advance unconditionally.
 * An enabled session increments the unchecked 0x2019f8[index] counter only during
 * the first 900 idle frames. The freshness check compares 0x248698 with the old
 * value of 0x240508, because that counter has already been incremented.
 */
void frameUpdateGameplayCounters_Metropolis(void)
{
    unsigned char *context = D_2412E4;

    if (FR32(context, 0x1A0) == 0 &&
        FRF(context, 0x108) == 0.0f &&
        FRF(context, 0x10C) == 0.0f &&
        FRF(context, 0x100) == 0.0f &&
        FRF(context, 0x104) == 0.0f) {
        ++D_244FA8;
    } else {
        D_244FA8 = 0;
    }

    ++D_2412AC;
    ++D_240508;
    if (D_242B14 != 0 && D_244FA8 < 900)
        ++D_2019F8[D_24145C];
    if (D_248698 != D_240508 - 1)
        D_2433A0 = -1;
}

/* frameStepRenderNormalMode_Metropolis  98 instructions
 * contract : advance the four-stage timing scheduler and execute its frame slice
 * confidence: high
 * matchable: NO -- gameplay update consumes a call-clobbered live a0 register
 * risks    : the timing word is volatile MMIO; unknown stage values increment age
 *            and return without presenting or incrementing the GS frame
 *
 * Threshold is 0x2580, or 0x2d00 in calibration mode. Stage zero waits above it;
 * stage one lasts two calls; stage two lasts until age four and timing falls back
 * to/below the threshold; stage three normalizes to zero. Age is incremented after
 * transition handling. Stage one only advances GS frame. Stage two optionally
 * updates pads/gameplay or stream fade, always updates sound, then presents.
 * Stage zero presents directly. A dormant stage-three dispatch arm would present
 * twice, but the earlier normalization makes it unreachable without an external
 * write between the two global loads.
 */
void frameStepRenderNormalMode_Metropolis(void)
{
    int threshold = g_renderFovCalibrationMode_Metropolis != 0
        ? 0x2D00 : 0x2580;
    int timing = g_renderVu1TimingCounter_Metropolis;
    int stage = D_241BC0;

    if (stage == 0) {
        if (threshold < timing) {
            D_241BC4 = 0;
            D_241BC0 = 1;
        }
    } else if (stage == 1) {
        if (D_241BC4 >= 2) {
            D_241BC4 = 0;
            D_241BC0 = 2;
        }
    } else if (stage == 2) {
        if (D_241BC4 >= 4 && timing <= threshold) {
            D_241BC4 = 0;
            D_241BC0 = 3;
        }
    } else if (stage == 3) {
        D_241BC0 = 0;
        D_241BC4 = 0;
    }

    ++D_241BC4;
    stage = D_241BC0;
    if (stage == 0) {
        func_0x00139e08(0);
    } else if (stage == 1) {
        ++vaGSFrame_Metropolis;
        return;
    } else if (stage == 2) {
        if (threshold < timing)
            D_241BC4 = 0;
        if (g_modeCurrentGameplayMode_Metropolis == 0) {
            padUpdateAllControllers_Metropolis();
            modeUpdateGameplay_Metropolis();
        } else if (g_modeCurrentGameplayMode_Metropolis == 2 &&
                   g_frameMode2PadUpdateBlocked_Metropolis == 0) {
            padUpdateAllControllers_Metropolis();
            modeUpdateLevelStreamFade_Metropolis();
        }
        playerSoundUpdateAllPatternOutputs_Metropolis();
        func_0x00139e08(0);
    } else if (stage == 3) {
        func_0x00139e08(0);
        func_0x00139e08(0);
    } else {
        return;
    }
    ++vaGSFrame_Metropolis;
}
