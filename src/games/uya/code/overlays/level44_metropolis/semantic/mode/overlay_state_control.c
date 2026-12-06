/* Overlay entry, dispatch, return, and frozen-frame control (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef void (*ModeOverlayCallback)(void);
typedef void (*ModeOverlayStateHandler)(void);
typedef void (*ModeOverlayControllerUpdate)(void *controller);

extern int g_renderDisplayPacketMode_Metropolis;                         /* 0x241520 */
extern int g_modeCurrentGameplayMode_Metropolis;                        /* 0x2412a8 */
extern int g_modeOverlayEnteredState_Metropolis;                        /* 0x242a1c */
extern float g_modeOverlayYawScale_Metropolis;                          /* 0x242a3c */
extern unsigned int g_modeOverlayPromptFlags_Metropolis;                /* 0x24057c */
extern int g_modeOverlayState_Metropolis;                               /* 0x240578 */
extern int g_modeOverlayQueuedReturnMode_Metropolis;                    /* 0x2431e0 */
extern ModeOverlayCallback g_modeOverlayPromptCallback_Metropolis;      /* 0x2431f4 */
extern int g_modeOverlayReloadRequested_Metropolis;                     /* 0x1a46dc */
extern int g_modeOverlayContextType_Metropolis;                         /* 0x1a4568 */
extern int g_modeOverlayPromptResult_Metropolis;                        /* 0x1a4570 */
extern short g_modeOverlayResolvedValue_Metropolis;                     /* 0x1a4578 */
extern int g_modeOverlayReturnDelayBase_Metropolis;                     /* 0x1a456c */
extern int g_modeOverlayReturnDelayExtra_Metropolis;                    /* 0x1a4580 */
extern int g_modeOverlayAsyncBlocker_Metropolis;                        /* 0x1a4584 */
extern int g_modeOverlayCallbackType_Metropolis;                        /* 0x1a46bc */
extern int g_modeOverlayCallbackResult_Metropolis;                      /* 0x1a46c4 */
extern int g_modeOverlayCallbackGuard_Metropolis;                       /* 0x1a46cc */
extern int g_modeMainState_Metropolis;                                  /* 0x25b740 */
extern int g_modeOverlayEntryCollisionOverride_Metropolis;              /* 0x25b754 */
extern int g_modeOverlayFrameLatch_Metropolis;                          /* 0x25b758 */
extern int g_modeOverlayScratchA_Metropolis[4];                         /* 0x25b75c */
extern int g_modeOverlayScratchB_Metropolis[4];                         /* 0x25b76c */
extern unsigned short g_modeOverlayPromptRendered_Metropolis;           /* 0x25b77c */
extern unsigned short g_modeOverlaySuppressBackdrop_Metropolis;         /* 0x25b77e */
extern int g_modeOverlayState5Payload_Metropolis;                       /* 0x25b780 */
extern int g_modeOverlayCanRenderFullFrame_Metropolis;                  /* 0x25b788 */
extern unsigned char g_modeOverlayPendingRequest_Metropolis;            /* 0x2484f8 */
extern int g_modeOverlayFramesInState_Metropolis;                       /* 0x2484f4 */
extern float g_renderCameraBasis_Metropolis[16];                        /* 0x249fe0 */
extern ModeOverlayStateHandler g_modeOverlayStateDispatch_Metropolis[]; /* 0x3b6ab8 */
extern unsigned char *g_modeOverlayFreezeController_Metropolis;         /* 0x243ee8 */

extern void gfxWaitFrameDmaMask_Metropolis(int mask);
extern void renderSelectDisplayBackend_Metropolis(void);
extern int renderInitGsDisplayPackets_Metropolis(
    short screenW, short screenH, short bufferW, short bufferH,
    short originX, short originY);
extern void loadingImageInitAllPackets_Metropolis(void);
extern int vaModePeekStackedMode_Metropolis(void);
extern void func_0x00193f10(int value);
extern int modeOverlayIsState7_Metropolis(void);
extern void trackResetFadeScalars_Metropolis(int immediate);
extern int soundPlayGlobalDefinition_Metropolis(int definition, int flags, void *source);
extern void vecNormalizeToLengthWrapper_Metropolis(
    float length, float *out, const float *in);
extern void matrixBuildRotation3x3FromVector_Metropolis(
    const float *vector, float *out);
extern void matrixMultiply3x3_Metropolis(
    float *out, const float *left, const float *right);
extern int vaModeRequestChange_Metropolis(
    int mode, int push, int argA, int argB, unsigned char *ackFlag);
extern int modeNoPendingBlockingOverlay_Metropolis(void);
extern void renderSetScreenClearRgb_Metropolis(int r, int g, int b);
extern void frameClearTransientRenderState_Metropolis(void);
extern void soundUpdateListenerAndBackend_Metropolis(void);
extern void vaUpdateParts_Metropolis(void);
extern void mobyRefreshReusableDynamicSlotCount_Metropolis(void);
extern void frameUpdateGameplayCounters_Metropolis(void);
extern void uiMsgUpdatePopupState_Metropolis(void);

/* modeOverlayInitRenderPackets  29 instructions
 * contract : () -> void; drains frame DMA, selects the display backend, builds overlay display packets, and initializes loading packets
 * confidence: high -- call order, display-mode split, all six packet arguments, and constants are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## GHIDRA HID TWO ZERO ORIGIN ARGUMENTS
 *
 * The packet builder receives six integer lanes. `$t0/$t1` carry origin X/Y and are explicitly
 * zero on both branches; the only branch difference is buffer width 0x200 versus 0x280.
 */
void modeOverlayInitRenderPackets_Metropolis(void)
{
    gfxWaitFrameDmaMask_Metropolis(1);
    renderSelectDisplayBackend_Metropolis();
    renderInitGsDisplayPackets_Metropolis(
        0x200, 0x1A0,
        g_renderDisplayPacketMode_Metropolis == 0 ? 0x200 : 0x280,
        0x1C0, 0, 0);
    loadingImageInitAllPackets_Metropolis();
}

/* modeOverlayEnterState  76 instructions
 * contract : (state,collisionOverride) -> result; resets overlay-local state and optionally starts sound definition 0x12
 * confidence: high -- every field, duplicate stack peek, clear spans, audio gates, and return lane are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : state indexes are not validated here; the meaning of the two four-word scratch lanes remains unknown
 *
 * ## NON-SOUND ENTRIES RETURN THE STATE CONSTANT TEN
 *
 * The retail function seeds `$v0` with 10. State ten replaces it with the sound call's result;
 * every other state returns 10, even though that value is unrelated to the requested state.
 * The stacked-mode query is intentionally called twice when the first result is not three.
 */
int modeOverlayEnterState_Metropolis(int state, int collisionOverride)
{
    int stacked;
    int i;

    g_modeOverlayEnteredState_Metropolis = state;
    g_modeOverlayState5Payload_Metropolis =
        state == 5 ? g_modeOverlayReloadRequested_Metropolis : 0;
    g_modeOverlaySuppressBackdrop_Metropolis = (unsigned short)(state == 0xC);
    g_modeOverlayPromptRendered_Metropolis = 0;
    g_modeOverlayFrameLatch_Metropolis = 0;
    g_modeMainState_Metropolis = state;
    g_modeOverlayEntryCollisionOverride_Metropolis = collisionOverride;

    stacked = vaModePeekStackedMode_Metropolis();
    if (stacked == 3) {
        g_modeOverlayCanRenderFullFrame_Metropolis = 0;
    } else {
        stacked = vaModePeekStackedMode_Metropolis();
        g_modeOverlayCanRenderFullFrame_Metropolis = stacked == 0x12 ? 0 : 1;
    }

    if (g_modeCurrentGameplayMode_Metropolis != 3) {
        func_0x00193f10(0x4D);
        if (!modeOverlayIsState7_Metropolis() && state != 0xC)
            trackResetFadeScalars_Metropolis(0);
    }

    for (i = 0; i < 4; ++i) {
        g_modeOverlayScratchA_Metropolis[i] = 0;
        g_modeOverlayScratchB_Metropolis[i] = 0;
    }

    if (state == 10)
        return soundPlayGlobalDefinition_Metropolis(0x12, 0, 0);
    return 10;
}

/* modeOverlayApplyPlayerYawToViewMatrix  33 instructions
 * contract : (playerState) -> void; converts its leading yaw rate to a frame-scaled rotation and premultiplies the camera basis
 * confidence: high -- float lane, constants, global scale, helper argument order, and in-place matrix multiply are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : only the leading float of playerState is identified here
 */
void modeOverlayApplyPlayerYawToViewMatrix_Metropolis(const float *playerState)
{
    float rotationVector[4];
    float rotation[12];
    float radians = playerState[0] * g_modeOverlayYawScale_Metropolis *
                    0.017453292f * 0.016666668f;

    vecNormalizeToLengthWrapper_Metropolis(
        radians, rotationVector, g_renderCameraBasis_Metropolis);
    matrixBuildRotation3x3FromVector_Metropolis(rotationVector, rotation);
    matrixMultiply3x3_Metropolis(
        g_renderCameraBasis_Metropolis, rotation, g_renderCameraBasis_Metropolis);
}

/* modeOverlayDispatchCurrentState  67 instructions
 * contract : () -> void; applies forced-state flags, dispatches the current state, and maintains its frame counter
 * confidence: high -- request latch, flag precedence, table dispatch, and old-state comparison are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the state is used as an unchecked function-table index
 *
 * ## FORCE-STATE 0x100 WINS WHEN BOTH FORCE BITS ARE SET
 *
 * Bit 0x80 first selects state 0x18, then bit 0x100 selects state 0x16 from the reloaded flags.
 * Each consumed bit is cleared and flag 0x40 is raised. The frame counter is incremented before
 * being reset when dispatch (or either force bit) changed the state.
 */
void modeOverlayDispatchCurrentState_Metropolis(void)
{
    int oldState = g_modeOverlayState_Metropolis;

    if (g_modeOverlayReloadRequested_Metropolis != 0 ||
        (g_modeOverlayContextType_Metropolis == 2 &&
         g_modeOverlayPromptResult_Metropolis != 0) ||
        g_modeOverlayAsyncBlocker_Metropolis > 0)
        g_modeOverlayPendingRequest_Metropolis = 1;

    if ((g_modeOverlayPromptFlags_Metropolis & 0x80) != 0) {
        g_modeOverlayState_Metropolis = 0x18;
        g_modeOverlayPromptFlags_Metropolis =
            (g_modeOverlayPromptFlags_Metropolis & ~0x80u) | 0x40;
    }
    if ((g_modeOverlayPromptFlags_Metropolis & 0x100) != 0) {
        g_modeOverlayState_Metropolis = 0x16;
        g_modeOverlayPromptFlags_Metropolis =
            (g_modeOverlayPromptFlags_Metropolis & ~0x100u) | 0x40;
    }

    g_modeOverlayStateDispatch_Metropolis[g_modeOverlayState_Metropolis]();
    ++g_modeOverlayFramesInState_Metropolis;
    if (g_modeOverlayState_Metropolis != oldState)
        g_modeOverlayFramesInState_Metropolis = 0;
}

/* modeOverlayResolveReturnState  63 instructions
 * contract : () -> void; resolves a completed return request, publishes a queued value when armed, then invokes/clears its callback
 * confidence: high -- completion gates, signed halfword cases, timer threshold, flag mutation, callback order, and states are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : timer addition uses signed retail arithmetic; values below -2 deliberately preserve the current state
 *
 * ## THE QUEUED VALUE IS READ AS A HALFWORD BUT INVALIDATED AS A WORD
 *
 * For resolved value -1 with flag 0x1000, retail uses `lhu` at 0x2431e0, stores -1 back with
 * `sw`, and publishes the saved low halfword at 0x1a4578. A resolved value below -2 changes no
 * state but still consumes the callback. Value -2 waits until the two timers total 600.
 */
void modeOverlayResolveReturnState_Metropolis(void)
{
    int nextState;

    if (g_modeOverlayCallbackType_Metropolis != 2 ||
        g_modeOverlayCallbackResult_Metropolis >= 0)
        return;

    if (g_modeOverlayCallbackGuard_Metropolis != 0) {
        nextState = 0x18;
        g_modeOverlayPromptFlags_Metropolis |= 0x40;
    } else if (g_modeOverlayContextType_Metropolis != 2) {
        nextState = 4;
    } else if (g_modeOverlayResolvedValue_Metropolis == -2) {
        if (g_modeOverlayReturnDelayBase_Metropolis +
            g_modeOverlayReturnDelayExtra_Metropolis < 600) {
            nextState = 0x15;
        } else {
            nextState = 0x18;
            g_modeOverlayPromptFlags_Metropolis |= 0x40;
        }
    } else if (g_modeOverlayResolvedValue_Metropolis < -2) {
        nextState = g_modeOverlayState_Metropolis;
    } else {
        nextState = 0x12;
        if (g_modeOverlayResolvedValue_Metropolis == -1 &&
            (g_modeOverlayPromptFlags_Metropolis & 0x1000) != 0) {
            unsigned short queued =
                (unsigned short)g_modeOverlayQueuedReturnMode_Metropolis;
            g_modeOverlayQueuedReturnMode_Metropolis = -1;
            g_modeOverlayPromptFlags_Metropolis &= ~0x1000u;
            g_modeOverlayResolvedValue_Metropolis = (short)queued;
        }
    }

    g_modeOverlayState_Metropolis = nextState;
    if (g_modeOverlayPromptCallback_Metropolis != 0) {
        g_modeOverlayPromptCallback_Metropolis();
        g_modeOverlayPromptCallback_Metropolis = 0;
    }
}

/* modeUpdateOverlayFreeze  44 instructions
 * contract : () -> void; requests overlay mode when armed, otherwise advances the restricted frozen-frame systems
 * confidence: high -- exclusive request branch, blocking gate, call order, and controller self argument are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : controller and callback are dereferenced without null checks
 *
 * ## THE CONTROLLER CALLBACK HAS A HIDDEN SELF ARGUMENT
 *
 * Ghidra printed a no-argument indirect call, but assembly loads the controller in `$a0`, reads
 * its callback from +0x64, and leaves `$a0` intact for `jalr`. The request path also carries the
 * fifth null acknowledge pointer in `$t0` and skips every frozen-frame update unconditionally.
 */
void modeUpdateOverlayFreeze_Metropolis(void)
{
    unsigned char *controller;
    ModeOverlayControllerUpdate update;

    renderSetScreenClearRgb_Metropolis(0, 0, 0);
    if (g_modeCurrentGameplayMode_Metropolis == 0 &&
        (g_modeOverlayPromptFlags_Metropolis & 1) != 0) {
        vaModeRequestChange_Metropolis(4, 1, 1, 0, 0);
        return;
    }
    if (modeNoPendingBlockingOverlay_Metropolis())
        return;

    frameClearTransientRenderState_Metropolis();
    soundUpdateListenerAndBackend_Metropolis();
    vaUpdateParts_Metropolis();
    mobyRefreshReusableDynamicSlotCount_Metropolis();
    controller = g_modeOverlayFreezeController_Metropolis;
    update = *(ModeOverlayControllerUpdate *)(controller + 0x64);
    update(controller);
    frameUpdateGameplayCounters_Metropolis();
    uiMsgUpdatePopupState_Metropolis();
}
