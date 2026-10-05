/* shelf-compile-profile: opt_stack */
/* Subsystem: camera | Shelf: cameraUpdateStandardFollowPipeline */

/* Standard-follow and target-orbit camera update pipelines
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void cameraApplyDistanceSpringRequest_Metropolis(void *cameraCtx);       /* 0x42faa8 */
extern void cameraReadMissionLookRates_Metropolis(
    void *cameraCtx, float *horizontal, float *vertical);                      /* 0x42f4a0 */
extern void cameraUpdateDistanceVectorFromInput_Metropolis(
    void *cameraCtx, float horizontal, float vertical);                        /* 0x42f660 */
extern void cameraUpdateCollisionDistance_Metropolis(void *cameraCtx);         /* 0x42e520 */
extern void cameraRecomputeEyeFromDistanceVector_Metropolis(void *cameraCtx);  /* 0x430320 */
extern void cameraUpdateFinalFollowOffset_Metropolis(void *cameraCtx);         /* 0x42fb88 */

extern void cameraInitTargetOrbitMode_Metropolis(void *cameraCtx);             /* 0x432278 */
extern void cameraUpdateTargetOrbitTransform_Metropolis(void *cameraCtx);      /* 0x432b80 */
extern void cameraCommitBlendedContextVector_Metropolis(
    int playerIndex, const Vec4 *value, float blend);                          /* 0x43ccd8 */

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */

#define CAMERA_POSITION 0x0030
#define CAMERA_STATE    0x0070
#define CAMERA_PLAYER   0x0094

/* cameraUpdateStandardFollowPipeline  23 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Applies a pending distance spring, reads two mission look-rate floats to adjacent stack words,
 * then forwards them independently in `$f12/$f13` to the distance-vector update. Collision,
 * eye reconstruction, and final follow offset run afterward in that exact order.
 *
 * Retail forms the second stack pointer with `ori $6,$sp,4` rather than addition. This is valid
 * because the stack is aligned, but the addressing form is a preserved byte-matching artefact.
 * Ghidra instead made the first look-rate float look like an integer argument to the next call.
 */

/* cameraUpdateStandardFollowPipeline  23 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Applies a pending distance spring, reads two mission look-rate floats to adjacent stack words,
 * then forwards them independently in `$f12/$f13` to the distance-vector update. Collision,
 * eye reconstruction, and final follow offset run afterward in that exact order.
 *
 * Retail forms the second stack pointer with `ori $6,$sp,4` rather than addition. This is valid
 * because the stack is aligned, but the addressing form is a preserved byte-matching artefact.
 * Ghidra instead made the first look-rate float look like an integer argument to the next call.
 */
void cameraUpdateStandardFollowPipeline_Metropolis(void *cameraCtx)
{
    float horizontal;
    float vertical;
    cameraApplyDistanceSpringRequest_Metropolis(cameraCtx);
    cameraReadMissionLookRates_Metropolis(cameraCtx, &horizontal, &vertical);
    cameraUpdateDistanceVectorFromInput_Metropolis(cameraCtx, horizontal, vertical);
    cameraUpdateCollisionDistance_Metropolis(cameraCtx);
    cameraRecomputeEyeFromDistanceVector_Metropolis(cameraCtx);
    cameraUpdateFinalFollowOffset_Metropolis(cameraCtx);
}