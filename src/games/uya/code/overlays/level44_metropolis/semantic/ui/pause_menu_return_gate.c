/* Pause-menu modal return gate and pending-controls-return latch (Task 17,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void frameNoopCallback_Metropolis(void);
extern int soundPlayGlobalDefinition_Metropolis(int soundIndex, int flags, void *owner);

extern unsigned char *g_pauseMenuInputContext_Metropolis; /* *(void **)0x2412e4 */

extern int g_pauseMenuReturnMode_Metropolis;       /* %gp_rel -17272, 0x243dc8 */
extern int g_pauseMenuReturnGateReady_Metropolis;  /* %gp_rel -17268, 0x243dcc */
extern int g_pauseMenuReturnResult_Metropolis;     /* %gp_rel -17264, 0x243dd0 */
extern int g_pauseMenuReturnPromptArg1_Metropolis; /* %gp_rel -17260, 0x243dd4 */
extern int g_pauseMenuReturnPromptArg2_Metropolis; /* %gp_rel -17256, 0x243dd8 */
extern int g_pauseMenuReturnPromptArg3_Metropolis; /* %gp_rel -17252, 0x243ddc */
extern unsigned char g_pauseMenuReturnPromptFlags_Metropolis; /* %gp_rel -17248, 0x243de0 */
extern unsigned int g_pauseMenuReturnAcceptMask_Metropolis;   /* %gp_rel -17244, 0x243de4 */
extern unsigned int g_pauseMenuReturnCancelMask_Metropolis;   /* %gp_rel -17240, 0x243de8 */
extern int g_pauseMenuReturnLeftBound_Metropolis;  /* %gp_rel -17236, 0x243dec */
extern int g_pauseMenuReturnRightBound_Metropolis; /* %gp_rel -17232, 0x243df0 */
extern unsigned char g_pendingPauseControlsReturn_Metropolis; /* %gp_rel -17228, 0x243df4 */

#define PAD_PRESSED_MASK 0x01C4

/* uiClearPauseMenuReturnResult_Metropolis  2 instructions
 * proposed : uiClearPauseMenuReturnResult  == uiClearPauseMenuReturnResult_Metropolis 0x4ac060
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : the arm path clears 0x243dd0 before polling, and menu consumers read the same
 *            word as result 1/2 after polling reports completion
 */
void uiClearPauseMenuReturnResult_Metropolis(void)
{
    g_pauseMenuReturnResult_Metropolis = 0;
}

/* uiGetPauseMenuReturnResult_Metropolis  2 instructions
 * proposed : uiGetPauseMenuReturnResult  == uiGetPauseMenuReturnResult_Metropolis 0x4ac068
 * contract : (void) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : options and visual-menu consumers branch on returned values 1 and 2 as the
 *            accept and cancel outcomes written by the poller
 */
int uiGetPauseMenuReturnResult_Metropolis(void)
{
    return g_pauseMenuReturnResult_Metropolis;
}

/* uiSetPauseMenuReturnPadMasks_Metropolis  9 instructions
 * proposed : uiSetPauseMenuReturnPadMasks  == uiSetPauseMenuReturnPadMasks_Metropolis 0x4ac070
 * contract : (unsigned int acceptMask, unsigned int cancelMask) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : only the accept mask treats 0xffff as a default sentinel
 * evidence : the poller tests these two words against the pad pressed-bit word and assigns
 *            results 1 and 2 respectively
 *
 * ## THE DEFAULT CANCEL-MASK STORE IS DEAD BUT REAL
 *
 * The function writes `0x10` to 0x243de8 at 0x4ac084, then unconditionally overwrites that
 * word with `cancelMask` in the return delay slot at 0x4ac090. The export removes the first
 * store. It is retained here because it is an original compiler artefact; unlike the accept
 * mask, a cancel argument of `0xffff` remains `0xffff`.
 */
void uiSetPauseMenuReturnPadMasks_Metropolis(
    unsigned int acceptMask, unsigned int cancelMask)
{
    g_pauseMenuReturnAcceptMask_Metropolis = 0x40;
    g_pauseMenuReturnCancelMask_Metropolis = 0x10; /* dead store, overwritten below */
    if (acceptMask != 0xFFFF) {
        g_pauseMenuReturnAcceptMask_Metropolis = acceptMask;
    }
    g_pauseMenuReturnCancelMask_Metropolis = cancelMask;
}

/* uiSetPauseMenuReturnBounds_Metropolis  3 instructions
 * proposed : uiSetPauseMenuReturnBounds  == uiSetPauseMenuReturnBounds_Metropolis 0x4ac138
 * contract : (int left, int right) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the consumers that give these coordinates presentation meaning remain open
 * evidence : the arm routine initializes the adjacent pair to the screen-space values
 *            0x60 and 0x1a0
 */
void uiSetPauseMenuReturnBounds_Metropolis(int left, int right)
{
    g_pauseMenuReturnLeftBound_Metropolis = left;
    g_pauseMenuReturnRightBound_Metropolis = right;
}

/* uiArmPauseMenuReturnGate_Metropolis  39 instructions
 * proposed : uiArmPauseMenuReturnGate  == uiArmPauseMenuReturnGate_Metropolis 0x4ac098
 * contract : (int mode, int arg1, int arg2, int arg3, unsigned char flags) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the three stored presentation arguments and byte are not read by this poller;
 *            their finer types await reconstruction of the presentation consumer
 * evidence : the sole caller supplies prompt strings plus a fifth `$8` argument, while the
 *            callee requires ready state 1, clears the result, and initializes poll state
 *
 * ## GHIDRA DROPS THE FIFTH ARGUMENT
 *
 * `$8` is copied to `$20` at 0x4ac0d0 and stored as a byte at 0x243de0 in the delay slot of
 * the bounds call. The sole caller explicitly sets `$8 = 0` in the arm call's delay slot.
 * This is a five-argument ABI even though the export declares four.
 */
int uiArmPauseMenuReturnGate_Metropolis(
    int mode, int arg1, int arg2, int arg3, unsigned char flags)
{
    if (g_pauseMenuReturnGateReady_Metropolis != 1) {
        return 0;
    }

    g_pauseMenuReturnGateReady_Metropolis = 0;
    uiClearPauseMenuReturnResult_Metropolis();
    g_pauseMenuReturnMode_Metropolis = mode;
    g_pauseMenuReturnPromptArg1_Metropolis = arg1;
    g_pauseMenuReturnPromptArg2_Metropolis = arg2;
    g_pauseMenuReturnPromptArg3_Metropolis = arg3;
    g_pauseMenuReturnPromptFlags_Metropolis = flags;
    uiSetPauseMenuReturnBounds_Metropolis(0x60, 0x1A0);
    uiSetPauseMenuReturnPadMasks_Metropolis(0xFFFF, 0xFFFF);
    return 1;
}

/* uiPollPauseMenuReturnGate_Metropolis  56 instructions
 * proposed : uiPollPauseMenuReturnGate  == uiPollPauseMenuReturnGate_Metropolis 0x4ac148
 * contract : (void) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : modes other than 0 and 1 remain active forever in this routine
 * evidence : pause visual/options state machines keep waiting while this returns nonzero,
 *            then consume result 1/2 on the first subsequent zero return
 *
 * ## COMPLETION IS OBSERVED ONE POLL AFTER THE INPUT EDGE
 *
 * Ready state 1 returns zero immediately. While armed, the function always returns one —
 * including the call that records an accept/cancel result and changes ready back to 1. The
 * next poll returns zero, which is when callers read the result. This is not a conventional
 * boolean "completed now" predicate.
 *
 * ## MODE ZERO AND MODE ONE CLOSE AROUND SOUND IN DIFFERENT ORDERS
 *
 * Mode zero snapshots the pad word once, gives accept priority if both masks are present,
 * closes the gate, then plays sound 4. Mode one records result 1, plays sound 0x12 while the
 * gate is still armed, and only then restores ready state 1. The no-op frame callback before
 * either mode is also deliberate original behavior.
 */
int uiPollPauseMenuReturnGate_Metropolis(void)
{
    unsigned int pressed;
    int mode;

    if (g_pauseMenuReturnGateReady_Metropolis == 1) {
        return 0;
    }

    frameNoopCallback_Metropolis();
    mode = g_pauseMenuReturnMode_Metropolis;
    if (mode == 0) {
        pressed = *(unsigned int *)(g_pauseMenuInputContext_Metropolis + PAD_PRESSED_MASK);
        if ((pressed & g_pauseMenuReturnAcceptMask_Metropolis) != 0) {
            g_pauseMenuReturnGateReady_Metropolis = 1;
            g_pauseMenuReturnResult_Metropolis = 1;
            soundPlayGlobalDefinition_Metropolis(4, 0, 0);
        } else if ((pressed & g_pauseMenuReturnCancelMask_Metropolis) != 0) {
            g_pauseMenuReturnGateReady_Metropolis = 1;
            g_pauseMenuReturnResult_Metropolis = 2;
            soundPlayGlobalDefinition_Metropolis(4, 0, 0);
        }
    } else if (mode == 1) {
        pressed = *(unsigned int *)(g_pauseMenuInputContext_Metropolis + PAD_PRESSED_MASK);
        if ((pressed & g_pauseMenuReturnAcceptMask_Metropolis) != 0) {
            g_pauseMenuReturnResult_Metropolis = mode;
            soundPlayGlobalDefinition_Metropolis(0x12, 0, 0);
            g_pauseMenuReturnGateReady_Metropolis = mode;
        }
    }
    return 1;
}

/* uiResetPauseMenuReturnGate_Metropolis  4 instructions
 * proposed : uiResetPauseMenuReturnGate  == uiResetPauseMenuReturnGate_Metropolis 0x4ac228
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * evidence : menu exit/timeout callers use it to clear the result and restore the ready
 *            value required by the arm routine
 */
void uiResetPauseMenuReturnGate_Metropolis(void)
{
    g_pauseMenuReturnResult_Metropolis = 0;
    g_pauseMenuReturnGateReady_Metropolis = 1;
}

/* uiHasPendingPauseControlsReturn_Metropolis  2 instructions
 * proposed : uiHasPendingPauseControlsReturn  == uiHasPendingPauseControlsReturn_Metropolis 0x4adb00
 * contract : (void) -> unsigned char
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : no setter for 0x243df4 is present in the named Task 17 inventory
 * evidence : three pause-menu update consumers test the raw byte, clear it, reset their
 *            handle, and queue the pause-controls return handle
 *
 * The return is the raw byte, not a normalized boolean.
 */
unsigned char uiHasPendingPauseControlsReturn_Metropolis(void)
{
    return g_pendingPauseControlsReturn_Metropolis;
}

/* uiClearPendingPauseControlsReturn_Metropolis  2 instructions
 * proposed : uiClearPendingPauseControlsReturn  == uiClearPendingPauseControlsReturn_Metropolis 0x4adb08
 * contract : (void) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the producer of the byte remains unresolved
 * evidence : each nonzero consumer calls this before resetting and re-queueing its return
 *            handle, making the byte a consumed pending-return latch
 */
void uiClearPendingPauseControlsReturn_Metropolis(void)
{
    g_pendingPauseControlsReturn_Metropolis = 0;
}
