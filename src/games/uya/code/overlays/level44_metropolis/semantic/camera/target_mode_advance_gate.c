/* Target-mode advance triggers and stream-fade gate
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern float vecDistance3_Metropolis(const Vec4 *a, const Vec4 *b);     /* 0x4520a0 */
extern int spawnPointTransformLocalVector_Metropolis(
    const Vec4 *anchor, int index, int flags);                         /* 0x474628 */
extern int runtimeTableTransformLocalVectorA_Metropolis(
    const Vec4 *anchor, int index);                                   /* 0x47ba18 */
extern int runtimeTableTransformLocalVectorB_Metropolis(
    const Vec4 *anchor, int index);                                   /* 0x47bac8 */
extern int modeIsCurrentOrPendingLevelStreamFade_Metropolis(void);    /* 0x4c1040 */
extern void cameraAdvanceTargetModeState_Metropolis(void *cameraCtx); /* 0x433080 */

extern unsigned char g_playerCameraBlocks[];    /* 0x24a040, stride 0x460 */
extern unsigned char *g_cameraModeMetadataRoot; /* 0x247ed0 -- pointer */
extern unsigned char *g_spawnPoints;            /* 0x248680 -- pointer, stride 0x80 */
extern int g_cameraAdvanceTriggerState;          /* 0x2412a8 */
extern int g_currentGlobalMode;                  /* 0x24145c */

#define CAMERA_STATE          0x0070
#define CAMERA_METADATA_INDEX 0x0084
#define CAMERA_EXTERNAL_MODE  0x0086
#define CAMERA_PLAYER         0x0094

/* cameraTargetModeHasAdvanceTrigger  146 instructions
 * contract : (void *cameraCtx) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : metadata trigger meanings and external predicate names remain label-derived
 *
 * ## MODES 100 AND 101 BYPASS THE ONE-FRAME HOLDOFF
 *
 * The active context must have external mode zero and metadata short `+0x4a` zero. When metadata
 * word `+0x34` is nonzero, state floats `+0x1b4/+0x1e8` must both be within 0.01 of zero. Modes
 * other than 100 and 101 additionally require player-block float `+0x260 <= 1/60`.
 *
 * Three signed metadata indices are tested in retail order `+0x0c,+0x10,+0x08`. For mode 100,
 * each gains a fast path when the player anchor at block `+0x190` lies within 3.0 of spawn-point
 * vector `index*0x80+0x30`. Otherwise each index is passed to its own predicate; the first also
 * receives hidden `$6=0`. Mode 101 skips the holdoff but does not use the distance fast path.
 *
 * Any successful path returns one without modifying metadata. If all eligible trigger indices
 * fail or are negative, metadata short `+0x26` is set to one and zero is returned. Earlier
 * eligibility failures return zero without setting that latch.
 */
int cameraTargetModeHasAdvanceTrigger_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int playerIndex = *(int *)(cameraCtx + CAMERA_PLAYER);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    int metadataIndex = *(short *)(cameraCtx + CAMERA_METADATA_INDEX);
    unsigned char *metadata = *(unsigned char **)(
        g_cameraModeMetadataRoot + metadataIndex * 0x20 + 0x1C);
    unsigned char *active = *(unsigned char **)(block + 0x50);
    unsigned char *state = *(unsigned char **)(active + CAMERA_STATE);
    const Vec4 *anchor = (const Vec4 *)(block + 0x190);
    int mode;
    int index;

    if (*(short *)(active + CAMERA_EXTERNAL_MODE) != 0) return 0;
    if (*(short *)(metadata + 0x4A) != 0) return 0;
    if (*(int *)(metadata + 0x34) != 0) {
        if (__builtin_fabsf(*(float *)(state + 0x1B4)) > 0.01f) return 0;
        if (__builtin_fabsf(*(float *)(state + 0x1E8)) > 0.01f) return 0;
    }

    mode = *(int *)(block + 0x250);
    if (mode != 100 && mode != 101 && *(float *)(block + 0x260) > 0.016666668f)
        return 0;

    index = *(int *)(metadata + 0x0C);
    if (index >= 0) {
        if (mode == 100 &&
            vecDistance3_Metropolis(
                anchor, (const Vec4 *)(g_spawnPoints + index * 0x80 + 0x30)) < 3.0f)
            return 1;
        if (spawnPointTransformLocalVector_Metropolis(anchor, index, 0)) return 1;
    }

    index = *(int *)(metadata + 0x10);
    if (index >= 0) {
        if (*(int *)(block + 0x250) == 100 &&
            vecDistance3_Metropolis(
                anchor, (const Vec4 *)(g_spawnPoints + index * 0x80 + 0x30)) < 3.0f)
            return 1;
        if (runtimeTableTransformLocalVectorA_Metropolis(anchor, index)) return 1;
    }

    index = *(int *)(metadata + 0x08);
    if (index >= 0) {
        if (*(int *)(block + 0x250) == 100 &&
            vecDistance3_Metropolis(
                anchor, (const Vec4 *)(g_spawnPoints + index * 0x80 + 0x30)) < 3.0f)
            return 1;
        if (runtimeTableTransformLocalVectorB_Metropolis(anchor, index)) return 1;
    }

    *(short *)(metadata + 0x26) = 1;
    return 0;
}

/* cameraUpdateTargetModeAdvanceGate  51 instructions
 * contract : (void *cameraCtx) -> 0
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : global `0x2412a8` meaning is structural; control behavior is exact
 *
 * ## THIS BOOL-NAMED FUNCTION ALWAYS RETURNS FALSE
 *
 * With metadata latch `+0x26` clear, a nonzero global `0x2412a8` enables the trigger predicate.
 * A true trigger clears metadata word `+0x20` and the latch, and suppresses advancement. Otherwise
 * target-mode state advances unless global mode is 28 and the level-stream-fade predicate is
 * true. With the latch already set, only that same mode-28 stream-fade condition clears it.
 *
 * The final `$v0` is zero on every path; callers must rely on metadata/callee side effects rather
 * than the exported Boolean type.
 */
int cameraUpdateTargetModeAdvanceGate_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int metadataIndex = *(short *)(cameraCtx + CAMERA_METADATA_INDEX);
    unsigned char *metadata = *(unsigned char **)(
        g_cameraModeMetadataRoot + metadataIndex * 0x20 + 0x1C);

    if (*(short *)(metadata + 0x26) == 0) {
        if (g_cameraAdvanceTriggerState != 0 &&
            cameraTargetModeHasAdvanceTrigger_Metropolis(cameraCtx)) {
            *(int *)(metadata + 0x20) = 0;
            *(short *)(metadata + 0x26) = 0;
            return 0;
        }
        if (g_currentGlobalMode != 28 ||
            !modeIsCurrentOrPendingLevelStreamFade_Metropolis())
            cameraAdvanceTargetModeState_Metropolis(cameraCtx);
    } else if (g_currentGlobalMode == 28 &&
               modeIsCurrentOrPendingLevelStreamFade_Metropolis()) {
        *(short *)(metadata + 0x26) = 0;
    }
    return 0;
}
