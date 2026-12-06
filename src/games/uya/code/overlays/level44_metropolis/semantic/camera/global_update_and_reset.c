/* Global camera update orchestration and four-player state reset
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void cameraUpdatePrimaryFadeScalar_Metropolis(int playerIndex); /* 0x43c138 */
extern void cameraUpdateSecondaryFadeScalar_Metropolis(int playerIndex); /* 0x43c228 */
extern void cameraUpdatePlayerViewportBounds_Metropolis(int playerIndex); /* 0x43bf00 */
extern void cameraUpdatePerPlayerViewSmoothing_Metropolis(
    int playerIndex, int force); /* 0x43bac0 */
extern void cameraSelectAndUpdateActiveContext_Metropolis(int playerIndex); /* 0x43a9d8 */
extern void cameraPrepareContextTransition_Metropolis(void *oldContext); /* 0x43ae88 */
extern void cameraUpdatePendingContextBlend_Metropolis(void *activeContext); /* 0x43b7e8 */
extern void matrixExtractEulerLikeRotation_Metropolis(
    const float *matrix, float *outEuler); /* 0x47a420 */
extern void cameraApplyPerViewImpulseOffset_Metropolis(
    int playerIndex, void *impulseState, int slot); /* 0x43b890 */
extern void cameraUpdateObstructionProbe_Metropolis(int playerIndex); /* 0x43bda0 */
extern void cameraUpdateScreenEffectBlend_Metropolis(void *cameraBlock); /* 0x43de20 */
extern void cameraUpdateProjectionScaleController_Metropolis(int playerIndex); /* 0x439db0 */
extern int vaFastDecTimeInt_Metropolis(int *timer); /* 0x451b78 */
extern void gfxUpdateTerrainLodDistances_Metropolis(int viewIndex); /* 0x4b8910 */
extern void cameraBuildViewMatrixForSlot_Metropolis(int playerIndex); /* 0x43c338 */

extern void cameraResetProjectionScaleController_Metropolis(int playerIndex); /* 0x439c38 */
extern void metropolisRecoveredDirectCall_00439670(int playerIndex); /* 0x439670 */
extern int cameraFindModeTableIndex_Metropolis(int mode); /* 0x43c750 */
extern void cameraResetPlayerToDefaultContext_Metropolis(
    int playerIndex, int force); /* 0x43c798 */

extern int *g_activeCameraCount;              /* pointer at 0x2412a0 */
extern unsigned char g_playerCameraBlocks[];  /* 0x24a040, stride 0x460 */
extern unsigned char *g_registeredViewContexts[16]; /* 0x247fc0 */
extern Vec4 g_playerCameraPositionSnapshots[];      /* 0x247f80 */
extern int g_splitScreenLast;                /* 0x242a94 */
extern int g_terrainLodDistanceCurrent;       /* 0x243338 */
extern int g_terrainLodDistanceRequested;     /* 0x243340 */

extern unsigned char g_cameraContextPools[]; /* 0x24b2d0, 0x2100/player */
extern unsigned char g_contextAvailability[]; /* 0x255c50, 0x30/player */
extern unsigned char *g_cameraModeTable;       /* pointer at 0x247ed0 */
extern int g_cameraModeCount;                  /* 0x247ed4 */
extern float g_playerDistanceScales[];         /* 0x242508 */
extern int g_cameraCallbackCounts[];           /* 0x247ec0 */

/* cameraUpdateAllPlayersAndDefaultView  173 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : descriptive names for render globals are inferred; all addresses/order are exact
 *
 * ## REGISTERED CONTEXT FIELD +0x98 IS BORROWED ACROSS THE WHOLE UPDATE
 *
 * Sixteen registered context pointers at 0x247fc0 are scanned first. Records whose byte `+0x20`
 * is 0xfe or 0xfd are removed from the table; every other nonnull record has word `+0x98` saved
 * on the stack and cleared. After all camera work, every pointer then present in the table gets
 * the corresponding stack word restored. Thus a slot repopulated during update can receive an
 * uninitialized saved word if that slot was initially null or removed.
 *
 * The player loop count is `*0x2412a0`, proving that global is the active camera/view count rather
 * than a timing class. Mode 49 temporarily clears an attached object's `+0x98`, then restores it
 * from `object->+0x24 -> +0x10`. Transition states one/two prepare from block `+0x54`; state three
 * ticks the pending blend. Other states directly publish the active context frame. The default
 * view is rebuilt when split-screen-last is zero, or when player zero's active mode is 33.
 */
void cameraUpdateAllPlayersAndDefaultView_Metropolis(void)
{
    unsigned int savedContextWords[16]; /* deliberately not initialized */
    int i;

    for (i = 0; i < 16; ++i) {
        unsigned char *registered = g_registeredViewContexts[i];
        if (registered != 0) {
            if (registered[0x20] == 0xFE || registered[0x20] == 0xFD) {
                g_registeredViewContexts[i] = 0;
            } else {
                savedContextWords[i] = *(unsigned int *)(registered + 0x98);
                *(unsigned int *)(registered + 0x98) = 0;
            }
        }
    }

    for (i = 0; i < *g_activeCameraCount; ++i) {
        unsigned char *block = g_playerCameraBlocks + i * 0x460;
        unsigned char *activeContext;
        int transition;

        if (*(int *)(block + 0x250) == 49 && *(unsigned char **)(block + 0x244) != 0)
            *(unsigned int *)(*(unsigned char **)(block + 0x244) + 0x98) = 0;

        ++*(int *)(block + 0x454);
        cameraUpdatePrimaryFadeScalar_Metropolis(i);
        cameraUpdateSecondaryFadeScalar_Metropolis(i);
        cameraUpdatePlayerViewportBounds_Metropolis(i);
        cameraUpdatePerPlayerViewSmoothing_Metropolis(i, 0);
        cameraSelectAndUpdateActiveContext_Metropolis(i);

        activeContext = *(unsigned char **)(block + 0x50);
        if (*(int *)(block + 0x458) > 0)
            *(short *)(block + 0x2A0) = 0;
        transition = *(short *)(block + 0x2A0);
        if (transition == 1 || transition == 2) {
            cameraPrepareContextTransition_Metropolis(*(void **)(block + 0x54));
            transition = *(short *)(block + 0x2A0);
        }

        if (transition == 3) {
            cameraUpdatePendingContextBlend_Metropolis(activeContext);
        } else {
            *(Vec4 *)(block + 0x00) = *(Vec4 *)(activeContext + 0x30);
            *(Vec4 *)(block + 0x380) = *(Vec4 *)(activeContext + 0x00);
            *(Vec4 *)(block + 0x390) = *(Vec4 *)(activeContext + 0x10);
            *(Vec4 *)(block + 0x3A0) = *(Vec4 *)(activeContext + 0x20);
        }

        matrixExtractEulerLikeRotation_Metropolis(
            (float *)(block + 0x380), (float *)(block + 0x10));
        cameraApplyPerViewImpulseOffset_Metropolis(i, block + 0x20, 0);
        cameraApplyPerViewImpulseOffset_Metropolis(i, block + 0x30, 1);
        cameraApplyPerViewImpulseOffset_Metropolis(i, block + 0x40, 2);
        cameraUpdateObstructionProbe_Metropolis(i);
        cameraUpdateScreenEffectBlend_Metropolis(block);
        cameraUpdateProjectionScaleController_Metropolis(i);
        *(Vec4 *)(block + 0x410) = (Vec4){0.0f, 0.0f, 0.0f, 0.0f};

        if (*(int *)(block + 0x250) == 49 && *(unsigned char **)(block + 0x244) != 0) {
            unsigned char *object = *(unsigned char **)(block + 0x244);
            *(unsigned int *)(object + 0x98) =
                *(unsigned int *)(*(unsigned char **)(object + 0x24) + 0x10);
        }

        g_playerCameraPositionSnapshots[i] = *(Vec4 *)(block + 0x00);
        vaFastDecTimeInt_Metropolis((int *)(block + 0x458));
    }

    if (g_splitScreenLast == 0 ||
        (*(unsigned char **)(g_playerCameraBlocks + 0x50) != 0 &&
         *(short *)(*(unsigned char **)(g_playerCameraBlocks + 0x50) + 0x86) == 33)) {
        g_terrainLodDistanceCurrent = g_terrainLodDistanceRequested;
        gfxUpdateTerrainLodDistances_Metropolis(0);
        cameraBuildViewMatrixForSlot_Metropolis(0);
    }

    for (i = 0; i < 16; ++i) {
        if (g_registeredViewContexts[i] != 0)
            *(unsigned int *)(g_registeredViewContexts[i] + 0x98) = savedContextWords[i];
    }
}

/* cameraResetGlobalState  172 instructions
 * contract : () -> void
 * confidence: high
 * matchable: NO -- mechanical retail classes: multiply-accumulate:madd; evidence: `madd` / `madd.s` / `adda.s` — NO
 * risks    : mode-owner fields are structural; the recovered 0x439670 callee remains unnamed
 *
 * ## RESET ALWAYS INITIALIZES FOUR PLAYERS AND TRUSTS MODE COUNT
 *
 * Retail clears all 16 registered context slots, then initializes exactly four player blocks,
 * independent of the active camera count. All 48 pool records first have availability cleared,
 * owner player written, and short `+0x8e` zeroed. It then walks the global mode-definition count
 * with no 48-record bound: each definition initializes the corresponding pool record and writes
 * that record back through the definition owner's `+0x04` pointer.
 *
 * Context sentinels `+0x80/+0x82` become -1, scalar `+0x78` becomes -1.0, and owner bytes
 * `+0x1c/+0x1f` seed `+0x7c/+0x74`. Default-context reset runs after the table walk. Projection,
 * transition, callback, impulse, obstruction, and frame-count state is then cleared again.
 */
void cameraResetGlobalState_Metropolis(void)
{
    int playerIndex;
    int i;

    for (i = 0; i < 16; ++i)
        g_registeredViewContexts[i] = 0;

    for (playerIndex = 0; playerIndex < 4; ++playerIndex) {
        unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
        unsigned char *pool = g_cameraContextPools + playerIndex * 0x2100;
        unsigned char *availability = g_contextAvailability + playerIndex * 0x30;
        Vec4 resetQuad = {0.0f, 0.0f, 1.0f, 1.0f};
        float seed = *(float *)(block + 0x1A8);

        *(int *)(block + 0x450) = 0;
        *(int *)(block + 0x454) = 0;
        cameraResetProjectionScaleController_Metropolis(playerIndex);
        *(void **)(block + 0x54) = 0;
        *(Vec4 *)(block + 0x410) = (Vec4){0.0f, 0.0f, 0.0f, 0.0f};
        *(short *)(block + 0x2A0) = 0;
        *(Vec4 *)(block + 0x80) = resetQuad;
        *(Vec4 *)(block + 0xB0) = (Vec4){0.0f, 0.0f, 0.0f, 0.0f};
        *(Vec4 *)(block + 0xA0) = resetQuad;
        *(Vec4 *)(block + 0xC0) = *(Vec4 *)(block + 0x190);
        *(Vec4 *)(block + 0x90) = resetQuad;
        *(int *)(block + 0x124) = 0;
        *(int *)(block + 0x144) = 0;
        *(int *)(block + 0x120) = 0;
        *(int *)(block + 0x12C) = 0;
        *(int *)(block + 0x148) = 0;
        g_playerDistanceScales[playerIndex] = 0.85f;
        *(float *)(block + 0x10C) = seed;
        *(float *)(block + 0x11C) = seed;
        *(float *)(block + 0x118) = seed;
        *(float *)(block + 0x114) = seed;
        *(float *)(block + 0x110) = seed;

        for (i = 0; i < 48; ++i) {
            unsigned char *context = pool + i * 0xB0;
            *(short *)(context + 0x8E) = 0;
            *(int *)(context + 0x94) = playerIndex;
            availability[i] = 0;
        }

        metropolisRecoveredDirectCall_00439670(playerIndex);

        for (i = 0; i < g_cameraModeCount; ++i) {
            unsigned char *definition = g_cameraModeTable + i * 0x20;
            unsigned char *owner = *(unsigned char **)(definition + 0x1C);
            unsigned char *context = pool + i * 0xB0;
            short mode = *(short *)(definition + 0x0C);

            *(short *)(context + 0x84) = (short)i;
            *(unsigned char **)(owner + 0x04) = context;
            *(short *)(context + 0x8E) = 0;
            context[0x89] = 0;
            *(short *)(context + 0x8A) = 0;
            *(short *)(context + 0x82) = -1;
            *(short *)(context + 0x80) = -1;
            context[0x7D] = 0;
            *(short *)(context + 0x7E) = 0;
            *(float *)(context + 0x78) = -1.0f;
            context[0x7C] = owner[0x1C];
            *(unsigned int *)(context + 0x74) = owner[0x1F];
            availability[i] = 1;
            *(short *)(context + 0x86) = mode;
            *(short *)(context + 0x8C) = (short)cameraFindModeTableIndex_Metropolis(mode);
        }

        cameraResetPlayerToDefaultContext_Metropolis(playerIndex, 1);
        *(short *)(block + 0x2A0) = 0;
        *(int *)(block + 0x3FC) = 0;
        *(int *)(block + 0x3F4) = 0;
        *(int *)(block + 0x3F0) = 0;
        *(int *)(block + 0x400) = 0;
        g_cameraCallbackCounts[playerIndex] = 0;
    }
}
