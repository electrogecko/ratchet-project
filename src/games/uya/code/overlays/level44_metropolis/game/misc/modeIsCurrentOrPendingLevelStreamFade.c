/* shelf-compile-profile: o1 */
/* Subsystem: misc | Shelf: modeIsCurrentOrPendingLevelStreamFade */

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