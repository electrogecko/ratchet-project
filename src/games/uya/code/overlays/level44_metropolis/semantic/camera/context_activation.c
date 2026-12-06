/* Camera context activation and transition handoff
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void memCopyBlock16_Metropolis(void *dst, const void *src, int bytes); /* 0x451e40 */
extern void cameraDispatchModeResetCallback_Metropolis(void *cameraCtx);      /* 0x43a488 */
extern void cameraRefreshPlayerViewMatrices_Metropolis(int playerIndex);      /* 0x439fa0 */

extern unsigned char g_playerCameraBlocks[];       /* 0x24a040, stride 0x460 */
extern unsigned char *g_cameraModeMetadataRoot;    /* 0x247ed0 -- pointer */
extern unsigned char g_cameraDefaultStateBuffers[]; /* 0x253e50, 0x780/player */
extern unsigned char g_cameraBackupStateBuffers[];  /* 0x2540d0, 0x780/player */

#define CAMERA_POSITION       0x0030
#define CAMERA_STATE          0x0070
#define CAMERA_TRANSITION_RATE 0x0078
#define CAMERA_FLAG           0x007D
#define CAMERA_MODE_STATE     0x007E
#define CAMERA_METADATA_INDEX 0x0084
#define CAMERA_ACTIVE_MARKER  0x008E
#define CAMERA_PLAYER         0x0094

/* cameraActivateContext  198 instructions
 * contract : (void *newContext, int forceImmediate) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : metadata `+0x1d` property meanings are structural; all branches are assembly-backed
 *
 * ## FORCED ACTIVATION BYPASSES TRANSITION PREPARATION
 *
 * Retail trusts the old active pointer. Its mode state is used only when `forceImmediate==0` and
 * block word `+0x458 <= 0`; otherwise effective old state becomes four. State four clears
 * transition short `+0x2a0`, writes new-context active marker one, and jumps directly to handoff.
 * Metadata may be null, in which case property byte `+0x1d` is treated as zero.
 *
 * ## PROPERTY FIVE TRUNCATES; IT DOES NOT ROUND
 *
 * Effective old state two, or metadata property one/five, enters transition setup. Property one
 * selects `+0x2a3=0` and writes new-context float `+0x78` to `+0x2b8/+0x2c8`, substituting exact
 * 0.018 when nonpositive. Property five selects `+0x2a3=2` and writes truncation of positive
 * `+0x78` to count `+0x324`, otherwise 40. Ghidra's ROUND/FLOOR split is the FCSR artefact.
 * Transition short becomes one when previously zero, otherwise two—even for other properties
 * when effective old state was two.
 *
 * For other old states/properties, old state three/five or property three/six copies the complete
 * old frame into the new context and sets new flag `+0x7d=2`. Old state five or property six also
 * selects direct rates as above, but does not update transition short. Without one of those copy
 * conditions, retail merely writes new active marker one.
 *
 * Final handoff clears old `+0x7e/+0x7d/+0x8e`, saves old context at block `+0x54`, copies the
 * 0x280-byte default state page to the backup page and points old `+0x70` there, then installs new
 * at block `+0x50` with the default state page. Block `+0x454` clears unconditionally. Reset and
 * refresh callbacks run before new position is copied to block `+0x00` and previous-position XYZ.
 */
void cameraActivateContext_Metropolis(void *newContextPtr, int forceImmediate)
{
    unsigned char *newContext = (unsigned char *)newContextPtr;
    int playerIndex = *(int *)(newContext + CAMERA_PLAYER);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    unsigned char *oldContext = *(unsigned char **)(block + 0x50);
    int oldState = *(short *)(oldContext + CAMERA_MODE_STATE);
    int metadataIndex;
    unsigned char *metadata;
    unsigned char property = 0;

    if (forceImmediate != 0 || *(int *)(block + 0x458) > 0) oldState = 4;
    metadataIndex = *(short *)(newContext + CAMERA_METADATA_INDEX);
    metadata = *(unsigned char **)(
        g_cameraModeMetadataRoot + metadataIndex * 0x20 + 0x1C);
    if (metadata != 0) property = metadata[0x1D];

    if (oldState == 4) {
        *(short *)(block + 0x2A0) = 0;
        *(short *)(newContext + CAMERA_ACTIVE_MARKER) = 1;
    } else if (oldState == 2 || property == 1 || property == 5) {
        if (property == 1) {
            float rate = *(float *)(newContext + CAMERA_TRANSITION_RATE);
            block[0x2A3] = 0;
            if (rate > 0.0f) {
                *(float *)(block + 0x2B8) = rate;
                *(float *)(block + 0x2C8) = rate;
            } else {
                *(float *)(block + 0x2B8) = 0.018f;
                *(float *)(block + 0x2C8) = 0.018f;
            }
        } else if (property == 5) {
            float rate = *(float *)(newContext + CAMERA_TRANSITION_RATE);
            block[0x2A3] = 2;
            if (rate > 0.0f) *(int *)(block + 0x324) = (int)rate;
            else *(int *)(block + 0x324) = 40;
        }
        if (*(short *)(block + 0x2A0) == 0)
            *(short *)(block + 0x2A0) = 1;
        else
            *(short *)(block + 0x2A0) = 2;
    } else if (oldState == 3 || oldState == 5 || property == 3 || property == 6) {
        *(Vec4 *)(newContext + 0x30) = *(Vec4 *)(oldContext + 0x30);
        *(Vec4 *)(newContext + 0x00) = *(Vec4 *)(oldContext + 0x00);
        *(Vec4 *)(newContext + 0x10) = *(Vec4 *)(oldContext + 0x10);
        *(Vec4 *)(newContext + 0x20) = *(Vec4 *)(oldContext + 0x20);
        newContext[CAMERA_FLAG] = 2;
        if (oldState == 5 || property == 6) {
            float rate = *(float *)(newContext + CAMERA_TRANSITION_RATE);
            block[0x2A3] = 0;
            if (rate > 0.0f) {
                *(float *)(block + 0x2B8) = rate;
                *(float *)(block + 0x2C8) = rate;
            } else {
                *(float *)(block + 0x2B8) = 0.018f;
                *(float *)(block + 0x2C8) = 0.018f;
            }
        }
    } else {
        *(short *)(newContext + CAMERA_ACTIVE_MARKER) = 1;
    }

    *(short *)(oldContext + CAMERA_MODE_STATE) = 0;
    oldContext[CAMERA_FLAG] = 0;
    *(short *)(oldContext + CAMERA_ACTIVE_MARKER) = 0;
    *(unsigned char **)(block + 0x54) = oldContext;

    memCopyBlock16_Metropolis(
        g_cameraBackupStateBuffers + playerIndex * 0x780,
        g_cameraDefaultStateBuffers + playerIndex * 0x780, 0x280);
    *(unsigned char **)(oldContext + CAMERA_STATE) =
        g_cameraBackupStateBuffers + playerIndex * 0x780;
    *(unsigned char **)(block + 0x50) = newContext;
    *(unsigned char **)(newContext + CAMERA_STATE) =
        g_cameraDefaultStateBuffers + playerIndex * 0x780;
    *(int *)(block + 0x454) = 0;

    cameraDispatchModeResetCallback_Metropolis(newContext);
    cameraRefreshPlayerViewMatrices_Metropolis(playerIndex);
    *(Vec4 *)(block + 0x00) = *(Vec4 *)(newContext + CAMERA_POSITION);
    *(float *)(newContext + 0x64) = *(float *)(newContext + 0x30);
    *(float *)(newContext + 0x68) = *(float *)(newContext + 0x34);
    *(float *)(newContext + 0x6C) = *(float *)(newContext + 0x38);
}
