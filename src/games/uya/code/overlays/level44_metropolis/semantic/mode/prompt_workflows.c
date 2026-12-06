/* Overlay async prompt setup and resolution (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef void (*ModePromptCallback)(void);

extern unsigned int g_modeOverlayPromptFlags_Metropolis;                /* 0x24057c */
extern int g_modeOverlayState_Metropolis;                               /* 0x240578 */
extern int g_modeOverlayContextType_Metropolis;                         /* 0x1a4568 */
extern int g_modeOverlayElapsedFrames_Metropolis;                       /* 0x1a456c */
extern int g_modeOverlayPromptResult_Metropolis;                        /* 0x1a4570 */
extern int g_modeOverlayPromptGate_Metropolis;                          /* 0x1a4574 */
extern short g_modeOverlayResolvedValue_Metropolis;                     /* 0x1a4578 */
extern int g_modeOverlayAsyncBlocker_Metropolis;                        /* 0x1a4584 */
extern int g_modeOverlayTimeoutExtension_Metropolis;                    /* 0x1a4580 */
extern int g_modeOverlayDirtyPromptState_Metropolis;                    /* 0x1a46a8 */
extern int g_modeOverlayCallbackType_Metropolis;                        /* 0x1a46bc */
extern int g_modeOverlayCallbackResult_Metropolis;                      /* 0x1a46c4 */
extern int g_modeOverlayCallbackGuard_Metropolis;                       /* 0x1a46cc */
extern int g_modeOverlaySaveEntries_Metropolis[][7];                    /* 0x1a4590, 0x1c stride */
extern ModePromptCallback g_modeOverlaySaveCallback_Metropolis;         /* 0x2431e4 */
extern ModePromptCallback g_modeOverlaySaveCompletion_Metropolis;       /* 0x2431e8 */
extern ModePromptCallback g_modeOverlayConfirmCallback_Metropolis;      /* 0x2431ec */
extern ModePromptCallback g_modeOverlayCompletionCallback_Metropolis;   /* 0x2431f0 */
extern ModePromptCallback g_modeOverlayPromptCallback_Metropolis;       /* 0x2431f4 */
extern int g_modeOverlayReturnIndex_Metropolis;                         /* 0x2431f8 */
extern unsigned char g_modeOverlayOnlineVariant_Metropolis;             /* 0x242b2c */
extern unsigned char g_modeOverlayOnlineReady_Metropolis;               /* 0x242b2d */
extern unsigned char g_modeOverlayConfirmActive_Metropolis;             /* 0x2484f0 */
extern unsigned char g_modeOverlayPendingRequest_Metropolis;            /* 0x2484f8 */
extern int modeOverlaySetQueuedReturnMode_Metropolis(unsigned int mode);
extern void modeOverlayClearAcceptCancelFlags_Metropolis(void);

/* modeOverlayRequestAsyncSavePrompt  34 instructions
 * contract : (saveCb,returnIndex,completionCb) -> void; resets prompt state, installs save callbacks, and selects flag variant two
 * confidence: high -- callback slots, byte latches, return index, clearing order, and final mask/OR are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayRequestAsyncSavePrompt_Metropolis(
    void *saveCallback, int returnIndex, void *completionCallback)
{
    g_modeOverlayDirtyPromptState_Metropolis = 0;
    g_modeOverlayConfirmCallback_Metropolis = 0;
    g_modeOverlayCompletionCallback_Metropolis = 0;
    g_modeOverlayPromptCallback_Metropolis = 0;
    g_modeOverlayPendingRequest_Metropolis = 0;
    g_modeOverlayConfirmActive_Metropolis = 0;
    g_modeOverlaySaveCallback_Metropolis = (ModePromptCallback)saveCallback;
    g_modeOverlaySaveCompletion_Metropolis = (ModePromptCallback)completionCallback;
    g_modeOverlayReturnIndex_Metropolis = returnIndex;
    modeOverlayClearAcceptCancelFlags_Metropolis();
    g_modeOverlayPromptResult_Metropolis = 0;
    g_modeOverlayPromptFlags_Metropolis =
        (g_modeOverlayPromptFlags_Metropolis & 0xFFFFBFAB) | 2;
}

/* modeOverlayRequestAsyncConfirmPrompt  33 instructions
 * contract : (confirmCb,returnIndex,completionCb) -> void; resets prompt state, installs confirm callbacks, and selects flag variant four
 * confidence: high -- distinct callback slots, active byte, return index, and final mask/OR are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayRequestAsyncConfirmPrompt_Metropolis(
    void *confirmCallback, int returnIndex, void *completionCallback)
{
    g_modeOverlayPromptResult_Metropolis = 0;
    g_modeOverlayDirtyPromptState_Metropolis = 0;
    g_modeOverlaySaveCallback_Metropolis = 0;
    g_modeOverlaySaveCompletion_Metropolis = 0;
    g_modeOverlayPromptCallback_Metropolis = 0;
    g_modeOverlayPendingRequest_Metropolis = 0;
    g_modeOverlayConfirmCallback_Metropolis = (ModePromptCallback)confirmCallback;
    g_modeOverlayCompletionCallback_Metropolis = (ModePromptCallback)completionCallback;
    g_modeOverlayReturnIndex_Metropolis = returnIndex;
    modeOverlayClearAcceptCancelFlags_Metropolis();
    g_modeOverlayConfirmActive_Metropolis = 1;
    g_modeOverlayPromptFlags_Metropolis =
        (g_modeOverlayPromptFlags_Metropolis & 0xFFFFBFAD) | 4;
}

/* modeOverlayRequestDirtyPrompt  37 instructions
 * contract : (returnMode,completionCb) -> bool; queues modes zero..three and initializes the dirty-prompt callback variant
 * confidence: high -- setter gate, six slot clears, byte latches, callback, masks, and return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int modeOverlayRequestDirtyPrompt_Metropolis(
    int returnMode, void *completionCallback)
{
    int accepted = modeOverlaySetQueuedReturnMode_Metropolis((unsigned int)returnMode);
    if (accepted) {
        g_modeOverlayPromptResult_Metropolis = 0;
        g_modeOverlayPromptFlags_Metropolis =
            (g_modeOverlayPromptFlags_Metropolis & 0xFFFFFFB9) | 0x10;
        g_modeOverlayDirtyPromptState_Metropolis = 0;
        g_modeOverlaySaveCallback_Metropolis = 0;
        g_modeOverlaySaveCompletion_Metropolis = 0;
        g_modeOverlayConfirmCallback_Metropolis = 0;
        g_modeOverlayCompletionCallback_Metropolis = 0;
        g_modeOverlayPendingRequest_Metropolis = 0;
        g_modeOverlayConfirmActive_Metropolis = 0;
        g_modeOverlayPromptCallback_Metropolis = (ModePromptCallback)completionCallback;
        modeOverlayClearAcceptCancelFlags_Metropolis();
    }
    return accepted;
}

/* modeOverlayResolveState4OrOnline  35 instructions
 * contract : () -> void; resolves context-two pop/cancel flags to state 7/9/0x1a, otherwise enters state four
 * confidence: high -- flag precedence, xor clear, online byte, and state values are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayResolveState4OrOnline_Metropolis(void)
{
    if (g_modeOverlayContextType_Metropolis != 2) {
        g_modeOverlayState_Metropolis = 4;
    } else if ((g_modeOverlayPromptFlags_Metropolis & 0x20) != 0) {
        modeOverlayClearAcceptCancelFlags_Metropolis();
        g_modeOverlayState_Metropolis =
            g_modeOverlayOnlineVariant_Metropolis == 0 ? 7 : 0x1A;
    } else if ((g_modeOverlayPromptFlags_Metropolis & 8) != 0) {
        g_modeOverlayState_Metropolis = 9;
        g_modeOverlayPromptFlags_Metropolis ^= 8;
    }
}

/* modeOverlayResolveAsyncState1  38 instructions
 * contract : () -> void; clears save variant two and, after successful async completion, chooses state one or blocked state 0x18
 * confidence: high -- unconditional bit clear, completion gate, blocker pair, flag 0x40, callback, and clear order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayResolveAsyncState1_Metropolis(void)
{
    g_modeOverlayPromptFlags_Metropolis &= ~2u;
    if (g_modeOverlayCallbackType_Metropolis == 2 &&
        g_modeOverlayCallbackResult_Metropolis < 0) {
        if (g_modeOverlayCallbackGuard_Metropolis == 0 &&
            g_modeOverlayAsyncBlocker_Metropolis == 0) {
            g_modeOverlayState_Metropolis = 1;
        } else {
            g_modeOverlayPromptFlags_Metropolis |= 0x40;
            g_modeOverlayState_Metropolis = 0x18;
        }
        if (g_modeOverlaySaveCompletion_Metropolis != 0) {
            g_modeOverlaySaveCompletion_Metropolis();
            g_modeOverlaySaveCompletion_Metropolis = 0;
        }
    }
}

/* modeOverlayResolveSaveLoadState  47 instructions
 * contract : () -> void; after async completion, routes valid slots to state 0x21 or finalizes invalid/forced slots into state 0x19
 * confidence: high -- 0x1c record stride, field-zero test, flag 0x6000 override, callbacks, halfword publication, and states are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : returnIndex is unchecked before indexing the fixed entry table
 */
void modeOverlayResolveSaveLoadState_Metropolis(void)
{
    if (g_modeOverlayCallbackType_Metropolis == 2 &&
        g_modeOverlayCallbackResult_Metropolis < 0) {
        if (g_modeOverlaySaveEntries_Metropolis[g_modeOverlayReturnIndex_Metropolis][0] == -1 ||
            (g_modeOverlayPromptFlags_Metropolis & 0x6000) != 0) {
            modeOverlayClearAcceptCancelFlags_Metropolis();
            g_modeOverlayPromptFlags_Metropolis &= ~0x4000u;
            if (g_modeOverlaySaveCallback_Metropolis != 0) {
                g_modeOverlaySaveCallback_Metropolis();
                g_modeOverlaySaveCallback_Metropolis = 0;
            }
            g_modeOverlayState_Metropolis = 0x19;
            g_modeOverlayResolvedValue_Metropolis =
                (unsigned short)g_modeOverlayReturnIndex_Metropolis;
        } else {
            g_modeOverlayState_Metropolis = 0x21;
        }
    }
}

/* func_004655F8  33 instructions
 * contract : () -> void; resolve context and prompt variants before consuming guarded flags 0x80 or 0x100
 * confidence: high -- fall-through state writes, flag precedence, xor clears, flag 0x40, and state values are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_004655F8(void)
{
    unsigned int flags;

    if (g_modeOverlayContextType_Metropolis != 2) {
        g_modeOverlayState_Metropolis = 4;
    } else {
        flags = g_modeOverlayPromptFlags_Metropolis;
        if ((flags & 4) != 0) {
            g_modeOverlayState_Metropolis = 0x1E;
        } else if ((flags & 2) != 0) {
            g_modeOverlayState_Metropolis = 0x1D;
        }
    }

    flags = g_modeOverlayPromptFlags_Metropolis;
    if ((flags & 0x80) != 0) {
        g_modeOverlayPromptFlags_Metropolis = (flags ^ 0x80) | 0x40;
        g_modeOverlayState_Metropolis = 0x18;
    } else if ((flags & 0x100) != 0) {
        g_modeOverlayPromptFlags_Metropolis = (flags ^ 0x100) | 0x40;
        g_modeOverlayState_Metropolis = 0x16;
    }
}

/* func_00465748  25 instructions
 * contract : () -> void; consume prompt flag 0x20 and route context-two prompts through gate/result states seven, eleven, or zero
 * confidence: high -- flag clear, context gate, prompt gate/result fields, result clear, and state values are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00465748(void)
{
    g_modeOverlayPromptFlags_Metropolis &= ~0x20u;
    if (g_modeOverlayContextType_Metropolis == 2) {
        if (g_modeOverlayPromptGate_Metropolis == 0) {
            g_modeOverlayState_Metropolis = 7;
        } else if (g_modeOverlayPromptResult_Metropolis != 0) {
            g_modeOverlayPromptResult_Metropolis = 0;
            g_modeOverlayState_Metropolis = 0x0B;
        } else {
            g_modeOverlayState_Metropolis = 0;
        }
    }
}

/* func_004657B0  19 instructions
 * contract : () -> void; route non-gameplay contexts to state four, otherwise route online/flagged prompts to state eight
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_004657B0(void)
{
    if (g_modeOverlayContextType_Metropolis != 2) {
        g_modeOverlayState_Metropolis = 4;
    } else if (g_modeOverlayOnlineReady_Metropolis != 0 ||
               (g_modeOverlayPromptFlags_Metropolis & 0x12) != 0) {
        g_modeOverlayState_Metropolis = 8;
    }
}

/* func_004658C0  24 instructions
 * contract : () -> void; route completed callbacks to state 0x10 or guarded state 0x13
 * confidence: high -- callback completion gate, guard branch, flag 0x40, and state values are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_004658C0(void)
{
    if (g_modeOverlayCallbackType_Metropolis == 2 &&
        g_modeOverlayCallbackResult_Metropolis < 0) {
        if (g_modeOverlayCallbackGuard_Metropolis != 0) {
            g_modeOverlayState_Metropolis = 0x13;
            g_modeOverlayPromptFlags_Metropolis |= 0x40;
        } else {
            g_modeOverlayState_Metropolis = 0x10;
        }
    }
}

/* func_00465960  22 instructions
 * contract : () -> void; finalize a completed callback into state 0x0d while resetting its guard, result, and prompt latch
 * confidence: high -- callback completion gate, flag 0x800 clear, field resets, and state value are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00465960(void)
{
    if (g_modeOverlayCallbackType_Metropolis == 2 &&
        g_modeOverlayCallbackResult_Metropolis < 0) {
        g_modeOverlayCallbackGuard_Metropolis = 0;
        g_modeOverlayCallbackResult_Metropolis = 7;
        g_modeOverlayState_Metropolis = 0x0D;
        g_modeOverlayPromptFlags_Metropolis &= ~0x800u;
        g_modeOverlayPromptResult_Metropolis = 0;
    }
}

/* func_004659B8  38 instructions
 * contract : () -> void; route completed unguarded callbacks by context, selected value, and a 600-frame timeout window
 * confidence: high -- branch-likely loads, signed-halfword sentinels, timeout sum, and state values are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_004659B8(void)
{
    if (g_modeOverlayCallbackType_Metropolis == 2 &&
        g_modeOverlayCallbackResult_Metropolis < 0) {
        if (g_modeOverlayCallbackGuard_Metropolis != 0) {
            g_modeOverlayState_Metropolis = 0x0E;
        } else if (g_modeOverlayContextType_Metropolis != 2) {
            g_modeOverlayState_Metropolis = 4;
        } else if (g_modeOverlayResolvedValue_Metropolis == -2) {
            if (g_modeOverlayElapsedFrames_Metropolis +
                    g_modeOverlayTimeoutExtension_Metropolis < 600) {
                g_modeOverlayState_Metropolis = 0x15;
            } else {
                g_modeOverlayState_Metropolis = 0x0E;
            }
        } else if (g_modeOverlayResolvedValue_Metropolis >= -1) {
            g_modeOverlayState_Metropolis = 0x12;
        }
    }
}

/* func_00465A50  22 instructions
 * contract : () -> void; finalize a completed callback into state 0x20 while resetting its guard, result, and prompt latch
 * confidence: high -- callback completion gate, flag 0x800 clear, field resets, and state value are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00465A50(void)
{
    if (g_modeOverlayCallbackType_Metropolis == 2 &&
        g_modeOverlayCallbackResult_Metropolis < 0) {
        g_modeOverlayCallbackGuard_Metropolis = 0;
        g_modeOverlayCallbackResult_Metropolis = 7;
        g_modeOverlayState_Metropolis = 0x20;
        g_modeOverlayPromptFlags_Metropolis &= ~0x800u;
        g_modeOverlayPromptResult_Metropolis = 0;
    }
}

/* func_00465C58  23 instructions
 * contract : () -> void; finalize a completed callback into state 0x11 while clearing prompt flags two and 0x10
 * confidence: high -- callback completion gate, flag masks, field resets, and state value are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00465C58(void)
{
    if (g_modeOverlayCallbackType_Metropolis == 2 &&
        g_modeOverlayCallbackResult_Metropolis < 0) {
        g_modeOverlayPromptFlags_Metropolis &= ~2u;
        g_modeOverlayPromptFlags_Metropolis &= ~0x10u;
        g_modeOverlayCallbackResult_Metropolis = 9;
        g_modeOverlayCallbackGuard_Metropolis = 0;
        g_modeOverlayState_Metropolis = 0x11;
    }
}

/* func_00465CB8  26 instructions
 * contract : () -> void; route completed callbacks to state 0x1f or guarded state 0x14
 * confidence: high -- callback completion gate, guard branch, flag 0x40, resolved-value clear, and state values are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00465CB8(void)
{
    if (g_modeOverlayCallbackType_Metropolis == 2 &&
        g_modeOverlayCallbackResult_Metropolis < 0) {
        if (g_modeOverlayCallbackGuard_Metropolis != 0) {
            g_modeOverlayState_Metropolis = 0x14;
            g_modeOverlayPromptFlags_Metropolis |= 0x40;
        } else {
            g_modeOverlayResolvedValue_Metropolis = 0;
            g_modeOverlayState_Metropolis = 0x1F;
            g_modeOverlayDirtyPromptState_Metropolis = 0;
        }
    }
}

/* func_00465BE8  28 instructions
 * contract : () -> void; route non-gameplay contexts to state four and consume online flag 0x20 or observe flag 0x2000
 * confidence: high -- context gate, flag precedence, online byte, xor clear, and state values are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00465BE8(void)
{
    unsigned int flags;

    if (g_modeOverlayContextType_Metropolis != 2) {
        g_modeOverlayState_Metropolis = 4;
        return;
    }

    flags = g_modeOverlayPromptFlags_Metropolis;
    if ((flags & 0x20) != 0) {
        g_modeOverlayPromptFlags_Metropolis = flags ^ 0x20;
        g_modeOverlayState_Metropolis =
            g_modeOverlayOnlineVariant_Metropolis != 0 ? 0x1B : 0x0E;
    } else if ((flags & 0x2000) != 0) {
        g_modeOverlayState_Metropolis = 0x10;
    }
}

/* func_00465E50  40 instructions
 * contract : () -> void; resolve a priority-ordered bank of overlay prompt flags
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00465E50(void)
{
    unsigned int flags = g_modeOverlayPromptFlags_Metropolis;

    if (flags & 0x004) g_modeOverlayState_Metropolis = 0x1E;
    if (flags & 0x002) g_modeOverlayState_Metropolis = 0x1D;
    if (flags & 0x800) g_modeOverlayState_Metropolis = 0x0C;
    if (flags & 0x080) {
        g_modeOverlayPromptFlags_Metropolis = (flags ^ 0x080) | 0x040;
        g_modeOverlayState_Metropolis = 0x18;
        return;
    }
    if (flags & 0x100) {
        g_modeOverlayPromptFlags_Metropolis = (flags ^ 0x100) | 0x040;
        g_modeOverlayState_Metropolis = 0x16;
        return;
    }
    if (g_modeOverlayContextType_Metropolis != 2)
        g_modeOverlayState_Metropolis = 4;
}

/* func_00465FD0  24 instructions
 * contract : () -> void; clear flag four and route completed callback state
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00465FD0(void)
{
    g_modeOverlayPromptFlags_Metropolis &= ~4u;
    if (g_modeOverlayCallbackType_Metropolis == 2 &&
        g_modeOverlayCallbackResult_Metropolis < 0) {
        if (g_modeOverlayCallbackGuard_Metropolis == 0) {
            g_modeOverlayState_Metropolis = g_modeOverlayCallbackType_Metropolis;
        } else {
            g_modeOverlayPromptFlags_Metropolis |= 0x40;
            g_modeOverlayState_Metropolis = 0x16;
        }
    }
}

static void funcResolveOverlayFlags2020(int state)
{
    if (g_modeOverlayContextType_Metropolis != 2) {
        g_modeOverlayState_Metropolis = 4;
    } else if ((g_modeOverlayPromptFlags_Metropolis & 0x2020) != 0) {
        g_modeOverlayPromptFlags_Metropolis &= ~0x2020u;
        g_modeOverlayState_Metropolis = state;
    }
}

/* func_004660F8  21 instructions
 * contract : () -> void; consume flags 0x2020 into state seven
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_004660F8(void)
{
    funcResolveOverlayFlags2020(7);
}

/* func_00466150  21 instructions
 * contract : () -> void; consume flags 0x2020 into state fourteen
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00466150(void)
{
    funcResolveOverlayFlags2020(0x0E);
}
