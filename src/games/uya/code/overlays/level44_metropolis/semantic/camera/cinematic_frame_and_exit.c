/* Cinematic camera stored-frame reset/copy and exit timers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void memCopy_Metropolis(void *dst, const void *src, int bytes);           /* 0x451da0 */
extern void *cameraFindPlayerContextByMode_Metropolis(int playerIndex, int mode); /* 0x43a168 */

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern unsigned char *g_cameraModeMetadataRoot; /* 0x247ed0 -- pointer */

#define CAMERA_POSITION       0x0030
#define CAMERA_MODE_STATE     0x007E
#define CAMERA_METADATA_INDEX 0x0084
#define CAMERA_PLAYER_INDEX   0x0094

static unsigned char *cameraCinematicMetadata(unsigned char *cameraCtx)
{
    int index = *(short *)(cameraCtx + CAMERA_METADATA_INDEX);
    return *(unsigned char **)(g_cameraModeMetadataRoot + index * 0x20 + 0x1C);
}

/* cameraResetCinematicModeFrame  152 bytes / 38 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Restores the position quad from player block `+0x230` first, then context bytes `+0x00..+0x2f`
 * from `+0x200`. It clears context mode and player transition byte `+0x2a3`, and
 * writes 0.075 independently to `+0x2b8` and `+0x2c8`.
 */
void cameraResetCinematicModeFrame_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int playerIndex = *(int *)(cameraCtx + CAMERA_PLAYER_INDEX);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    *(Vec4 *)(cameraCtx + CAMERA_POSITION) = *(Vec4 *)(block + 0x230);
    memCopy_Metropolis(cameraCtx, block + 0x200, 0x30);
    *(short *)(cameraCtx + CAMERA_MODE_STATE) = 0;
    block[0x2A3] = 0;
    /* Retail reloads player index/base separately for these two stores. */
    *(float *)(block + 0x2C8) = 0.075f;
    *(float *)(block + 0x2B8) = 0.075f;
}

/* cameraCopyStoredCinematicFrame  68 bytes / 17 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
void cameraCopyStoredCinematicFrame_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int playerIndex = *(int *)(cameraCtx + CAMERA_PLAYER_INDEX);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    *(Vec4 *)(cameraCtx + CAMERA_POSITION) = *(Vec4 *)(block + 0x230);
    memCopy_Metropolis(cameraCtx, block + 0x200, 0x30);
}

/* cameraStartCinematicExitTimer  64 bytes / 16 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the mode/context/metadata chain is trusted without null checks
 */
void cameraStartCinematicExitTimer_Metropolis(void)
{
    unsigned char *cameraCtx = (unsigned char *)
        cameraFindPlayerContextByMode_Metropolis(0, 0x21);
    *(short *)(cameraCinematicMetadata(cameraCtx) + 0x46) = 30;
}

/* cameraCinematicExitTimerReady  136 bytes / 34 instructions
 * contract : (int ignoreExitTimer) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the mode/context/metadata chain is trusted without null checks
 *
 * Metadata age `+0x48` must always be at least 151. When the input is zero, exit timer `+0x46`
 * must additionally be nonpositive; a nonzero input bypasses only that second check. The prior
 * Ghidra-derived parameter name `requireSecondaryTimerClear` described this polarity backwards.
 */
int cameraCinematicExitTimerReady_Metropolis(int ignoreExitTimer)
{
    unsigned char *cameraCtx = (unsigned char *)
        cameraFindPlayerContextByMode_Metropolis(0, 0x21);
    unsigned char *metadata = cameraCinematicMetadata(cameraCtx);
    if (*(short *)(metadata + 0x48) < 151) return 0;
    if (!ignoreExitTimer && *(short *)(metadata + 0x46) > 0) return 0;
    return 1;
}
