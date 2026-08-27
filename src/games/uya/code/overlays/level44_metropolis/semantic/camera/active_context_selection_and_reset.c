/* Camera-context candidate policy, selection tournament, and default reset
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef int (*CameraCandidateCallback)(void *candidate, void *active);
typedef void (*CameraContextCallback)(void *context);

typedef struct CameraModeCallbacks {
    int modeId;                           /* +0x00 */
    CameraCandidateCallback canReplace;  /* +0x04 */
    CameraContextCallback reset;         /* +0x08 */
    CameraContextCallback pipeline;      /* +0x0c */
    CameraContextCallback update;        /* +0x10 */
} CameraModeCallbacks;

extern int spawnPointTransformLocalVector_Metropolis(
    const Vec4 *anchor, int index, int flags);                        /* 0x474628 */
extern void cameraDispatchModeUpdateCallback_Metropolis(void *cameraCtx); /* 0x43a990 */
extern void cameraActivateContext_Metropolis(void *cameraCtx, int arg);   /* 0x43a4d0 */
extern void metropolisRecoveredDirectCall_0043a3b0(
    int playerIndex, void *cameraCtx);                                /* 0x43a3b0 */
extern void cameraRunPerPlayerCallbacks_Metropolis(int playerIndex);  /* 0x43a0c0 */

extern unsigned char *vaGetMissionDef_Metropolis(int playerIndex);   /* 0x4dfbe8 -- player */
extern void playerSnapshotNetworkState_Metropolis(void *player);     /* 0x4fec88 */
extern void *cameraFindPlayerContextByMode_Metropolis(
    int playerIndex, short mode);                                    /* 0x43a168 */
extern void cameraUpdatePerPlayerViewSmoothing_Metropolis(
    int playerIndex, int enabled);                                   /* 0x43bac0 */
extern void cameraDispatchModeResetCallback_Metropolis(void *cameraCtx); /* 0x43a488 */
extern void cameraRefreshPlayerViewMatrices_Metropolis(int playerIndex); /* 0x439fa0 */
extern void cameraResetProjectionScaleController_Metropolis(int playerIndex); /* 0x439c38 */

extern unsigned char g_playerCameraBlocks[];  /* 0x24a040, stride 0x460 */
extern unsigned char g_cameraContextPools[];  /* 0x24b2d0, 0x2100/player */
extern unsigned char g_contextAvailability[]; /* 0x255c50, 0x30/player */
extern CameraModeCallbacks g_cameraModeTable[]; /* 0x3bc280, stride 20 */
extern unsigned char *g_cameraModeMetadataRoot; /* 0x247ed0 -- pointer */
extern unsigned char g_cameraDefaultStateBuffers[]; /* 0x253e50, 0x780/player */
extern void *g_beginMoby;                     /* gp+0x49c */
extern unsigned char *g_cameraInputState;     /* 0x2412e4 -- pointer */

#define CAMERA_POSITION       0x0030
#define CAMERA_STATE          0x0070
#define CAMERA_POLICY         0x0074
#define CAMERA_PRIORITY       0x007C
#define CAMERA_FLAG           0x007D
#define CAMERA_MODE_STATE     0x007E
#define CAMERA_METADATA_INDEX 0x0084
#define CAMERA_EXTERNAL_MODE  0x0086
#define CAMERA_TABLE_INDEX    0x008C
#define CAMERA_ACTIVE_MARKER  0x008E

/* cameraCandidateCanReplaceActive  106 instructions
 * contract : (int playerIndex, void *candidateCtx, void *activeCtx) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : policy meanings are structural; callback and branch behavior is exact
 *
 * ## CALLBACK RETURNS OTHER THAN -1/1 DO NOT DECIDE
 *
 * Priority byte `+0x7c` must first be nonzero. Optional mode-table callback `+0x04` can force
 * rejection with exactly -1 or acceptance with exactly one; all other values fall through.
 * Policies zero, one, and two use ordinary priority replacement, with one/two additionally
 * requiring candidate flag `+0x7d`. A null active context or nonzero active state `+0x7e` lets
 * the candidate win; otherwise candidate priority must be strictly greater.
 *
 * Policy four applies the same active-priority precheck and then calls the metadata `+0x0c`
 * spawn predicate against player anchor `+0x190`, with hidden `$6=0`. Policy seven first requires
 * candidate external mode `+0x86` to equal block word `+0x24c`. It then dereferences active
 * without a null check; when active state is nonzero or candidate priority is greater, the result
 * is true only if candidate external mode is not three. Policies three, five, six, and out-of-
 * range values reject.
 */
int cameraCandidateCanReplaceActive_Metropolis(
    int playerIndex, void *candidateCtxPtr, void *activeCtxPtr)
{
    unsigned char *candidate = (unsigned char *)candidateCtxPtr;
    unsigned char *active = (unsigned char *)activeCtxPtr;
    CameraModeCallbacks *callbacks;
    int forced;
    unsigned int policy;

    if (candidate[CAMERA_PRIORITY] == 0) return 0;
    callbacks = &g_cameraModeTable[*(short *)(candidate + CAMERA_TABLE_INDEX)];
    if (callbacks->canReplace != 0) {
        forced = callbacks->canReplace(candidate, active);
        if (forced == -1) return 0;
        if (forced == 1) return 1;
    }

    policy = *(unsigned int *)(candidate + CAMERA_POLICY);
    if (policy == 1 || policy == 2) {
        if (candidate[CAMERA_FLAG] == 0) return 0;
        policy = 0;
    }
    if (policy == 0) {
        if (active == 0) return 1;
        if (*(short *)(active + CAMERA_MODE_STATE) != 0) return 1;
        return active[CAMERA_PRIORITY] < candidate[CAMERA_PRIORITY];
    }
    if (policy == 4) {
        int metadataIndex;
        unsigned char *metadata;
        unsigned char *block;
        if (active != 0 && *(short *)(active + CAMERA_MODE_STATE) == 0 &&
            candidate[CAMERA_PRIORITY] <= active[CAMERA_PRIORITY]) return 0;
        metadataIndex = *(short *)(candidate + CAMERA_METADATA_INDEX);
        metadata = *(unsigned char **)(
            g_cameraModeMetadataRoot + metadataIndex * 0x20 + 0x1C);
        block = g_playerCameraBlocks + playerIndex * 0x460;
        return spawnPointTransformLocalVector_Metropolis(
            (const Vec4 *)(block + 0x190), *(int *)(metadata + 0x0C), 0) != 0;
    }
    if (policy == 7) {
        unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
        short mode = *(short *)(candidate + CAMERA_EXTERNAL_MODE);
        if ((int)mode != *(int *)(block + 0x24C)) return 0;
        if (*(short *)(active + CAMERA_MODE_STATE) != 0 ||
            active[CAMERA_PRIORITY] < candidate[CAMERA_PRIORITY])
            return mode != 3;
    }
    return 0;
}

/* cameraSelectAndUpdateActiveContext  84 instructions
 * contract : (int playerIndex) -> -1
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : recovered direct call at 0x43a3b0 remains unnamed
 *
 * Dispatches the current active context's update callback, then runs a 48-record sequential
 * tournament over the player's context pool. Availability bytes at `0x255c50+player*0x30` gate
 * candidates; the current active record is skipped. Every accepted candidate becomes the active
 * comparator for later records. If any replacement occurred, only the final winner is activated
 * with integer argument zero.
 *
 * Retail snapshots the winner's mode-table `+0x0c` callback before the recovered direct call,
 * then invokes that callback if nonnull. Position XYZ is copied to context `+0x64..+0x6c` (W is
 * not copied), queued per-player callbacks run, and `$v0` is always -1.
 */
int cameraSelectAndUpdateActiveContext_Metropolis(int playerIndex)
{
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    unsigned char *active = *(unsigned char **)(block + 0x50);
    unsigned char *candidate = g_cameraContextPools + playerIndex * 0x2100;
    unsigned char *availability = g_contextAvailability + playerIndex * 0x30;
    int changed = 0;
    int i;
    CameraContextCallback pipeline;

    cameraDispatchModeUpdateCallback_Metropolis(active);
    for (i = 0; i < 48; ++i, candidate += 0xB0) {
        if (availability[i] != 0 && candidate != active &&
            cameraCandidateCanReplaceActive_Metropolis(playerIndex, candidate, active)) {
            active = candidate;
            changed = 1;
        }
    }
    if (changed) cameraActivateContext_Metropolis(active, 0);

    pipeline = g_cameraModeTable[*(short *)(active + CAMERA_TABLE_INDEX)].pipeline;
    metropolisRecoveredDirectCall_0043a3b0(playerIndex, active);
    if (pipeline != 0) pipeline(active);
    *(float *)(active + 0x64) = *(float *)(active + 0x30);
    *(float *)(active + 0x68) = *(float *)(active + 0x34);
    *(float *)(active + 0x6C) = *(float *)(active + 0x38);
    cameraRunPerPlayerCallbacks_Metropolis(playerIndex);
    return -1;
}

/* cameraResetPlayerToDefaultContext  83 instructions
 * contract : (int playerIndex, int clearOverrideCounter) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : begin-moby global address is gp-relative; descriptive name follows export symbol
 *
 * The mislabelled mission helper returns the player. With player `+0x2530` nonzero, retail calls
 * `playerSnapshotNetworkState(player)`; otherwise it stores the begin-moby pointer at block
 * `+0x240` and camera-input pointer at `+0x284`. Any old active context has `+0x8e/+0x7d/+0x7e`
 * cleared before mode-zero lookup.
 *
 * The mode-zero context becomes block `+0x50`, gets active marker one, state pointer
 * `0x253e50+player*0x780`, and flag `+0x7d` zero. Transition short `+0x2a0` is cleared. Optional
 * input two clears block word `+0x454`. After reset dispatch and view refresh, context position
 * is copied to block `+0x00` and back into context previous-position XYZ `+0x64`; block anchor XYZ
 * `+0x190` is copied to `+0x60`. Projection reset runs last.
 */
void cameraResetPlayerToDefaultContext_Metropolis(
    int playerIndex, int clearOverrideCounter)
{
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    unsigned char *player = vaGetMissionDef_Metropolis(playerIndex);
    unsigned char *active;

    if (*(int *)(player + 0x2530) != 0) {
        playerSnapshotNetworkState_Metropolis(player);
    } else {
        *(void **)(block + 0x240) = g_beginMoby;
        *(unsigned char **)(block + 0x284) = g_cameraInputState;
    }

    active = *(unsigned char **)(block + 0x50);
    if (active != 0) {
        *(short *)(active + CAMERA_ACTIVE_MARKER) = 0;
        active[CAMERA_FLAG] = 0;
        *(short *)(active + CAMERA_MODE_STATE) = 0;
    }

    active = (unsigned char *)cameraFindPlayerContextByMode_Metropolis(playerIndex, 0);
    *(unsigned char **)(block + 0x50) = active;
    *(short *)(active + CAMERA_ACTIVE_MARKER) = 1;
    *(unsigned char **)(active + CAMERA_STATE) =
        g_cameraDefaultStateBuffers + playerIndex * 0x780;
    active[CAMERA_FLAG] = 0;
    *(short *)(block + 0x2A0) = 0;
    cameraUpdatePerPlayerViewSmoothing_Metropolis(playerIndex, 1);
    if (clearOverrideCounter) *(int *)(block + 0x454) = 0;
    cameraDispatchModeResetCallback_Metropolis(active);
    cameraRefreshPlayerViewMatrices_Metropolis(playerIndex);

    active = *(unsigned char **)(block + 0x50);
    *(Vec4 *)(block + 0x00) = *(Vec4 *)(active + CAMERA_POSITION);
    *(float *)(active + 0x64) = *(float *)(block + 0x00);
    *(float *)(active + 0x68) = *(float *)(block + 0x04);
    *(float *)(active + 0x6C) = *(float *)(block + 0x08);
    *(float *)(block + 0x60) = *(float *)(block + 0x190);
    *(float *)(block + 0x64) = *(float *)(block + 0x194);
    *(float *)(block + 0x68) = *(float *)(block + 0x198);
    cameraResetProjectionScaleController_Metropolis(playerIndex);
}
