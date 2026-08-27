/* Small mode/overlay state helpers (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_modeOverlayReturnMode_Metropolis;                          /* 0x2415c0 */
extern int g_modeOverlayInternalState_Metropolis;                       /* 0x242a20 */
extern int g_modeOverlayCurrentStreamState_Metropolis;                  /* 0x242a90 */
extern int g_modeCurrentGameplayMode_Metropolis;                        /* 0x2412a8 */
extern unsigned int g_modeOverlayPromptFlags_Metropolis;                /* 0x24057c */
extern unsigned char g_modeOverlayPendingRequest_Metropolis;            /* 0x2484f8 */
extern int g_modeOverlayQueuedReturnMode_Metropolis;                    /* 0x2431e0 */
extern int g_modeOverlayDirtyPromptState_Metropolis;                    /* 0x1a46a8 */
extern float g_mode8SharedMeterValue_Metropolis;                        /* 0x249200 */
extern unsigned char g_mode8SlotState_Metropolis[][0x20];               /* 0x2c0ba0 */
/* This is the first word of a wider state record.  Leaving the external array
 * bound open keeps -G8 from inventing a standalone small-data scalar. */
extern int g_mode4PageCarouselDelayTicks_Metropolis[];                  /* 0x2588ec */
extern int vaFastDecTimeInt_Metropolis(int *timer);                     /* 0x451b78 */
extern void modeOverlayRequestAsyncSavePrompt_Metropolis(
    void *saveCallback, int returnMode, void *completionCallback);

/* modeOverlaySetReturnMode  2 instructions
 * contract : (mode) -> void; stores the immediate overlay return mode
 * confidence: exact -- lone delay-slot store
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlaySetReturnMode_Metropolis(int mode)
{
    g_modeOverlayReturnMode_Metropolis = mode;
}

/* modeOverlayHasPendingRequest  2 instructions
 * contract : () -> byte; returns the raw pending-request byte without normalization
 * confidence: exact -- lone unsigned-byte delay-slot load
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
unsigned int modeOverlayHasPendingRequest_Metropolis(void)
{
    return g_modeOverlayPendingRequest_Metropolis;
}

/* mode8GetSharedMeterValue  2 instructions
 * contract : () -> float; returns the shared mode-eight meter in f0
 * confidence: exact -- lone float delay-slot load
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
float mode8GetSharedMeterValue_Metropolis(void)
{
    return g_mode8SharedMeterValue_Metropolis;
}

/* modeOverlaySetInternalState3  3 instructions
 * contract : () -> void; sets internal overlay state to three
 * confidence: exact -- constant and delay-slot store
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlaySetInternalState3_Metropolis(void)
{
    g_modeOverlayInternalState_Metropolis = 3;
}

/* modeOverlayFlagDirtyPrompt  7 instructions
 * contract : () -> void; clears the dirty-prompt side state and sets prompt flag 0x800
 * confidence: high -- absolute clear, read/OR, and aliased gp-relative store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayFlagDirtyPrompt_Metropolis(void)
{
    g_modeOverlayDirtyPromptState_Metropolis = 0;
    g_modeOverlayPromptFlags_Metropolis |= 0x800;
}

/* modeOverlayFlagForceAccept  5 instructions
 * contract : () -> void; sets prompt flag 0x2000
 * confidence: exact
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayFlagForceAccept_Metropolis(void)
{
    g_modeOverlayPromptFlags_Metropolis |= 0x2000;
}

/* modeOverlayFlagPopStackOnAccept  5 instructions
 * contract : () -> void; sets prompt flag 0x20
 * confidence: exact
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayFlagPopStackOnAccept_Metropolis(void)
{
    g_modeOverlayPromptFlags_Metropolis |= 0x20;
}

/* modeOverlayClearAcceptCancelFlags  8 instructions
 * contract : () -> void; clears prompt bits 1,2,3,4, and 12
 * confidence: high -- five retail AND masks collapse exactly to 0xffffefe1
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayClearAcceptCancelFlags_Metropolis(void)
{
    g_modeOverlayPromptFlags_Metropolis &= ~0x101E;
}

/* modeOverlayClearPromptFlags  8 instructions
 * contract : () -> void; clears prompt bits 5 and 13
 * confidence: exact -- two AND masks
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayClearPromptFlags_Metropolis(void)
{
    g_modeOverlayPromptFlags_Metropolis &= ~0x2020;
}

/* mode8ClearSlotState  8 instructions
 * contract : (slot) -> void; clears slot+0x1c only for nonnegative indices
 * confidence: high -- signed gate, 0x20 stride, base, and field are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : there is no upper-bound check
 */
void mode8ClearSlotState_Metropolis(int slot)
{
    if (slot >= 0)
        *(unsigned int *)(g_mode8SlotState_Metropolis[slot] + 0x1C) = 0;
}

/* mode4PageCarouselTickDelay  8 instructions
 * contract : () -> bool; decrements the carousel delay and preserves the shared helper's return value
 * confidence: exact -- address, helper call, and untouched return register are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int mode4PageCarouselTickDelay_Metropolis(void)
{
    return vaFastDecTimeInt_Metropolis(g_mode4PageCarouselDelayTicks_Metropolis);
}

/* mode4PageCarouselInterpolateTextX  9 instructions
 * contract : (start,end,t) -> int; truncates start*t + (end-start)*t^2
 * confidence: high -- operation order and trunc.w.s conversion are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : this is not a conventional linear interpolation
 */
int mode4PageCarouselInterpolateTextX_Metropolis(float start, float end, float t)
{
    return (int)(start * t + (end - start) * (t * t));
}

/* modeOverlaySetQueuedReturnMode  10 instructions
 * contract : (mode) -> bool; accepts unsigned values zero through three, stores the mode, and sets flag 0x1000
 * confidence: high -- unsigned range test, stores, flag, and return values are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int modeOverlaySetQueuedReturnMode_Metropolis(unsigned int mode)
{
    if (mode >= 4) return 0;
    g_modeOverlayQueuedReturnMode_Metropolis = (int)mode;
    g_modeOverlayPromptFlags_Metropolis |= 0x1000;
    return 1;
}

/* modeIsCurrentOrPendingLevelStreamFade  12 instructions
 * contract : () -> bool; true when either the current stream state or gameplay mode equals two
 * confidence: high -- comparison order and normalized return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int modeIsCurrentOrPendingLevelStreamFade_Metropolis(void)
{
    return g_modeOverlayCurrentStreamState_Metropolis == 2 ||
           g_modeCurrentGameplayMode_Metropolis == 2;
}

/* modeOverlayRequestAsyncLoadPrompt  12 instructions
 * contract : (loadCb,returnIndex,completionCb) -> void; forwards all arguments through shared save setup, then marks load flag 0x4000
 * confidence: high -- preserved argument registers, setup call, and post-call flag OR are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayRequestAsyncLoadPrompt_Metropolis(
    void *loadCallback, int returnMode, void *completionCallback)
{
    modeOverlayRequestAsyncSavePrompt_Metropolis(
        loadCallback, returnMode, completionCallback);
    g_modeOverlayPromptFlags_Metropolis |= 0x4000;
}
