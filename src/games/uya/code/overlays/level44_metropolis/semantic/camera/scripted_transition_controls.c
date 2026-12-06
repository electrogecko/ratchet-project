/* Scripted-camera transition begin, clear, reset, and restore controls
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void memCopy_Metropolis(void *dst, const void *src, int bytes);              /* 0x451da0 */
extern void cameraResetScriptedModeBasis_Metropolis(void *cameraCtx);              /* 0x430b80 */
extern int vaSoundMobyPlayFunc_Metropolis(int sound, int flags, void *moby);        /* 0x4b78b0 */
extern void matrixFromEuler4x4_Metropolis(float *dst, const float *euler);          /* 0x452738 */
extern void matrixCopy3x3_Metropolis(float *dst, const float *src);                 /* 0x4529a0 */
extern void cameraUpdateScriptedMode_Metropolis(void *cameraCtx);                  /* 0x431da8 */
extern void cameraCommitBlendedContextVector_Metropolis(
    int playerIndex, const Vec4 *value, float blend);                              /* 0x43ccd8 */

extern unsigned char g_playerCameraBlocks[];       /* 0x24a040, stride 0x460 */
extern unsigned char g_cameraPlayerStates[];       /* 0x24a2e0, stride 0x460 */
extern unsigned char *g_cameraModeMetadataRoot;    /* 0x247ed0 -- pointer */

#define CAMERA_POSITION       0x0030
#define CAMERA_EULER          0x0040
#define CAMERA_STATE          0x0070
#define CAMERA_MODE_STATE     0x007E
#define CAMERA_METADATA_INDEX 0x0084
#define CAMERA_BLEND_LATCH    0x0089
#define CAMERA_PLAYER_INDEX   0x0094

static unsigned char *cameraModeMetadata(unsigned char *cameraCtx)
{
    int index = *(short *)(cameraCtx + CAMERA_METADATA_INDEX);
    return *(unsigned char **)(g_cameraModeMetadataRoot + index * 0x20 + 0x1C);
}

/* cameraClearScriptedModeTransition  49 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : metadata and state pointers are trusted without null checks
 *
 * ## "CLEAR" RESTORES A SAVED FRAME ON ONE PATH
 *
 * Metadata byte `+0x3c+player` selects the operation. When set, retail clears it, restores
 * context position from player block `+0x230`, and copies the saved 48-byte frame at `+0x200`.
 * Otherwise it clears seven state words and rebuilds the context basis. Both paths finally
 * clear metadata byte `+0x38+player` and context short `+0x7e`.
 *
 * The zeroing order is `+0x18,+0x00,+0x08,+0x04,+0x0c,+0x10,+0x14`; the last store occupies
 * the reset-basis call's delay slot and therefore happens before the callee starts. Retail also
 * reloads the player index after either call before clearing the final metadata byte.
 */
void cameraClearScriptedModeTransition_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    unsigned char *metadata = cameraModeMetadata(cameraCtx);
    int playerIndex = *(int *)(cameraCtx + CAMERA_PLAYER_INDEX);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;

    if (metadata[0x3C + playerIndex] != 0) {
        metadata[0x3C + playerIndex] = 0;
        *(Vec4 *)(cameraCtx + CAMERA_POSITION) = *(Vec4 *)(block + 0x230);
        memCopy_Metropolis(cameraCtx, block + 0x200, 0x30);
        playerIndex = *(int *)(cameraCtx + CAMERA_PLAYER_INDEX);
    } else {
        unsigned char *state = *(unsigned char **)(cameraCtx + CAMERA_STATE);
        *(int *)(state + 0x18) = 0;
        *(int *)(state + 0x00) = 0;
        *(int *)(state + 0x08) = 0;
        *(int *)(state + 0x04) = 0;
        *(int *)(state + 0x0C) = 0;
        *(int *)(state + 0x10) = 0;
        *(int *)(state + 0x14) = 0; /* retail jal delay slot */
        cameraResetScriptedModeBasis_Metropolis(cameraCtx);
        playerIndex = *(int *)(cameraCtx + CAMERA_PLAYER_INDEX);
    }

    metadata[0x38 + playerIndex] = 0;
    *(short *)(cameraCtx + CAMERA_MODE_STATE) = 0;
}

/* cameraBeginScriptedModeTransition  41 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE OPTIONAL SOUND HAS A HIDDEN MOBY ARGUMENT
 *
 * An idle transition short becomes one; any nonzero value becomes two. Retail then clears the
 * player transition byte, writes 0.075 to `+0x2c8` and `+0x2b8` through separately recomputed
 * addresses, and calls the clear routine. The second float store is the call's delay slot.
 *
 * If the original player block's `+0x124` pointer is nonnull, the final call is
 * `vaSoundMobyPlayFunc(0, 0, block+0x124)`. Ghidra omitted that live `$6` third argument.
 */
void cameraBeginScriptedModeTransition_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int playerIndex = *(int *)(cameraCtx + CAMERA_PLAYER_INDEX);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    short transition = 1;

    if (*(short *)(block + 0x2A0) != 0) transition = 2;
    *(short *)(block + 0x2A0) = transition;
    block[0x2A3] = 0;
    *(float *)(g_playerCameraBlocks +
        *(int *)(cameraCtx + CAMERA_PLAYER_INDEX) * 0x460 + 0x2C8) = 0.075f;
    *(float *)(g_playerCameraBlocks +
        *(int *)(cameraCtx + CAMERA_PLAYER_INDEX) * 0x460 + 0x2B8) = 0.075f;
    cameraClearScriptedModeTransition_Metropolis(cameraCtx);

    if (*(void **)(block + 0x124) != 0)
        vaSoundMobyPlayFunc_Metropolis(0, 0, *(void **)(block + 0x124));
}

/* cameraResetScriptedModeToFollow  40 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : state pointer is trusted without a null check; field meanings are structural
 *
 * Resets two spring-like state groups, selects state kind four at `+0xc0`, rebuilds a matrix
 * from context Euler vector `+0x40`, copies its 3x3 basis into the context, and clears `+0x7e`.
 * The two `sq` instructions clear full 16-byte ranges `+0x30..+0x3f` and `+0x00..+0x0f`;
 * Ghidra incorrectly rendered each as an eight-byte store. The `+0x10` write of 0.3 is the
 * matrix-builder call's delay slot and precedes that call.
 */
void cameraResetScriptedModeToFollow_Metropolis(void *cameraCtxPtr)
{
    unsigned char matrix[64];
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    unsigned char *state = *(unsigned char **)(cameraCtx + CAMERA_STATE);

    *(int *)(state + 0xC0) = 4;
    *(float *)(state + 0x50) = 0.05f;
    *(short *)(state + 0x5C) = 1;
    *(float *)(state + 0x54) = 0.3f;
    *(float *)(state + 0x58) = 1.0f;
    *(Vec4 *)(state + 0x30) = (Vec4){0.0f, 0.0f, 0.0f, 0.0f};
    *(Vec4 *)(state + 0x00) = (Vec4){0.0f, 0.0f, 0.0f, 0.0f};
    *(float *)(state + 0x14) = 0.3f;
    *(float *)(state + 0x18) = 1.0f;
    *(short *)(state + 0x1C) = 1;
    *(float *)(state + 0x10) = 0.3f; /* retail jal delay slot */
    matrixFromEuler4x4_Metropolis((float *)matrix, (float *)(cameraCtx + CAMERA_EULER));
    matrixCopy3x3_Metropolis((float *)cameraCtx, (float *)matrix);
    *(short *)(cameraCtx + CAMERA_MODE_STATE) = 0;
}

/* cameraUpdateScriptedModeAndTargetBlend  21 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : state pointer is trusted without a null check
 *
 * Snapshots `state+0xe0` before updating scripted mode, then tests its `+0x40` word (absolute
 * state `+0x120`) afterward. A nonzero word clears context byte `+0x89` and commits context
 * vector `+0x30` for this player with a hidden independent `$f12=0.5` blend argument.
 */
void cameraUpdateScriptedModeAndTargetBlend_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    unsigned char *target = *(unsigned char **)(cameraCtx + CAMERA_STATE) + 0xE0;
    cameraUpdateScriptedMode_Metropolis(cameraCtx);
    if (*(int *)(target + 0x40) != 0) {
        cameraCtx[CAMERA_BLEND_LATCH] = 0;
        cameraCommitBlendedContextVector_Metropolis(
            *(int *)(cameraCtx + CAMERA_PLAYER_INDEX),
            (const Vec4 *)(cameraCtx + CAMERA_POSITION), 0.5f);
    }
}

/* cameraRestoreTransitionStartVectors  14 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : names describe copy direction; the surrounding transition owner is not yet closed
 *
 * When player-state byte `+0x02` is set, restores two quads at `+0x50/+0x60` from backups at
 * `+0xc0/+0xd0`. The flag is tested but deliberately left set.
 */
void cameraRestoreTransitionStartVectors_Metropolis(int playerIndex)
{
    unsigned char *state = g_cameraPlayerStates + playerIndex * 0x460;
    if (state[0x02] != 0) {
        *(Vec4 *)(state + 0x50) = *(Vec4 *)(state + 0xC0);
        *(Vec4 *)(state + 0x60) = *(Vec4 *)(state + 0xD0);
    }
}
