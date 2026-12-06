/* Metropolis overlay entry and blocking main-frame dispatcher.
 * Task 13 semantic reconstruction -- not linked.
 */
#include <stdint.h>

/* Runtime globals recovered from the retail absolute/GP-relative accesses. */
extern int g_entryLoadedLevelId;                 /* 0x24145c */
extern int g_entryInitialMode;                   /* 0x2415c0 */
extern int g_entryCurrentMode;                   /* 0x2412a8 */
extern int g_entryRequestedMode;                 /* 0x242a90 */
extern int g_entryPreviousMode;                  /* 0x242a8c */
extern int g_entryReloadRequested;               /* 0x242a74 */
extern int g_entrySplitScreenMode;               /* 0x242a94 */
extern int g_entryDisplayBackend;                /* 0x241520 */
extern int g_entryDisplayBackendCache;           /* 0x247e80 */
extern int g_entryDisplayCacheValid;             /* 0x247e84 */
extern int g_entryFrameCounter;                  /* 0x2481c4 */
extern float g_entryFrameFraction;               /* 0x2481c8 */
extern int g_entrySkipPresent;                   /* 0x2481d0 */
extern int g_entryCatchupState;                  /* 0x241bc0 */
extern int g_entryCatchupTicks;                  /* 0x241bc4 */
extern int g_entryGsFrame;                       /* GP-relative vaGSFrame */
extern int g_entryViewIndex;                     /* 0x241298 */
extern int g_entryViewPass;                      /* 0x24129c */
extern unsigned char g_entryMode3Flag;           /* 0x242b2e */
extern uint64_t g_entryTimerSampleTotal;          /* 0x240380 */
extern volatile uint32_t g_entryTimerSample;      /* 0x10000800 */
extern int g_entryVideoStandard;                 /* 0x1a5990 */
extern int g_entryRuntimePackageBusy;            /* 0x2481d0 alias */
extern int g_entryLastLevelId;                    /* 0x2481c0 */
extern unsigned char g_entrySavedModeByte;        /* 0x1a4854 */
extern unsigned char g_entryStartupFlags[];       /* 0x1fc4c0 */

/* Online/lobby state used only by mode 0x11. */
extern unsigned char *g_entrySession;             /* 0x2417c0 */
extern int *g_entryActivePlayerCount;              /* 0x2412a0 */
extern int g_entryPlayerSlots[8];
extern unsigned char g_entryPlayerJoinRecords[];  /* 0x22f550, stride 0xc70 */
extern int g_entrySessionClock;                    /* 0x1a5f78 */
extern int g_entryLocalPeerId;                     /* 0x1a5e58 */
extern int g_entrySpawnRepeatCount;                /* 0x1a5e5c */
extern int g_entryLobbyBypass;                     /* 0x1a5fc0 */
extern unsigned char g_entryLobbyWaitFlag;         /* 0x1a5fb8 */
extern unsigned char g_entryLobbyReadyLatched;     /* 0x241bc8 */
extern unsigned char g_entryCinematicTimerStarted; /* GP-relative GAME_ACTIVE */
extern unsigned char g_entryCinematicExitStarted; /* GP-relative */
extern int g_entryLobbyTimer;                      /* 0x241bcc */
extern unsigned int g_entrySpawnFlags;             /* 0x1a6624 */
extern int g_entrySpawnKind;                       /* 0x1a5e54 */
extern int g_entrySpawnContext;                    /* 0x1a5fbc */
extern unsigned int g_entrySpawnCookie;            /* 0x2407c0 */
extern unsigned char g_entryPlayerRuntime[];       /* 0x24a040, stride 0x460 */

/* The original entry calls UI/HUD routines, but those implementations remain
 * owned by the separate UI cluster. */
extern void levelClearRuntimeBss_Metropolis(void);
extern int modeAllowsNetworkedGameplaySystems_Metropolis(void);
extern void vaInitNetworkedGameplaySystems_Metropolis(void);
extern void vaEnterNetworkedGameplaySystems_Metropolis(void);
extern void vaShutdownNetworkedGameplaySystems_Metropolis(void);
extern void levelInitRuntimeSystems_Metropolis(void);
extern void levelLoadInstallRuntimePackage_Metropolis(int package, int flags);
extern void hudNotifyInitSlotsAndBuffers_Metropolis(void);
extern void uiInitHudMemoryMap_Metropolis(void);
extern void uiInitMenuEngine_Metropolis(void);
extern void playerSoundResetAllPatternQueues_Metropolis(void);
extern void renderStepBlackFadeFrames_Metropolis(int frames);
extern void levelEntryTickFrameCounter_Metropolis(void);
extern void vaPlayTrackFunc_Metropolis(int track, int bank, int flags);
extern void trackResetFadeScalars_Metropolis(int enabled);
extern void trackPrimeQuickFadeScalars_Metropolis(void);
extern void vaModeApplyPendingChange_Metropolis(void);
extern void levelRunBlockingReload_Metropolis(void);
extern void renderFlushClipVolumeQueue_Metropolis(void);
extern void gfxFlushFrameDmaBuffer_Metropolis(void);
extern void gfxSwapFrameDmaBuffer_Metropolis(void);
extern void renderQueueOverlayDrawEnvPacket_Metropolis(void);
extern void renderQueueClearAndDefaultGifState_Metropolis(int clear);
extern void renderQueueMainDrawEnvPacket_Metropolis(void);
extern void padUpdateAllControllers_Metropolis(void);
extern void modeUpdateGameplay_Metropolis(void);
extern void renderFullGameplayFramePass_Metropolis(void);
extern void renderMinimalGameplayFramePass_Metropolis(void);
extern void splitScreenRenderMultiplayerViews_Metropolis(void);
extern void mode8Update_Metropolis(void);
extern void mode8RenderFrame_Metropolis(void);
extern int vaModePeekStackedMode_Metropolis(void);
extern void uiDispatchModeChangePrompt_Metropolis(void);
extern void mode10UpdateNoop_Metropolis(void);
extern void mode11UpdateNoop_Metropolis(void);
extern void mode10Or11RenderTailNoop_Metropolis(void);
extern void soundUpdateListenerAndBackend_Metropolis(void);
extern void mode12UpdateNoop_Metropolis(void);
extern void modeUpdateOverlayFreeze_Metropolis(void);
extern void renderOverlayFreezeFramePass_Metropolis(void);
extern void modeUpdateLevelStream_Metropolis(void);
extern void modeUpdateLevelStreamFade_Metropolis(void);
extern void renderLevelStreamFadeFramePass_Metropolis(void);
extern void renderTickMenuFadePanel_Metropolis(void);
extern void modeOverlayUpdateStateMachine_Metropolis(void);
extern void renderConditionalFullFramePass_Metropolis(void);
extern void mode4PageCarouselUpdateThunk_Metropolis(void);
extern void mode4PageCarouselRenderThunk_Metropolis(void);
extern void vaModeTickPostChangeCooldown_Metropolis(void);
extern void playerSoundUpdateAllPatternOutputs_Metropolis(void);
extern void uiMenuUpdateTransitionState_Metropolis(void);
extern void modeOverlayDispatchCurrentState_Metropolis(void);
extern void modeUpdateTransitionPromptOverlay_Metropolis(void);
extern void gfxWaitFrameDmaMask_Metropolis(int mask);
extern void frameStepRenderNormalMode_Metropolis(void);
extern void frameStepRenderAltMode2_Metropolis(void);
extern void uiAdvanceFrameCounter_Metropolis(void);
extern void renderInitVu1ScratchDefaults_Metropolis(void);
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);
extern void renderSelectDisplayBackend_Metropolis(void);
extern void renderInitGsDisplayPackets_Metropolis(
    int width, int height, int bufferWidth, int bufferHeight,
    int flags0, int flags1);
extern void loadingImageInitAllPackets_Metropolis(void);
extern void uiShowPopupMessage_Metropolis(int message, int kind, int arg);
extern void uiRunHudUpdateCallbacks_Metropolis(void);
extern void frameUpdateGameplayCounters_Metropolis(void);
extern void cameraUpdateAllPlayersAndDefaultView_Metropolis(void);
extern int cameraCinematicExitTimerReady_Metropolis(int kind);
extern void cameraStartCinematicExitTimer_Metropolis(void);
extern void vaModeRequestChange_Metropolis(
    int mode, int transition, int arg2, int arg3, int arg4);
extern int vaFastDecTimeInt_Metropolis(int *timer);
extern void func_139E08(int arg);
extern void func_193680(void);
extern void func_194758(void);
extern void func_195AE8(void);
extern void func_1999B8(void *record);
extern void func_19C288(void);
extern void func_14AD08(
    unsigned int flags, int kind, int context, unsigned int cookie);

#define ENTRY_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define ENTRY_S16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define ENTRY_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))

static int entryTickOnlineLobbyMode(void)
{
    int peersReady = 0;
    int i;

    func_19C288();
    func_195AE8();

    if (g_entryLobbyBypass == 0 ||
        !cameraCinematicExitTimerReady_Metropolis(1)) {
        if (g_entryLobbyWaitFlag != 0 &&
            ENTRY_S16(g_entrySession, 0xF0) != 8) {
            int readyRemotePeers = 0;

            for (i = 0; i < 7; ++i) {
                short peerId = ENTRY_S16(g_entrySession, 0xE2 + i * 2);
                short peerState = ENTRY_S16(g_entrySession, 0xF2 + i * 2);

                if (peerId != (short)g_entryLocalPeerId &&
                    peerId != -1 && peerState == 8)
                    ++readyRemotePeers;
            }
            peersReady = readyRemotePeers ==
                ENTRY_I32(g_entrySession, 0x178) -
                *g_entryActivePlayerCount;
        }
    } else if (g_entryCinematicTimerStarted == 0) {
        cameraStartCinematicExitTimer_Metropolis();
        g_entryCinematicTimerStarted = 1;
    } else if (cameraCinematicExitTimerReady_Metropolis(0)) {
        g_entryLobbyTimer = 0x1518;
        vaModeRequestChange_Metropolis(0, 2, 0, 0, 0);
        return 1;
    }

    for (i = 0; i < 8; ++i) {
        unsigned char *record = g_entryPlayerJoinRecords + i * 0xC70;

        if (ENTRY_S16(record, 0) != 0 &&
            ENTRY_S16(record, 0x1A6) == 0 &&
            ENTRY_S16(record, 0x1A0) == 0)
            func_1999B8(record);
    }

    if (cameraCinematicExitTimerReady_Metropolis(1) &&
        ((g_entryLobbyWaitFlag == 0 &&
          g_entryLobbyReadyLatched == 0) || peersReady)) {
        int populatedPlayers = 0;

        for (i = 0; i < 8; ++i)
            populatedPlayers += g_entryPlayerSlots[i] != 0;

        if (populatedPlayers == ENTRY_I32(g_entrySession, 0x178)) {
            g_entryLobbyReadyLatched = 1;
            if (g_entryLobbyWaitFlag != 0) {
                ENTRY_I32(g_entrySession, 0x170) =
                    g_entrySessionClock + 0x226;
                for (i = 0; i < 8; ++i) {
                    if (ENTRY_S16(g_entrySession, 0xE0 + i * 2) ==
                        (short)g_entryLocalPeerId)
                        ENTRY_S16(g_entrySession, 0xF0 + i * 2) = 8;
                }
            }
            for (i = 0; i < g_entrySpawnRepeatCount; ++i) {
                if (g_entryLobbyBypass == 0) {
                    func_14AD08(g_entrySpawnFlags | 0x40u,
                                g_entrySpawnKind,
                                g_entrySpawnContext,
                                g_entrySpawnCookie);
                }
            }
        }
    }

    if (vaFastDecTimeInt_Metropolis(&g_entryLobbyTimer)) {
        ENTRY_S16(g_entrySession, 0xF0) = 8;
        ENTRY_I32(g_entrySession, 0x170) = g_entrySessionClock;
        g_entryLobbyTimer = 0x1518;
    }

    if (cameraCinematicExitTimerReady_Metropolis(1) &&
        ENTRY_S16(g_entrySession, 0xF0) == 8) {
        int deadline = ENTRY_I32(g_entrySession, 0x170);

        if (deadline <= g_entrySessionClock ||
            g_entrySessionClock + 600 < deadline) {
            if (g_entryCinematicExitStarted == 0) {
                cameraStartCinematicExitTimer_Metropolis();
                g_entryCinematicExitStarted = 1;
            } else if (cameraCinematicExitTimerReady_Metropolis(0)) {
                g_entryLobbyReadyLatched = 0;
                g_entryLobbyTimer = 0x1518;
                vaModeRequestChange_Metropolis(0, 2, 0, 0, 0);
                for (i = 0; i < *g_entryActivePlayerCount; ++i)
                    ENTRY_I32(g_entryPlayerRuntime, 0x458 + i * 0x460) = 2;
            }
        }
    }

    {
        int savedPlayerCount = *g_entryActivePlayerCount;

        *g_entryActivePlayerCount = 1;
        if (g_entryFrameCounter > 500)
            uiShowPopupMessage_Metropolis(0x1DB2, 2, 0);
        uiRunHudUpdateCallbacks_Metropolis();
        frameUpdateGameplayCounters_Metropolis();
        cameraUpdateAllPlayersAndDefaultView_Metropolis();
        renderFullGameplayFramePass_Metropolis();
        *g_entryActivePlayerCount = savedPlayerCount;
    }
    return 0;
}

/* entry  732 instructions  == levelMainFrameLoop_Metropolis 0x437208
 * contract : initialize the Metropolis overlay, own its blocking frame loop,
 *            dispatch every mode, and return only for a requested level reload
 * confidence: high
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 * risks    : the retail loop trusts session pointers, player counts, display
 *            state, timer registers, mode indexes, and all subsystem globals
 */
void entry(void)
{
    levelClearRuntimeBss_Metropolis();

    if (g_entryLoadedLevelId != 0x27) {
        if (modeAllowsNetworkedGameplaySystems_Metropolis())
            vaInitNetworkedGameplaySystems_Metropolis();
    }
    if (g_entryLoadedLevelId == 0x27) {
        g_entryRequestedMode = 0x0C;
        g_entryCurrentMode = 0;
        g_entryPreviousMode = 0;
        if (g_entryInitialMode != 4 && g_entryInitialMode != 6 &&
            g_entryInitialMode != 3 && g_entryInitialMode != 5 &&
            g_entryInitialMode != 9)
            g_entryInitialMode = 0;
    } else {
        g_entryRequestedMode = 0x11;
        g_entryCurrentMode = 0x11;
        g_entryPreviousMode = 0x11;
    }

    g_entryFrameCounter = 0;
    levelInitRuntimeSystems_Metropolis();
    levelLoadInstallRuntimePackage_Metropolis(1, 0);
    hudNotifyInitSlotsAndBuffers_Metropolis();
    uiInitHudMemoryMap_Metropolis();
    uiInitMenuEngine_Metropolis();
    playerSoundResetAllPatternQueues_Metropolis();

    if (*(short *)(g_entryStartupFlags + 0x2C) != 0) {
        renderStepBlackFadeFrames_Metropolis(10);
        *(short *)(g_entryStartupFlags + 0x2C) = 0;
    }
    levelEntryTickFrameCounter_Metropolis();
    *(short *)(g_entryStartupFlags + 0x2A) = 1;
    if (*(short *)(g_entryStartupFlags + 0x28) != 0)
        *(short *)(g_entryStartupFlags + 0x28) = 0;

    if (modeAllowsNetworkedGameplaySystems_Metropolis() &&
        g_entryLoadedLevelId != 0x27) {
        vaEnterNetworkedGameplaySystems_Metropolis();
        g_entryCurrentMode = 0x11;
    }
    renderStepBlackFadeFrames_Metropolis(4);
    g_entryGsFrame = 0;
    if (g_entryLoadedLevelId == 0x27)
        vaPlayTrackFunc_Metropolis(0, 0, 0x400);
    else
        vaPlayTrackFunc_Metropolis(4, 0x0D, 0x400);
    trackResetFadeScalars_Metropolis(0);
    func_194758();
    vaModeApplyPendingChange_Metropolis();
    trackPrimeQuickFadeScalars_Metropolis();

    for (;;) {
        int modeAtFrameStart = g_entryCurrentMode;

        if (g_entryReloadRequested != 0) {
            if (g_entryLastLevelId != g_entryLoadedLevelId)
                g_entrySavedModeByte = (unsigned char)g_entryLoadedLevelId;
            if (g_entryLoadedLevelId != 0x27 &&
                modeAllowsNetworkedGameplaySystems_Metropolis())
                vaShutdownNetworkedGameplaySystems_Metropolis();
            levelRunBlockingReload_Metropolis();
            return;
        }

        g_entryTimerSampleTotal += (uint64_t)g_entryTimerSample;
        g_entryTimerSample = 0;
        g_entrySkipPresent = 0;
        renderFlushClipVolumeQueue_Metropolis();
        gfxFlushFrameDmaBuffer_Metropolis();
        gfxSwapFrameDmaBuffer_Metropolis();
        renderQueueOverlayDrawEnvPacket_Metropolis();
        if (g_entryCurrentMode == 0 || g_entryCurrentMode == 2)
            renderQueueClearAndDefaultGifState_Metropolis(1);
        else
            renderQueueClearAndDefaultGifState_Metropolis(1);
        renderQueueMainDrawEnvPacket_Metropolis();
        func_193680();

        if (!g_entryDisplayCacheValid) {
            g_entryDisplayCacheValid = 1;
            g_entryDisplayBackendCache = g_entryDisplayBackend;
        }

        switch (g_entryCurrentMode) {
        case -1:
        case 0:
            if (g_entrySplitScreenMode == 0) {
                g_entryViewPass = 0;
                g_entryViewIndex = 0;
                padUpdateAllControllers_Metropolis();
                func_19C288();
                modeUpdateGameplay_Metropolis();
                func_19C288();
                if (g_entryCatchupState == 1) {
                    g_entryTimerSampleTotal += (uint64_t)g_entryTimerSample;
                    g_entryTimerSample = 0;
                    padUpdateAllControllers_Metropolis();
                    modeUpdateGameplay_Metropolis();
                    func_19C288();
                }
                renderFullGameplayFramePass_Metropolis();
                func_19C288();
            } else if (g_entrySplitScreenMode >= 0 &&
                       g_entrySplitScreenMode < 4) {
                splitScreenRenderMultiplayerViews_Metropolis();
            }
            break;
        case 1:
            modeUpdateLevelStream_Metropolis();
            break;
        case 2:
            padUpdateAllControllers_Metropolis();
            modeUpdateLevelStreamFade_Metropolis();
            renderLevelStreamFadeFramePass_Metropolis();
            renderTickMenuFadePanel_Metropolis();
            break;
        case 3:
        case 5:
        case 6:
        case 0x10:
            padUpdateAllControllers_Metropolis();
            break;
        case 4:
            if (vaModePeekStackedMode_Metropolis() == 0x0C ||
                vaModePeekStackedMode_Metropolis() == 0x12)
                func_195AE8();
            padUpdateAllControllers_Metropolis();
            modeOverlayUpdateStateMachine_Metropolis();
            renderConditionalFullFramePass_Metropolis();
            break;
        case 7:
            padUpdateAllControllers_Metropolis();
            modeUpdateOverlayFreeze_Metropolis();
            renderOverlayFreezeFramePass_Metropolis();
            break;
        case 8:
            padUpdateAllControllers_Metropolis();
            mode8Update_Metropolis();
            mode8RenderFrame_Metropolis();
            break;
        case 9:
            padUpdateAllControllers_Metropolis();
            mode4PageCarouselUpdateThunk_Metropolis();
            mode4PageCarouselRenderThunk_Metropolis();
            break;
        case 10:
            padUpdateAllControllers_Metropolis();
            mode10UpdateNoop_Metropolis();
            goto mode_10_or_11_tail;
        case 0x0B:
            padUpdateAllControllers_Metropolis();
            mode11UpdateNoop_Metropolis();
mode_10_or_11_tail:
            mode10Or11RenderTailNoop_Metropolis();
            soundUpdateListenerAndBackend_Metropolis();
            break;
        case 0x0C:
            padUpdateAllControllers_Metropolis();
            mode12UpdateNoop_Metropolis();
            if (!g_entryReloadRequested)
                mode10Or11RenderTailNoop_Metropolis();
            break;
        case 0x0E:
            padUpdateAllControllers_Metropolis();
            modeUpdateGameplay_Metropolis();
            renderMinimalGameplayFramePass_Metropolis();
            break;
        case 0x11:
            entryTickOnlineLobbyMode();
            break;
        case 0x12:
            if (vaModePeekStackedMode_Metropolis() == 0x0C)
                func_195AE8();
            uiDispatchModeChangePrompt_Metropolis();
            break;
        default:
            break;
        }

        ++g_entryFrameCounter;
        vaModeTickPostChangeCooldown_Metropolis();
        if (g_entryCurrentMode == 0)
            playerSoundUpdateAllPatternOutputs_Metropolis();
        uiMenuUpdateTransitionState_Metropolis();
        modeOverlayDispatchCurrentState_Metropolis();
        modeUpdateTransitionPromptOverlay_Metropolis();
        gfxWaitFrameDmaMask_Metropolis(1);

        g_entryFrameFraction = (float)g_entryTimerSample /
            (g_entryVideoStandard ? 11520.0f : 9600.0f);
        if (!g_entrySkipPresent) {
            if (g_entryCurrentMode == 0) {
                frameStepRenderNormalMode_Metropolis();
                uiAdvanceFrameCounter_Metropolis();
            } else if (g_entryCurrentMode == 2) {
                frameStepRenderAltMode2_Metropolis();
                uiAdvanceFrameCounter_Metropolis();
            } else {
                func_139E08(0);
                g_entryCatchupState = 0;
                ++g_entryGsFrame;
                g_entryCatchupTicks = 0;
                uiAdvanceFrameCounter_Metropolis();
            }
            if (g_entryCurrentMode != 3)
                g_entryMode3Flag = 0;
        }

        renderInitVu1ScratchDefaults_Metropolis();
        vaModeApplyPendingChange_Metropolis();
        if (g_entryCurrentMode != modeAtFrameStart)
            g_entryFrameCounter = 0;
        if (g_entrySkipPresent)
            gfxResetFrameDmaDoubleBuffer_Metropolis();

        if (g_entryDisplayBackendCache != g_entryDisplayBackend) {
            g_entryDisplayBackendCache = g_entryDisplayBackend;
            renderSelectDisplayBackend_Metropolis();
            if (g_entryDisplayBackend == 0) {
                renderInitGsDisplayPackets_Metropolis(
                    0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
            } else {
                renderInitGsDisplayPackets_Metropolis(
                    0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
            }
            loadingImageInitAllPackets_Metropolis();
        }
    }
}
