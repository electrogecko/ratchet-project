/* Cinematic-mode state initialization and metadata spawn-target selection
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern unsigned char *vaGetMissionDef_Metropolis(int playerIndex); /* 0x4dfbe8 -- mislabel: player */
extern void cameraRequestProjectionScaleTransition_Metropolis(
    int playerIndex, int duration, int mode,
    float targetAngle, float rate, float damping, float maxSpeed);  /* 0x439ce8 */
extern int randomIntRangeInclusive_Metropolis(int low, int high);   /* 0x474740 */
extern void memCopy_Metropolis(void *dst, const void *src, int bytes); /* 0x451da0 */

extern unsigned char g_playerCameraBlocks[];    /* 0x24a040, stride 0x460 */
extern unsigned char *g_cameraModeMetadataRoot; /* 0x247ed0 -- pointer */
extern unsigned char *g_spawnPoints;            /* 0x248680 -- pointer, stride 0x80 */

#define CAMERA_MODE_STATE     0x007E
#define CAMERA_METADATA_INDEX 0x0084
#define CAMERA_PLAYER         0x0094

#define DEFAULT_PROJECTION_ANGLE 1.11002934f /* bits 0x3f8e1571 */

/* cameraInitializeCinematicModeState  60 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : fields on the player pointer returned by the mislabelled helper remain structural
 *
 * `vaGetMissionDef` actually returns the player record. Initialization is skipped only when
 * player word `+0x2528` is nonzero and word `+0x254c` equals either three or five. Otherwise it
 * clears transition selector `block+0x2a3`, sets context mode state two, writes exact 0.018 to
 * `+0x2b8/+0x2c8`, clears block `+0x24c`, player `+0x2450`, and metadata word
 * `+0x20+player*4`, then requests the default projection spring for 30 ticks. The metadata clear
 * occupies the projection request's delay slot.
 */
void cameraInitializeCinematicModeState_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int playerIndex = *(int *)(cameraCtx + CAMERA_PLAYER);
    unsigned char *player = vaGetMissionDef_Metropolis(playerIndex);
    int metadataIndex = *(short *)(cameraCtx + CAMERA_METADATA_INDEX);
    unsigned char *metadata = *(unsigned char **)(
        g_cameraModeMetadataRoot + metadataIndex * 0x20 + 0x1C);

    if (*(int *)(player + 0x2528) == 0 ||
        (*(int *)(player + 0x254C) != 5 && *(int *)(player + 0x254C) != 3)) {
        unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
        block[0x2A3] = 0;
        *(short *)(cameraCtx + CAMERA_MODE_STATE) = 2;
        *(float *)(block + 0x2B8) = 0.018f;
        *(int *)(block + 0x24C) = 0;
        *(float *)(block + 0x2C8) = 0.018f;
        *(int *)(player + 0x2450) = 0;
        *(int *)(metadata + 0x20 + playerIndex * 4) = 0;
        cameraRequestProjectionScaleTransition_Metropolis(
            playerIndex, 30, 3,
            DEFAULT_PROJECTION_ANGLE, 0.005f, 0.2f, 0.0f);
    }
}

/* cameraPickCinematicMetadataTarget  70 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : metadata list is assumed dense and nonempty; random result is not bounds-checked
 *
 * ## VALID ENTRIES ARE COUNTED BUT NOT COMPACTED
 *
 * Runs for player indices zero or negative; only a positive index skips it. Exactly nine signed
 * spawn-point IDs at metadata `+0x20..+0x40` are counted. One valid entry forces raw index zero;
 * otherwise retail calls `randomIntRangeInclusive(0, validCount-1)`. It indexes that raw result,
 * falling back to zero only if the selected entry itself is `-1`. Thus holes do not select the
 * corresponding later valid element, and zero valid entries invoke the RNG with `(0,-1)` before
 * an unchecked index read.
 *
 * A selected ID copies spawn-point position `+0x30` to context `+0x30`, orientation `+0x70` to
 * context `+0x40`, then the first 48 bytes to context base. Orientation copy occupies the memcpy
 * call's delay slot. Regardless of selection, context mode state is cleared and metadata timers
 * `+0x44/+0x46/+0x48` become 30/0/0.
 */
void cameraPickCinematicMetadataTarget_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int metadataIndex;
    unsigned char *metadata;
    int *spawnIds;
    int validCount = 0;
    int selectedIndex;
    int i;

    if (*(int *)(cameraCtx + CAMERA_PLAYER) > 0) return;
    metadataIndex = *(short *)(cameraCtx + CAMERA_METADATA_INDEX);
    metadata = *(unsigned char **)(
        g_cameraModeMetadataRoot + metadataIndex * 0x20 + 0x1C);
    spawnIds = (int *)(metadata + 0x20);
    for (i = 0; i < 9; ++i)
        if (spawnIds[i] != -1) ++validCount;

    if (validCount == 1) selectedIndex = 0;
    else selectedIndex = randomIntRangeInclusive_Metropolis(0, validCount - 1);
    if (spawnIds[selectedIndex] == -1) selectedIndex = 0;
    if (spawnIds[selectedIndex] != -1) {
        unsigned char *source = g_spawnPoints + spawnIds[selectedIndex] * 0x80;
        *(Vec4 *)(cameraCtx + 0x30) = *(Vec4 *)(source + 0x30);
        *(Vec4 *)(cameraCtx + 0x40) = *(Vec4 *)(source + 0x70);
        memCopy_Metropolis(cameraCtx, source, 0x30);
    }

    *(short *)(cameraCtx + CAMERA_MODE_STATE) = 0;
    *(short *)(metadata + 0x44) = 30;
    *(short *)(metadata + 0x46) = 0;
    *(short *)(metadata + 0x48) = 0;
}
