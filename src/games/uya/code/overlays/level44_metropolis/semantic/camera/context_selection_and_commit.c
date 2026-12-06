/* Camera context selection, pending-blend commit, and view-cache refresh helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void memCopyBlock16_Metropolis(void *dst, const void *src, int bytes);  /* 0x451e40 */
extern int cameraTickLinearContextBlend_Metropolis(void *cameraCtx, void *blend); /* 0x43b0a8 */
extern int cameraTickTimedContextBlend_Metropolis(void *cameraCtx, void *blend);  /* 0x43b278 */

extern unsigned char g_playerCameraBlocks[];       /* 0x24a040, stride 0x460 */
extern unsigned char g_cameraPlayerStates[];       /* 0x24a2e0, stride 0x460 */
extern int g_cameraPlayerOverrideReady[];          /* 0x247df0 */
extern int g_cameraModeTable[][5];                 /* 0x3bc280, 20-byte records */
extern unsigned char g_cameraViewContexts[];       /* 0x2536d0, stride 0xb0 */
extern unsigned char g_cameraViewWorkSource[];     /* 0x253e50, stride 0x780 */
extern unsigned char g_cameraViewWorkDestination[]; /* 0x254350, stride 0x780 */

#define PCB_ACTIVE_CONTEXT 0x0050
#define CONTEXT_MODE       0x0086
#define CONTEXT_PLAYER     0x0094

/* cameraFindModeTableIndex  18 instructions
 * contract : (int modeId) -> int tableIndex
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : table is trusted to contain a -1 sentinel
 *
 * ## MODE ZERO IS SEARCHED, NOT SPECIAL-CASED
 *
 * Returns the index of the first record whose first word equals `modeId`; if no record matches,
 * returns the index of the first `-1` sentinel. Ghidra rendered an `if (modeId != 0)` guard by
 * folding the known first table entry, but the assembly loads and compares entry zero for every
 * input. There is no explicit bound beyond the sentinel.
 */
int cameraFindModeTableIndex_Metropolis(int modeId)
{
    int index = 0;
    while (g_cameraModeTable[index][0] != -1 &&
           g_cameraModeTable[index][0] != modeId)
        ++index;
    return index;
}

/* cameraCanUsePlayerOverride  29 instructions
 * contract : (int playerIndex) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : active-context pointer is trusted without a null check
 *
 * A ready latch grants use immediately. Otherwise every active mode except zero and 32 also
 * grants use; those two modes require player-block word `+0x454` to be below five.
 *
 * Retail's mode-32 route contains `beqzl $4,...` even though `$4` is already known to equal 32,
 * followed by a comparison against that same 32. The branch-likely is never taken and its load
 * delay slot is annulled, so the later common-path load supplies `+0x454`. That dead control flow
 * must be recreated for a byte match even though the semantic expression below is compact.
 */
int cameraCanUsePlayerOverride_Metropolis(int playerIndex)
{
    unsigned char *block;
    short mode;

    if (g_cameraPlayerOverrideReady[playerIndex] != 0) return 1;
    block = g_playerCameraBlocks + playerIndex * 0x460;
    mode = *(short *)(*(unsigned char **)(block + PCB_ACTIVE_CONTEXT) + CONTEXT_MODE);
    if (mode != 0 && mode != 32) return 1;
    return *(int *)(block + 0x454) < 5;
}

/* cameraRefreshPlayerViewMatrices  37 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : active-context pointer is trusted without a null check
 *
 * Copies the active 0xb0-byte camera context into the player's view context, then copies a
 * 0x280-byte work page from `0x253e50+player*0x780` to `0x254350+player*0x780`. Only after both
 * copies does retail replace the copied context's `+0x70` state pointer with the destination
 * work-page address.
 */
void cameraRefreshPlayerViewMatrices_Metropolis(int playerIndex)
{
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    unsigned char *viewContext = g_cameraViewContexts + playerIndex * 0xB0;
    unsigned char *workDestination = g_cameraViewWorkDestination + playerIndex * 0x780;

    memCopyBlock16_Metropolis(
        viewContext, *(void **)(block + PCB_ACTIVE_CONTEXT), 0xB0);
    memCopyBlock16_Metropolis(
        workDestination, g_cameraViewWorkSource + playerIndex * 0x780, 0x280);
    *(unsigned char **)(viewContext + 0x70) = workDestination;
}

/* cameraUpdatePendingContextBlend  42 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : blend helpers' boolean return contract is inferred from the direct `$v0` test
 *
 * Player-state byte `+0x02` chooses linear state `+0x10` when clear and timed state `+0x70`
 * when set. On completion, context quads `+0x00/+0x10/+0x20` are committed to player-camera
 * block `+0x380/+0x390/+0x3a0`, while position `+0x30` is committed to block `+0x00`.
 *
 * Retail snapshots the player-state pointer before ticking but reloads `cameraCtx+0x94` to
 * choose the destination block afterward. It then clears flag `+0x02` and short `+0x00` through
 * the original state pointer. The asymmetry is preserved here even though the tick helpers are
 * not expected to change the context's player index.
 */
void cameraUpdatePendingContextBlend_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int originalPlayer = *(int *)(cameraCtx + CONTEXT_PLAYER);
    unsigned char *playerState = g_cameraPlayerStates + originalPlayer * 0x460;
    int complete;

    if (playerState[0x02] == 0)
        complete = cameraTickLinearContextBlend_Metropolis(cameraCtx, playerState + 0x10);
    else
        complete = cameraTickTimedContextBlend_Metropolis(cameraCtx, playerState + 0x70);

    if (complete) {
        int currentPlayer = *(int *)(cameraCtx + CONTEXT_PLAYER);
        unsigned char *block = g_playerCameraBlocks + currentPlayer * 0x460;
        *(Vec4 *)(block + 0x380) = *(Vec4 *)(cameraCtx + 0x00);
        *(Vec4 *)(block + 0x390) = *(Vec4 *)(cameraCtx + 0x10);
        *(Vec4 *)(block + 0x3A0) = *(Vec4 *)(cameraCtx + 0x20);
        *(Vec4 *)(block + 0x000) = *(Vec4 *)(cameraCtx + 0x30);
        playerState[0x02] = 0;
        *(short *)(playerState + 0x00) = 0;
    }
}
