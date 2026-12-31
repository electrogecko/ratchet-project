#include "metropolis_quadword.h"

typedef unsigned char u8;

typedef struct { // 0x1a8
    /* 0x000 */ int pad;
    /* 0x004 */ int *profile;
    /* 0x008 */ u8 gap[412];
    /* 0x1a4 */ short index;
} Connection;

typedef struct { // 0x255c
    /* 0x0000 */ u8 pad[9496];
    /* 0x2518 */ u8 visible;
    /* 0x2519 */ u8 timer;
    /* 0x251a */ u8 gap[26];
    /* 0x2534 */ int *input;
    /* 0x2538 */ u8 gap2[32];
    /* 0x2558 */ Connection *connection;
} Mission;

typedef struct { // 0x2e4
    /* 0x000 */ int pad[2];
    /* 0x008 */ int id;
    /* 0x00c */ u8 gap[348];
    /* 0x168 */ u8 active;
    /* 0x169 */ u8 gap2[7];
    /* 0x170 */ int ready;
    /* 0x174 */ u8 gap3[360];
    /* 0x2dc */ int state;
    /* 0x2e0 */ int time;
} Session;

extern int D_002412A8, D_0024057C, D_002481C4, D_002482A8, D_00242B84;
extern int D_002417C4, D_00242A94, D_00242B80;
extern u8 D_00242B2D, D_001A5995[];
extern int *D_002412A0, *D_002417C0;
extern Session D_001A5E50;
extern UyaQuadword D_002435F0;
extern int D_00235920[][36], D_00235B60[];

extern int vaModeRequestChange_Metropolis(int, int, int, int, int);
extern int modeOverlayHasPendingRequest_Metropolis(void);
extern int modeOverlayIsState3_Metropolis(void);
extern int modeNoPendingBlockingOverlay_Metropolis(void);
extern Mission *vaGetMissionDef_Metropolis(int);
extern void uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(int, int);
extern void uiTickPlayerRosterVisibilityState_Metropolis(int);
extern int vaFastDecTimeByte_Metropolis(u8 *);
extern void uiTryOpenPlayerPauseRootMenu_Metropolis(int);
extern void frameTickTimedEffectSlots_Metropolis(void);
extern int frameGetCatchupState_Metropolis(void);
extern void vaModeSetPendingChangeDelay_Metropolis(int);
extern void frameClearTransientRenderState_Metropolis(void);
extern void func_195AE8(void);
extern void memCopy_Metropolis(void *, void *, int);
extern void func_197618(int);
extern void func_196128(void);
extern void func_197628(void);
extern void mode8GameplayUpdateHookNoop_Metropolis(void);
extern void mobyRefreshReusableDynamicSlotCount_Metropolis(void);
extern void mobyDispatchBuiltActiveUpdateChain_Metropolis(void);
extern void soundUpdateAmbientEmitterRecords_Metropolis(void);
extern void vaFlushPendingGuberEvents_Metropolis(void);
extern void vaUpdateParts_Metropolis(void);
extern void cameraUpdateAllPlayersAndDefaultView_Metropolis(void);
extern void soundUpdateAllHandles_Metropolis(void);
extern void soundUpdateListenerAndBackend_Metropolis(void);
extern void UpdatePointLights_Metropolis(void);
extern void mobyUpdatePlayerPathDirectionGlobals_Metropolis(void);
extern void hudNotifyUpdateSlots_Metropolis(int);
extern void uiRunHudUpdateCallbacks_Metropolis(void);
extern void uiEngineBroadcastProviderFrameCallbacks_Metropolis(void);
extern void uiEngineUpdateSelectedGroupAndScanWidgets_Metropolis(int);
extern void uiMsgUpdatePopupState_Metropolis(void);
extern void frameUpdateGameplayCounters_Metropolis(void);

void modeUpdateGameplay_Metropolis(void)
{
    int i;
    UyaQuadword *scratch;

    if (!D_002412A8 && !D_00242B2D && (D_0024057C & 1)) {
        vaModeRequestChange_Metropolis(4, 1, 1, 0, 0);
        return;
    }
    if (modeOverlayHasPendingRequest_Metropolis() && !D_002412A8 && (D_0024057C & 0x600) &&
        !vaModeRequestChange_Metropolis(4, 1, 1, 0, 0))
        return;
    if (modeOverlayIsState3_Metropolis() && !D_002412A8 && modeOverlayHasPendingRequest_Metropolis() &&
        !vaModeRequestChange_Metropolis(4, 1, 1, 0, 0))
        return;
    if (modeNoPendingBlockingOverlay_Metropolis())
        return;

    for (i = 0; i < *D_002412A0; i++) {
        Mission *m = vaGetMissionDef_Metropolis(i);
        if (D_002481C4 >= 8 && (m->input[105] & 0x800) && !D_002412A8) {
            uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(i, 1);
            m->timer = 15;
        }
        uiTickPlayerRosterVisibilityState_Metropolis(i);
        if (m->visible && vaFastDecTimeByte_Metropolis(&m->timer) == 2)
            uiTryOpenPlayerPauseRootMenu_Metropolis(i);
    }

    frameTickTimedEffectSlots_Metropolis();
    if (D_002482A8 && !vaModeRequestChange_Metropolis(6, 1, 0, 0, 0)) {
        vaModeSetPendingChangeDelay_Metropolis(frameGetCatchupState_Metropolis() != 0);
        D_002482A8 = 0;
        return;
    }

    frameClearTransientRenderState_Metropolis();
    scratch = &D_002435F0;
    func_195AE8();
    if (D_001A5E50.time > 1500.f && !D_001A5E50.ready) {
        int kind = D_001A5E50.state;

        if (kind == 2)
            goto activate;
        if (kind > 2)
            goto reset;
        if (kind == 0)
            goto finish;
activate:
        /* Keep the two activation paths distinct. */
        __asm__ ("");
reset:
        {
            /* Save profiles before switching the session backing storage. */
            scratch = &D_002435F0;
            D_00242B84 = 1;
            D_001A5995[0] = 0;
            for (i = 0; i < *D_002412A0; i++) {
                Mission *m = vaGetMissionDef_Metropolis(i);
                if (m && m->connection && m->connection->profile)
                    memCopy_Metropolis(D_00235920[i], m->connection->profile, 144);
            }

            memCopy_Metropolis(D_00235B60, D_002417C0, 420);
            D_002417C0 = D_00235B60;
            func_197618(D_001A5E50.id);
            func_196128();
            func_197628();

            /* Reattach every connected slot, including empty profiles. */
            D_001A5E50.active = 1;
            D_001A5E50.ready = 1;
            for (i = 0; i < *D_002412A0; i++) {
                Mission *m = vaGetMissionDef_Metropolis(i);
                if (m && m->connection) {
                    m->connection->profile = D_00235920[i];
                    m->connection->index = 0;
                    D_002417C4--;
                }
            }
        }
    }

finish:
    mode8GameplayUpdateHookNoop_Metropolis();
    mobyRefreshReusableDynamicSlotCount_Metropolis();
    mobyDispatchBuiltActiveUpdateChain_Metropolis();
    soundUpdateAmbientEmitterRecords_Metropolis();
    vaFlushPendingGuberEvents_Metropolis();
    vaUpdateParts_Metropolis();
    clearQuadword(scratch);

    if (*D_002412A0 == 1)
        cameraUpdateAllPlayersAndDefaultView_Metropolis();
    if (D_00242A94) {
        if (D_00242B80)
            soundUpdateAllHandles_Metropolis();
    } else
        soundUpdateListenerAndBackend_Metropolis();

    UpdatePointLights_Metropolis();
    mobyUpdatePlayerPathDirectionGlobals_Metropolis();
    if (D_00242B80) {
        hudNotifyUpdateSlots_Metropolis(1);
        uiRunHudUpdateCallbacks_Metropolis();
        uiEngineBroadcastProviderFrameCallbacks_Metropolis();
        for (i = 0; i < *D_002412A0; i++)
            uiEngineUpdateSelectedGroupAndScanWidgets_Metropolis(i);
        if (*D_002412A0 >= 2)
            uiEngineUpdateSelectedGroupAndScanWidgets_Metropolis(4);
    }

    uiMsgUpdatePopupState_Metropolis();
    frameUpdateGameplayCounters_Metropolis();
}
