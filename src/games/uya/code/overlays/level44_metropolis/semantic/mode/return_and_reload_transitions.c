/* Overlay return/callback transitions and gameplay reload requests (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef void (*ModeOverlayCallback)(void);

extern unsigned int g_modeOverlayPromptFlags_Metropolis;                /* 0x24057c */
extern int g_modeOverlayState_Metropolis;                               /* 0x240578 */
extern ModeOverlayCallback g_modeOverlayPromptCallback_Metropolis;      /* 0x2431f4 */
extern ModeOverlayCallback g_modeOverlayStateCallback_Metropolis;       /* 0x2431f0 */
extern ModeOverlayCallback g_modeOverlayResolveCallback_Metropolis;     /* 0x2431ec */
extern int g_modeOverlayCallbackType_Metropolis;                        /* 0x1a46bc */
extern int g_modeOverlayCallbackResult_Metropolis;                      /* 0x1a46c4 */
extern int g_modeOverlayCallbackGuard_Metropolis;                       /* 0x1a46cc */
extern int g_modeOverlayReloadRequested_Metropolis;                     /* 0x1a46dc */
extern int g_modeOverlayDirtyPromptState_Metropolis;                    /* 0x1a46a8 */
extern short g_modeOverlayResolvedValue_Metropolis;                     /* 0x1a4578 */
extern int g_modeOverlayQueuedResolvedValue_Metropolis;                 /* 0x2431f8 */
extern int g_modeOverlayContextType_Metropolis;                         /* 0x1a4568 */
extern int g_modeReloadBackendRequested_Metropolis;                     /* 0x1fc4e8 */
extern int g_modeReloadOverlayRequested_Metropolis;                     /* 0x2405e8 */
extern int g_modeMainState_Metropolis;                                  /* 0x25b740 */
extern int g_modeCurrentLevelId_Metropolis;                             /* 0x24145c */
extern short g_modeNetworkSystemsAllowedCache_Metropolis;               /* 0x249a58 */
extern int vaModeIsPendingChange_Metropolis(int mode);
extern void func_0x00193f40(int value);
extern void trackPrimeQuickFadeScalars_Metropolis(void);
extern void func_0x00193680(void);
extern void padResetButtonHistory_Metropolis(void *pad);
extern void levelRequestBlockingReload_Metropolis(int reload, int blocking);
extern void modeOverlayClearAcceptCancelFlags_Metropolis(void);
extern int mobyHasFunctionMapForOClass_Metropolis(int oclass);

/* modeOverlayReturnToGameplayIfReady  9 instructions
 * contract : () -> void; enters overlay state four unless prompt flag 0x40 blocks the return
 * confidence: high -- flag test and state store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayReturnToGameplayIfReady_Metropolis(void)
{
    if ((g_modeOverlayPromptFlags_Metropolis & 0x40) == 0)
        g_modeOverlayState_Metropolis = 4;
}

/* modeRequestGameplayReload  14 instructions
 * contract : () -> void; raises three reload latches and requests a blocking reload with arguments (1,1)
 * confidence: high -- all addresses, values, and call arguments are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeRequestGameplayReload_Metropolis(void)
{
    g_modeOverlayReloadRequested_Metropolis = 1;
    g_modeReloadBackendRequested_Metropolis = 1;
    g_modeReloadOverlayRequested_Metropolis = 1;
    levelRequestBlockingReload_Metropolis(1, 1);
}

/* modeOverlayReturnToGameplayAfterPrompt  17 instructions
 * contract : () -> void; invokes/clears the prompt callback, then conditionally enters state four
 * confidence: high -- callback slot, clear-after-call order, flag gate, and state are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayReturnToGameplayAfterPrompt_Metropolis(void)
{
    if (g_modeOverlayPromptCallback_Metropolis != 0) {
        g_modeOverlayPromptCallback_Metropolis();
        g_modeOverlayPromptCallback_Metropolis = 0;
    }
    if ((g_modeOverlayPromptFlags_Metropolis & 0x40) == 0)
        g_modeOverlayState_Metropolis = 4;
}

/* modeOverlayReturnToGameplayAfterCallback  17 instructions
 * contract : () -> void; invokes/clears the state callback, then conditionally enters state four
 * confidence: high -- callback slot differs from the prompt variant; remaining flow is identical
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayReturnToGameplayAfterCallback_Metropolis(void)
{
    if (g_modeOverlayStateCallback_Metropolis != 0) {
        g_modeOverlayStateCallback_Metropolis();
        g_modeOverlayStateCallback_Metropolis = 0;
    }
    if ((g_modeOverlayPromptFlags_Metropolis & 0x40) == 0)
        g_modeOverlayState_Metropolis = 4;
}

/* modeOverlayExitToGameplay  19 instructions
 * contract : () -> void; primes audio fades only when mode three is not pending, always resets pad history, and clears main state
 * confidence: high -- pending-mode argument, three-call guarded sequence, unconditional reset, and final store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayExitToGameplay_Metropolis(void)
{
    if (!vaModeIsPendingChange_Metropolis(3)) {
        func_0x00193f40(0x4D);
        trackPrimeQuickFadeScalars_Metropolis();
        func_0x00193680();
    }
    padResetButtonHistory_Metropolis(0);
    g_modeMainState_Metropolis = 0;
}

/* modeOverlayEnterState1AfterCallback  19 instructions
 * contract : () -> void; invokes/clears the state callback, conditionally raises reload, and enters overlay state one
 * confidence: high -- callback order, zero guard, reload latch, and unconditional state store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayEnterState1AfterCallback_Metropolis(void)
{
    if (g_modeOverlayStateCallback_Metropolis != 0) {
        g_modeOverlayStateCallback_Metropolis();
        g_modeOverlayStateCallback_Metropolis = 0;
    }
    if (g_modeOverlayCallbackGuard_Metropolis == 0)
        g_modeOverlayReloadRequested_Metropolis = 1;
    g_modeOverlayState_Metropolis = 1;
}

/* modeOverlayResolveQueuedReturn  24 instructions
 * contract : () -> void; resolves context type two through pop/force flags, otherwise enters state four
 * confidence: high -- context split, flag precedence, accept/cancel clear, and states 0x12/0x1d/4 are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayResolveQueuedReturn_Metropolis(void)
{
    int state;
    if (g_modeOverlayContextType_Metropolis == 2) {
        if ((g_modeOverlayPromptFlags_Metropolis & 0x20) != 0) {
            modeOverlayClearAcceptCancelFlags_Metropolis();
            state = 0x12;
        } else {
            if ((g_modeOverlayPromptFlags_Metropolis & 0x2000) == 0) return;
            state = 0x1D;
        }
    } else {
        state = 4;
    }
    g_modeOverlayState_Metropolis = state;
}

/* modeOverlayResolveCallbackState17  28 instructions
 * contract : () -> void; on callback type two with a negative result, invokes/clears its callback and publishes state 0x17
 * confidence: high -- paired gate, callback slot/order, dirty reset, value copy, and state are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void modeOverlayResolveCallbackState17_Metropolis(void)
{
    if (g_modeOverlayCallbackType_Metropolis == 2 &&
        g_modeOverlayCallbackResult_Metropolis < 0) {
        if (g_modeOverlayResolveCallback_Metropolis != 0) {
            g_modeOverlayResolveCallback_Metropolis();
            g_modeOverlayResolveCallback_Metropolis = 0;
        }
        g_modeOverlayDirtyPromptState_Metropolis = 0;
        g_modeOverlayResolvedValue_Metropolis = g_modeOverlayQueuedResolvedValue_Metropolis;
        g_modeOverlayState_Metropolis = 0x17;
    }
}

/* modeAllowsNetworkedGameplaySystems  25 instructions
 * contract : () -> bool; lazily caches whether the current level supports networked gameplay systems
 * confidence: high -- tri-state cache, level exceptions, oclass probe, and normalized result are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the cache is never invalidated here when the level changes
 */
int modeAllowsNetworkedGameplaySystems_Metropolis(void)
{
    short allowed = g_modeNetworkSystemsAllowedCache_Metropolis;
    if (allowed == 0) {
        if (g_modeCurrentLevelId_Metropolis != 0x1A0A &&
            g_modeCurrentLevelId_Metropolis != -1) {
            allowed = 1;
            if (g_modeCurrentLevelId_Metropolis != 0x27 &&
                mobyHasFunctionMapForOClass_Metropolis(0x106A) == 0)
                allowed = -1;
        } else {
            allowed = 1;
        }
        g_modeNetworkSystemsAllowedCache_Metropolis = allowed;
    }
    return g_modeNetworkSystemsAllowedCache_Metropolis == 1;
}
