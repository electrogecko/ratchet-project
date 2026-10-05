/* shelf-compile-profile: opt_stack */
/* Subsystem: camera | Shelf: cameraUpdateTargetOrbitTransform */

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