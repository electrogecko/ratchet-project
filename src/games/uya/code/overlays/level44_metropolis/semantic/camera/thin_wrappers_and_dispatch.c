/* Thin camera wrappers, predicates, and mode-table dispatch
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void *cameraFindFocusVolumeAtPosition_Metropolis(
    const float *position, float extraRadius);                                  /* 0x43d950 */
extern void cameraUpdateTargetOrbitParameters_Metropolis(void *cameraCtx);      /* 0x4324d8 */
extern void cameraRecomputeTargetOrbitVectors_Metropolis(void *cameraCtx);      /* 0x432988 */
extern void cameraUpdatePlayerAnchorCollisionFrame_Metropolis(void *cameraCtx); /* 0x433658 */
extern void cameraComputeMissionObjectFrame_Metropolis(void *cameraCtx);        /* 0x433a10 */
extern void cameraApplyMissionObjectFrame_Metropolis(void *cameraCtx);          /* 0x434088 */

extern unsigned char g_playerCameraAnchors[]; /* 0x24a1d0, stride 0x460 */
extern unsigned char g_cameraModeCallbackTable[]; /* 0x3bc280, stride 0x14 */

#define CAMERA_PLAYER_INDEX 0x0094
#define CAMERA_MODE_STATE   0x007E
#define CAMERA_MODE_INDEX   0x008C

/* cameraCopyPlayerAnchor  36 bytes / 9 instructions
 * contract : (void *cameraCtx, Vec4 *out) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The player index comes from camera context `+0x94`; the source table uses a 0x460-byte stride.
 */
void cameraCopyPlayerAnchor_Metropolis(void *cameraCtxPtr, Vec4 *out)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int playerIndex = *(int *)(cameraCtx + CAMERA_PLAYER_INDEX);
    *out = *(Vec4 *)(g_playerCameraAnchors + playerIndex * 0x460);
}

/* cameraHasValidFocusProbe  44 bytes / 11 instructions
 * contract : (const Vec4 *position) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Retail snapshots the input quad to its stack and passes a separate float radius of zero in
 * `$f12`; Ghidra's visible signature obscures that mixed lane.
 */
int cameraHasValidFocusProbe_Metropolis(const Vec4 *position)
{
    Vec4 snapshot = *position;
    return cameraFindFocusVolumeAtPosition_Metropolis(
        (const float *)&snapshot, 0.0f) != 0;
}

/* cameraExtraOcclusionCheckNoop  16 bytes / 4 instructions
 * contract : (void *unusedCameraCtx) -> int
 * confidence: high
 * matchable: unlikely -- retail allocates and immediately frees an otherwise unused 0x50 frame
 * risks    : none
 */
int cameraExtraOcclusionCheckNoop_Metropolis(void *unusedCameraCtx)
{
    (void)unusedCameraCtx;
    return 0;
}

/* cameraUpdateTargetOrbitTransform  44 bytes / 11 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
void cameraUpdateTargetOrbitTransform_Metropolis(void *cameraCtx)
{
    cameraUpdateTargetOrbitParameters_Metropolis(cameraCtx);
    cameraRecomputeTargetOrbitVectors_Metropolis(cameraCtx);
}

/* cameraUpdatePlayerAnchorFrameAndClearMode  40 bytes / 10 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Ghidra drops the context argument from the first call. Assembly forwards `$4` in the call's
 * delay slot, then clears context short `+0x7e`.
 */
void cameraUpdatePlayerAnchorFrameAndClearMode_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    cameraUpdatePlayerAnchorCollisionFrame_Metropolis(cameraCtx);
    *(short *)(cameraCtx + CAMERA_MODE_STATE) = 0;
}

/* cameraUpdateMissionObjectMode  44 bytes / 11 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Both callees receive the same context; Ghidra omits it from the first call.
 */
void cameraUpdateMissionObjectMode_Metropolis(void *cameraCtx)
{
    cameraComputeMissionObjectFrame_Metropolis(cameraCtx);
    cameraApplyMissionObjectFrame_Metropolis(cameraCtx);
}

/* cameraDispatchModeResetCallback  68 bytes / 17 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the signed mode index is trusted without a bounds check
 */
void cameraDispatchModeResetCallback_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int modeIndex = *(short *)(cameraCtx + CAMERA_MODE_INDEX);
    void (*callback)(void *) = *(void (**)(void *))(
        g_cameraModeCallbackTable + modeIndex * 0x14 + 0x08);
    if (callback != 0) callback(cameraCtx);
}

/* cameraDispatchModeUpdateCallback  68 bytes / 17 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the signed mode index is trusted without a bounds check
 */
void cameraDispatchModeUpdateCallback_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int modeIndex = *(short *)(cameraCtx + CAMERA_MODE_INDEX);
    void (*callback)(void *) = *(void (**)(void *))(
        g_cameraModeCallbackTable + modeIndex * 0x14 + 0x10);
    if (callback != 0) callback(cameraCtx);
}
