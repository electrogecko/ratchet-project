/* Normal gameplay frame dispatcher and emergency session snapshot (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct ModeGameplayTransientQword {
    unsigned long long lo;
    unsigned long long hi;
} ModeGameplayTransientQword;

extern int g_modeCurrentGameplayMode_Metropolis;                        /* 0x2412a8 */
extern unsigned int g_modeOverlayPromptFlags_Metropolis;                /* 0x24057c */
extern unsigned char g_modeOverlayAlternateVariant_Metropolis;          /* 0x242b2d */
extern int *g_activePlayerCount;                                       /* 0x2412a0 */
extern int g_modeGameplayFramePhase_Metropolis;                         /* 0x2481c4 */
extern int g_mode6RequestPending_Metropolis;                            /* 0x2482a8 */
extern int g_modeSoundUpdateVariant_Metropolis;                         /* 0x242a94 */
extern int g_modeHudUpdatesEnabled_Metropolis;                          /* 0x242b80 */
extern int g_modeEmergencySnapshotActive_Metropolis;                    /* 0x242b84 */
extern ModeGameplayTransientQword g_modeGameplayTransientQword_Metropolis; /* 0x2435f0 */
extern int g_sessionSnapshotThresholdCounter_Metropolis;                /* 0x1a6130 */
extern int g_sessionSnapshotState_Metropolis;                           /* 0x1a612c */
extern unsigned char g_sessionStateEventGate;                           /* 0x1a5995 */
extern unsigned char g_sessionSnapshotReady_Metropolis;                 /* 0x1a5fb8 */
extern int g_networkClientMode;                                        /* 0x1a5fc0 */
extern void *g_networkSessionHandle_Metropolis;                         /* 0x1a5e58 */
extern unsigned char *g_matchConfig;                                   /* 0x2417c0 */
extern int g_matchConfigRefCount_Metropolis;                            /* 0x2417c4 */

extern int vaModeRequestChange_Metropolis(
    int mode, int push, int argA, int argB, unsigned char *ackFlag);
extern int modeOverlayHasPendingRequest_Metropolis(void);
extern int modeOverlayIsState3_Metropolis(void);
extern int modeNoPendingBlockingOverlay_Metropolis(void);
extern unsigned char *vaGetMissionDef_Metropolis(int playerIndex);
extern void uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(
    int playerIndex, int enabled);
extern void uiTickPlayerRosterVisibilityState_Metropolis(int playerIndex);
extern int vaFastDecTimeByte_Metropolis(unsigned char *timer);
extern void uiTryOpenPlayerPauseRootMenu_Metropolis(int playerIndex);
extern void frameTickTimedEffectSlots_Metropolis(void);
extern int frameGetCatchupState_Metropolis(void);
extern void vaModeSetPendingChangeDelay_Metropolis(unsigned int delayed);
extern void frameClearTransientRenderState_Metropolis(void);
extern void func_0x00195ae8(void);
extern void memCopy_Metropolis(void *dst, const void *src, int bytes);
extern void func_0x00197618(void *sessionHandle);
extern void func_0x00196128(void);
extern void func_0x00197628(void);
extern void mode8GameplayUpdateHookNoop_Metropolis(void);
extern void mobyRefreshReusableDynamicSlotCount_Metropolis(void);
extern void mobyDispatchBuiltActiveUpdateChain_Metropolis(void);
extern void soundUpdateAmbientEmitterRecords_Metropolis(void);
extern void vaFlushPendingGuberEvents_Metropolis(void);
extern void vaUpdateParts_Metropolis(void);
extern void cameraUpdateAllPlayersAndDefaultView_Metropolis(void);
extern void soundUpdateListenerAndBackend_Metropolis(void);
extern void soundUpdateAllHandles_Metropolis(void);
extern void materialOverrideUpdateActiveSlots_Metropolis(void);
extern void mobyUpdatePlayerPathDirectionGlobals_Metropolis(void);
extern void hudNotifyUpdateSlots_Metropolis(int enabled);
extern void uiRunHudUpdateCallbacks_Metropolis(void);
extern void uiEngineBroadcastProviderFrameCallbacks_Metropolis(void);
extern void uiEngineUpdateSelectedGroupAndScanWidgets_Metropolis(int playerIndex);
extern void uiMsgUpdatePopupState_Metropolis(void);
extern void frameUpdateGameplayCounters_Metropolis(void);

/* modeUpdateGameplay  312 instructions
 * contract : () -> void; gates and advances one normal gameplay frame, including player UI, world systems, audio, HUD, and counters
 * confidence: high -- request short-circuit order, five-lane calls, player fields, snapshot migration, qword clear, and subsystem ordering are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player/resource pointers in the first loop are trusted; the fixed snapshot buffers support only the externally bounded player count
 *
 * ## GHIDRA INVENTED A `tickArg` PARAMETER THAT RETAIL NEVER READS
 *
 * `$a0` is neither saved nor consumed on entry. The function has no arguments. Conversely, all
 * four mode-change call sites have a real fifth null acknowledge pointer in `$t0`, which Ghidra
 * omitted. Three separate request gates can therefore terminate the frame before any player work.
 *
 * ## THE EMERGENCY SNAPSHOT CONDITION CONTAINS A REDUNDANT THREE-WAY TEST
 *
 * Retail tests `state == 2 || state > 2 || state != 0`; the last arm subsumes the first two, but
 * the exact expression is retained. When it fires after counter 1500, each player's optional
 * 0x90-byte resource is copied to 0x235920, the 0x1a4-byte match config moves to 0x235b60, and
 * resource pointers are rebound to the fixed player slots.
 *
 * ## FOUR APPARENT WORD CLEARS ARE ONE QUADWORD STORE
 *
 * Ghidra displayed only words at 0x2435f0 and 0x2435f8. Retail executes `sq $zero,0($s3)`, clearing
 * all sixteen bytes 0x2435f0..0x2435ff in one operation.
 */
void modeUpdateGameplay_Metropolis(void)
{
    int i;

    if (g_modeCurrentGameplayMode_Metropolis == 0 &&
        g_modeOverlayAlternateVariant_Metropolis == 0 &&
        (g_modeOverlayPromptFlags_Metropolis & 1) != 0) {
        vaModeRequestChange_Metropolis(4, 1, 1, 0, 0);
        return;
    }

    if (modeOverlayHasPendingRequest_Metropolis() &&
        g_modeCurrentGameplayMode_Metropolis == 0 &&
        (g_modeOverlayPromptFlags_Metropolis & 0x600) != 0 &&
        vaModeRequestChange_Metropolis(4, 1, 1, 0, 0) == 0)
        return;
    if (modeOverlayIsState3_Metropolis() &&
        g_modeCurrentGameplayMode_Metropolis == 0 &&
        modeOverlayHasPendingRequest_Metropolis() &&
        vaModeRequestChange_Metropolis(4, 1, 1, 0, 0) == 0)
        return;
    if (modeNoPendingBlockingOverlay_Metropolis())
        return;

    for (i = 0; i < *g_activePlayerCount; ++i) {
        unsigned char *player = vaGetMissionDef_Metropolis(i);
        if (g_modeGameplayFramePhase_Metropolis >= 8 &&
            (*(unsigned int *)(*(unsigned char **)(player + 0x2534) + 0x1A4) & 0x800) != 0 &&
            g_modeCurrentGameplayMode_Metropolis == 0) {
            uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(i, 1);
            player[0x2519] = 0xF;
        }
        uiTickPlayerRosterVisibilityState_Metropolis(i);
        if (player[0x2518] != 0 &&
            vaFastDecTimeByte_Metropolis(player + 0x2519) == 2)
            uiTryOpenPlayerPauseRootMenu_Metropolis(i);
    }

    frameTickTimedEffectSlots_Metropolis();
    if (g_mode6RequestPending_Metropolis != 0 &&
        vaModeRequestChange_Metropolis(6, 1, 0, 0, 0) == 0) {
        vaModeSetPendingChangeDelay_Metropolis(
            frameGetCatchupState_Metropolis() != 0);
        g_mode6RequestPending_Metropolis = 0;
        return;
    }

    frameClearTransientRenderState_Metropolis();
    func_0x00195ae8();

    if ((float)g_sessionSnapshotThresholdCounter_Metropolis > 1500.0f &&
        g_networkClientMode == 0 &&
        (g_sessionSnapshotState_Metropolis == 2 ||
         g_sessionSnapshotState_Metropolis > 2 ||
         g_sessionSnapshotState_Metropolis != 0)) {
        unsigned char *snapshot = (unsigned char *)0x235920;

        g_modeEmergencySnapshotActive_Metropolis = 1;
        g_sessionStateEventGate = 0;
        for (i = 0; i < *g_activePlayerCount; ++i, snapshot += 0x90) {
            unsigned char *player = vaGetMissionDef_Metropolis(i);
            if (player != 0) {
                unsigned char *resource = *(unsigned char **)(player + 0x2558);
                if (resource != 0) {
                    void *source = *(void **)(resource + 4);
                    if (source != 0)
                        memCopy_Metropolis(snapshot, source, 0x90);
                }
            }
        }

        memCopy_Metropolis((void *)0x235B60, g_matchConfig, 0x1A4);
        g_matchConfig = (unsigned char *)0x235B60;
        func_0x00197618(g_networkSessionHandle_Metropolis);
        func_0x00196128();
        func_0x00197628();
        g_sessionSnapshotReady_Metropolis = 1;
        g_networkClientMode = 1;

        snapshot = (unsigned char *)0x235920;
        for (i = 0; i < *g_activePlayerCount; ++i, snapshot += 0x90) {
            unsigned char *player = vaGetMissionDef_Metropolis(i);
            if (player != 0) {
                unsigned char *resource = *(unsigned char **)(player + 0x2558);
                if (resource != 0) {
                    *(unsigned char **)(resource + 4) = snapshot;
                    --g_matchConfigRefCount_Metropolis;
                    *(unsigned short *)(resource + 0x1A4) = 0;
                }
            }
        }
    }

    mode8GameplayUpdateHookNoop_Metropolis();
    mobyRefreshReusableDynamicSlotCount_Metropolis();
    mobyDispatchBuiltActiveUpdateChain_Metropolis();
    soundUpdateAmbientEmitterRecords_Metropolis();
    vaFlushPendingGuberEvents_Metropolis();
    vaUpdateParts_Metropolis();
    g_modeGameplayTransientQword_Metropolis =
        (ModeGameplayTransientQword){0, 0};

    if (*g_activePlayerCount == 1)
        cameraUpdateAllPlayersAndDefaultView_Metropolis();
    if (g_modeSoundUpdateVariant_Metropolis == 0)
        soundUpdateListenerAndBackend_Metropolis();
    else if (g_modeHudUpdatesEnabled_Metropolis != 0)
        soundUpdateAllHandles_Metropolis();

    materialOverrideUpdateActiveSlots_Metropolis();
    mobyUpdatePlayerPathDirectionGlobals_Metropolis();
    if (g_modeHudUpdatesEnabled_Metropolis != 0) {
        hudNotifyUpdateSlots_Metropolis(1);
        uiRunHudUpdateCallbacks_Metropolis();
        uiEngineBroadcastProviderFrameCallbacks_Metropolis();
        for (i = 0; i < *g_activePlayerCount; ++i)
            uiEngineUpdateSelectedGroupAndScanWidgets_Metropolis(i);
        if (*g_activePlayerCount > 1)
            uiEngineUpdateSelectedGroupAndScanWidgets_Metropolis(4);
    }
    uiMsgUpdatePopupState_Metropolis();
    frameUpdateGameplayCounters_Metropolis();
}
