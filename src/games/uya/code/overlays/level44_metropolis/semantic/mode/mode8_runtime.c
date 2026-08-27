/* Mode-eight initialization, tracking, update, render, and teardown (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_mode8HoloshieldPlayerSlots_Metropolis[8][4];
extern unsigned char *g_mode8Players_Metropolis[8];
extern unsigned char *g_mode8TrackedMobies_Metropolis[16];              /* 0x249208 */
extern unsigned char *g_mode8EffectMoby_Metropolis;                     /* 0x2491f8 */
extern int g_mode8State0_Metropolis;                                    /* 0x249200 */
extern int g_mode8State1_Metropolis;                                    /* 0x249204 */
extern unsigned char g_mode8CameraEnabled_Metropolis;                   /* 0x2491cd */
extern unsigned short g_mode8RenderVariant_Metropolis;                  /* 0x2491ce */
extern unsigned int g_renderClearColor_Metropolis;                      /* 0x248044 */
extern unsigned char *g_particlePool_Metropolis;                        /* 0x248808 */
extern int g_particlePoolLastIndex_Metropolis;                          /* 0x248810 */
extern unsigned char *g_mobyDynamicBegin_Metropolis;
extern unsigned char *g_mobyDynamicEnd_Metropolis;
extern Moby *g_mobyActiveUpdateChainHead_Metropolis;
extern Moby g_mobyActiveUpdateChainSentinel_Metropolis;
extern unsigned int g_modeCurrentGameplayMode_Metropolis;               /* 0x2412a8 */
extern unsigned int g_modeOverlayPromptFlags_Metropolis;                /* 0x24057c */
extern void *effectOClass03efCreate_Metropolis(float *scale, int arg);
extern void mode8RefreshTrackedMobies_Metropolis(void);
extern void vaDeletePart_Metropolis(void *part);
extern void renderQueueBlendStatePreset_Metropolis(int preset);
extern void vaDrawScreenOverlay_Metropolis(int r, int g, int b, int a);
extern void renderFrameViewPass_Metropolis(int view);
extern int vaModeRequestChange_Metropolis(
    int mode, int push, int argA, int argB, unsigned char *ackFlag);
extern int modeNoPendingBlockingOverlay_Metropolis(void);
extern void renderSetScreenClearRgb_Metropolis(int r, int g, int b);
extern void frameClearTransientRenderState_Metropolis(void);
extern void soundUpdateListenerAndBackend_Metropolis(void);
extern void *mobyBuildActiveUpdateChainVu_Metropolis(void *sentinel);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *moby);
extern void mobyAnimTickMain_Metropolis(Moby *moby);
extern void cameraUpdateAllPlayersAndDefaultView_Metropolis(void);
extern void mode8PartUpdateHookNoop_Metropolis(void);
extern void vaPartType58UpdateAlphaScaleFall_Metropolis(void *part);
extern void frameUpdateGameplayCounters_Metropolis(void);

/* mode8ClearTeamMobyTargets  20 instructions
 * contract : () -> void; clears target field +0x98 on all nonnull entries in the eight-by-four team table
 * confidence: high -- dimensions, traversal order, null gate, and field are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode8ClearTeamMobyTargets_Metropolis(void)
{
    int team, slot;
    for (team = 0; team < 8; ++team)
        for (slot = 0; slot < 4; ++slot)
            if (g_mode8HoloshieldPlayerSlots_Metropolis[team][slot] != 0)
                *(int *)(g_mode8HoloshieldPlayerSlots_Metropolis[team][slot] + 0x98) = 0;
}

/* mode8RestoreTeamMobyTargets  32 instructions
 * contract : (team) -> void; for player slots absent or on another team, restores each moby's target from pVar+0x10
 * confidence: high -- eight players, team field +0x2548, four targets, pVar field, and target field are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : nonnull mobies are assumed to have nonnull pVar pointers
 */
void mode8RestoreTeamMobyTargets_Metropolis(int team)
{
    int player, slot;
    for (player = 0; player < 8; ++player) {
        unsigned char *p = g_mode8Players_Metropolis[player];
        if (p == 0 || *(int *)(p + 0x2548) != team) {
            for (slot = 0; slot < 4; ++slot) {
                int moby = g_mode8HoloshieldPlayerSlots_Metropolis[player][slot];
                if (moby != 0)
                    *(int *)(moby + 0x98) = *(int *)(*(int *)(moby + 0x24) + 0x10);
            }
        }
    }
}

/* mode8Exit  31 instructions
 * contract : () -> void; deletes active particle records whose packed low/type bits equal 0xff
 * confidence: high -- inclusive last-index loop, 0x40 stride, 0x80ff mask, and delete call are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode8Exit_Metropolis(void)
{
    int i;
    for (i = 0; i <= g_particlePoolLastIndex_Metropolis; ++i) {
        unsigned char *part = g_particlePool_Metropolis + i * 0x40;
        if ((*(unsigned long long *)part & 0x80FF) == 0xFF)
            vaDeletePart_Metropolis(part);
    }
}

/* mode8InitState  76 instructions
 * contract : () -> void; clears fixed mode-eight pools, seeds one scale-five effect moby, and refreshes tracked oclass 0x135f mobies
 * confidence: high -- all spans/strides/values, create arguments, moby fields, globals, and final refresh are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * hand_reason: NO -- retail uses MMI `por` to zero the local qword before assigning its four floats
 * risks    : the effect-create result is dereferenced without a null check
 */
void mode8InitState_Metropolis(void)
{
    unsigned char *record;
    int i;
    float scale[4] = {5.0f, 5.0f, 5.0f, 1.0f};

    for (record = (unsigned char *)0x2BF080; record < (unsigned char *)0x2C0480;
         record += 0x50) {
        record[1] = 0;
        *(int *)(record + 0x40) = 0;
    }
    for (i = 0; i < 32; ++i) *(int *)(0x2C0674 - i * 0x10) = 0;
    for (i = 0; i < 128; ++i) *(int *)(0x2C1B9C - i * 0x20) = 0;
    for (i = 0; i < 64; ++i) *(int *)(0x2C0B8C - i * 4) = -1;
    *(int *)0x2C0B90 = 0;
    *(int *)0x2C0A80 = 0;
    g_mode8EffectMoby_Metropolis = (unsigned char *)effectOClass03efCreate_Metropolis(scale, 0);
    *(int *)(g_mode8EffectMoby_Metropolis + 0x98) = 0;
    *(unsigned short *)(g_mode8EffectMoby_Metropolis + 0x34) |= 2;
    g_mode8State0_Metropolis = 0;
    g_mode8State1_Metropolis = 0;
    mode8RefreshTrackedMobies_Metropolis();
}

/* mode8RefreshTrackedMobies  46 instructions
 * contract : () -> void; records up to sixteen dynamic mobies of oclass 0x135f and zero-fills the remainder
 * confidence: high -- inclusive begin/end behavior, 0x100 stride, oclass offset, cap, and zero fill are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode8RefreshTrackedMobies_Metropolis(void)
{
    int count = 0;
    unsigned char *moby;
    for (moby = g_mobyDynamicBegin_Metropolis;
         moby <= g_mobyDynamicEnd_Metropolis && count < 16; moby += 0x100) {
        if (*(short *)(moby + 0xAA) == 0x135F)
            g_mode8TrackedMobies_Metropolis[count++] = moby;
    }
    while (count < 16) g_mode8TrackedMobies_Metropolis[count++] = 0;
}

/* mode8RenderFrame  23 instructions
 * contract : () -> void; queues black alpha-0x80 overlay, selects clear word by variant, and renders view zero
 * confidence: high -- call order/arguments, halfword test, constants, and view are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode8RenderFrame_Metropolis(void)
{
    renderQueueBlendStatePreset_Metropolis(0);
    vaDrawScreenOverlay_Metropolis(0, 0, 0, 0x80);
    g_renderClearColor_Metropolis = g_mode8RenderVariant_Metropolis == 0 ? 0x70 : 0x100FF;
    renderFrameViewPass_Metropolis(0);
}

/* mode8Update  124 instructions
 * contract : () -> void; conditionally runs a restricted moby/particle gameplay update for mode eight
 * confidence: high -- request short-circuit, blocking gate, oclass dispatch, transform rules, camera byte, particles, and final counters are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : active-chain construction is an architectural VU/COP2 helper and update pointers are trusted
 */
void mode8Update_Metropolis(void)
{
    Moby *moby;
    int i;
    renderSetScreenClearRgb_Metropolis(0, 0, 0);
    if (!((g_modeCurrentGameplayMode_Metropolis == 0 &&
           (g_modeOverlayPromptFlags_Metropolis & 1) != 0 &&
           vaModeRequestChange_Metropolis(4, 1, 1, 0, 0) == 0) ||
          modeNoPendingBlockingOverlay_Metropolis())) {
        frameClearTransientRenderState_Metropolis();
        soundUpdateListenerAndBackend_Metropolis();
        g_mobyActiveUpdateChainHead_Metropolis = (Moby *)
            mobyBuildActiveUpdateChainVu_Metropolis(&g_mobyActiveUpdateChainSentinel_Metropolis);
        for (moby = g_mobyActiveUpdateChainHead_Metropolis; moby != 0; moby = moby->pChain) {
            if ((signed char)moby->state < 0) continue;
            if (moby->oClass == 0xDC1) {
                ((void (*)(Moby *))moby->pUpdate)(moby);
                if ((moby->modeBits & 4) == 0)
                    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
            } else if (moby->oClass == 0xCB2 || moby->oClass == 0xB02 ||
                       moby->oClass == 0x259 || moby->oClass == 0xA5C ||
                       moby->oClass == 0x1192) {
                mobyAnimTickMain_Metropolis(moby);
                mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
            }
        }
        if (g_mode8CameraEnabled_Metropolis)
            cameraUpdateAllPlayersAndDefaultView_Metropolis();
        mode8PartUpdateHookNoop_Metropolis();
        for (i = 0; i <= g_particlePoolLastIndex_Metropolis; ++i) {
            unsigned char *part = g_particlePool_Metropolis + i * 0x40;
            if ((*(unsigned long long *)part & 0x80FF) == 0xFF)
                vaPartType58UpdateAlphaScaleFall_Metropolis(part);
        }
        frameUpdateGameplayCounters_Metropolis();
    }
}
