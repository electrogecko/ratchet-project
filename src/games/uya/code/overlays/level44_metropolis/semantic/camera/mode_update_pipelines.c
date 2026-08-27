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

/* cameraUpdateTargetOrbitMode  59 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : block `+0x250/+0x288/+0x324` field names remain structural
 *
 * ## FOUR MODE IDS CAN FORCE AN ORBIT REINITIALIZATION
 *
 * Mode word `block+0x250` qualifies when it is 43 or one of 35..37. If qualified and state word
 * `+0xc0` differs from block word `+0x288`, the complete context frame is copied into the context
 * pointer at block `+0x54`, target-orbit mode is initialized, and block `+0x324` becomes 45.
 * Position `+0x30` is copied first, then basis quads `+0x00/+0x10/+0x20`; the final basis copy is
 * the initializer call's delay slot.
 *
 * Transform update and a 0.5 blended-position commit always run, even when reinitialization does
 * not. The function then unconditionally clears state word `+0x80`, using a state-pointer reload
 * after the commit call.
 */
void cameraUpdateTargetOrbitMode_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int playerIndex = *(int *)(cameraCtx + CAMERA_PLAYER);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    unsigned char *state = *(unsigned char **)(cameraCtx + CAMERA_STATE);
    int mode = *(int *)(block + 0x250);

    if ((mode == 43 || (unsigned int)(mode - 35) < 3) &&
        *(int *)(state + 0xC0) != *(int *)(block + 0x288)) {
        unsigned char *orbitContext = *(unsigned char **)(block + 0x54);
        *(Vec4 *)(orbitContext + 0x30) = *(Vec4 *)(cameraCtx + 0x30);
        *(Vec4 *)(orbitContext + 0x00) = *(Vec4 *)(cameraCtx + 0x00);
        *(Vec4 *)(orbitContext + 0x10) = *(Vec4 *)(cameraCtx + 0x10);
        *(Vec4 *)(orbitContext + 0x20) = *(Vec4 *)(cameraCtx + 0x20);
        cameraInitTargetOrbitMode_Metropolis(cameraCtx);
        block = g_playerCameraBlocks +
            *(int *)(cameraCtx + CAMERA_PLAYER) * 0x460;
        *(int *)(block + 0x324) = 45;
    }

    cameraUpdateTargetOrbitTransform_Metropolis(cameraCtx);
    cameraCommitBlendedContextVector_Metropolis(
        *(int *)(cameraCtx + CAMERA_PLAYER),
        (const Vec4 *)(cameraCtx + CAMERA_POSITION), 0.5f);
    state = *(unsigned char **)(cameraCtx + CAMERA_STATE);
    *(int *)(state + 0x80) = 0;
}
