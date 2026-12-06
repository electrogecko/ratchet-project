/* Camera transition seeding and direct/timed state preparation
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void vecNormalizeToLength_Metropolis(
    Vec4 *out, const Vec4 *in, float length);                          /* 0x4521a0 */
extern void cameraSolveTransitionAngles_Metropolis(
    void *outState, const Vec4 *target, const Vec4 *anchor,
    const Vec4 *axis0, const Vec4 *axis1, const Vec4 *axis2);          /* 0x43ab28 */
extern void quatFromMatrix3x3_Metropolis(Vec4 *out, const void *matrix); /* 0x47a228 */
extern void cameraSnapshotTransitionStartVectors_Metropolis(int playerIndex); /* 0x43adf8 */
extern void cameraRestoreTransitionStartVectors_Metropolis(int playerIndex);  /* 0x43ae50 */

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */

#define CAMERA_POSITION 0x0030
#define CAMERA_PLAYER   0x0094

/* cameraSeedTransitionFromActiveCamera  53 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : active-camera pointer at block `+0x240` is trusted without a null check
 *
 * Normalizes three basis vectors at active-camera `+0xc0/+0xd0/+0xe0` to length one. Axis zero
 * is stored at player block `+0x330`, axis two at `+0x340`; axis one is used only as an argument.
 * The angle solver receives six integer-lane pointers: output `+0x310`, target `+0x360`, anchor
 * `+0x190`, then all three normalized axes in `$7/$8/$9`. Ghidra omitted `$8/$9`.
 * After solving, backup quaternion/vector `+0x370` is copied to `+0x350`.
 */
void cameraSeedTransitionFromActiveCamera_Metropolis(int playerIndex)
{
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    unsigned char *activeCamera = *(unsigned char **)(block + 0x240);
    Vec4 axis0;
    Vec4 axis1;
    Vec4 axis2;

    vecNormalizeToLength_Metropolis(
        &axis0, (const Vec4 *)(activeCamera + 0xC0), 1.0f);
    vecNormalizeToLength_Metropolis(
        &axis1, (const Vec4 *)(activeCamera + 0xD0), 1.0f);
    vecNormalizeToLength_Metropolis(
        &axis2, (const Vec4 *)(activeCamera + 0xE0), 1.0f);
    *(Vec4 *)(block + 0x330) = axis0;
    *(Vec4 *)(block + 0x340) = axis2;
    cameraSolveTransitionAngles_Metropolis(
        block + 0x310, (const Vec4 *)(block + 0x360),
        (const Vec4 *)(block + 0x190), &axis0, &axis1, &axis2);
    *(Vec4 *)(block + 0x350) = *(Vec4 *)(block + 0x370);
}

/* cameraPrepareContextTransition  136 instructions
 * contract : (void *cameraCtx) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : selector meanings are structural; pointer chains are trusted
 *
 * ## ONLY SELECTOR TWO CALLS THE ACTIVE-CAMERA SEEDER
 *
 * Ghidra's gotos make `cameraSeedTransitionFromActiveCamera` appear broadly unconditional.
 * Assembly calls it only for selector byte `block+0x2a3 == 2`, whether transition short `+0x2a0`
 * was one or not. Selector zero, one, and other nonzero values take distinct paths below.
 *
 * With state one, selector zero snapshots context position to `+0x2f0` and its orientation to
 * `+0x300`. Selector two snapshots them to `+0x360/+0x370` before seeding. Other selectors
 * normalize the active-camera basis, solve from context and active-context positions into
 * `+0x310`, snapshot context orientation at `+0x350`, then copy it to `+0x370`.
 *
 * With state not one, selector two snapshots existing transition starts then seeds; selector one
 * snapshots and copies `+0x370` to `+0x350`; selector zero restores prior starts; other values do
 * neither. Every path finishes by setting state short to three and copying selector to `+0x2a2`.
 * Selector zero shifts direct-blend values and quads into their live fields. Nonzero selectors
 * increment count `+0x324`, copy it to `+0x31c`, and store its reciprocal at `+0x320` without an
 * overflow/zero guard.
 */
void cameraPrepareContextTransition_Metropolis(void *cameraCtxPtr)
{
    unsigned char *cameraCtx = (unsigned char *)cameraCtxPtr;
    int playerIndex = *(int *)(cameraCtx + CAMERA_PLAYER);
    unsigned char *block = g_playerCameraBlocks + playerIndex * 0x460;
    unsigned char *header = block + 0x2A0;
    unsigned char selector = header[3];

    if (*(short *)(header + 0x00) == 1) {
        if (selector == 0) {
            *(Vec4 *)(block + 0x2F0) = *(Vec4 *)(cameraCtx + CAMERA_POSITION);
            quatFromMatrix3x3_Metropolis((Vec4 *)(block + 0x300), cameraCtx);
        } else if (selector == 2) {
            *(Vec4 *)(block + 0x360) = *(Vec4 *)(cameraCtx + CAMERA_POSITION);
            quatFromMatrix3x3_Metropolis((Vec4 *)(block + 0x370), cameraCtx);
            cameraSeedTransitionFromActiveCamera_Metropolis(playerIndex);
        } else {
            unsigned char *activeCamera = *(unsigned char **)(block + 0x240);
            unsigned char *activeContext = *(unsigned char **)(block + 0x50);
            Vec4 axis0;
            Vec4 axis1;
            Vec4 axis2;
            vecNormalizeToLength_Metropolis(
                &axis0, (const Vec4 *)(activeCamera + 0xC0), 1.0f);
            vecNormalizeToLength_Metropolis(
                &axis1, (const Vec4 *)(activeCamera + 0xD0), 1.0f);
            vecNormalizeToLength_Metropolis(
                &axis2, (const Vec4 *)(activeCamera + 0xE0), 1.0f);
            cameraSolveTransitionAngles_Metropolis(
                block + 0x310, (const Vec4 *)(cameraCtx + CAMERA_POSITION),
                (const Vec4 *)(activeContext + CAMERA_POSITION),
                &axis0, &axis1, &axis2);
            quatFromMatrix3x3_Metropolis((Vec4 *)(block + 0x350), cameraCtx);
            *(Vec4 *)(block + 0x370) = *(Vec4 *)(block + 0x350);
        }
    } else {
        if (selector == 2) {
            cameraSnapshotTransitionStartVectors_Metropolis(playerIndex);
            cameraSeedTransitionFromActiveCamera_Metropolis(playerIndex);
        } else if (selector == 1) {
            cameraSnapshotTransitionStartVectors_Metropolis(playerIndex);
            *(Vec4 *)(block + 0x350) = *(Vec4 *)(block + 0x370);
        } else if (selector == 0) {
            cameraRestoreTransitionStartVectors_Metropolis(playerIndex);
        }
    }

    selector = header[3];
    *(short *)(header + 0x00) = 3;
    header[2] = selector;
    if (selector == 0) {
        *(float *)(block + 0x2C0) = *(float *)(block + 0x2CC);
        *(float *)(block + 0x2C4) = *(float *)(block + 0x2C8);
        *(int *)(block + 0x2CC) = 0;
        *(Vec4 *)(block + 0x2E0) = *(Vec4 *)(block + 0x2F0);
        *(float *)(block + 0x2B0) = *(float *)(block + 0x2BC);
        *(int *)(block + 0x2BC) = 0;
        *(float *)(block + 0x2B4) = *(float *)(block + 0x2B8);
        *(Vec4 *)(block + 0x2D0) = *(Vec4 *)(block + 0x300);
    } else {
        int count = *(int *)(block + 0x324) + 1;
        *(int *)(block + 0x324) = count;
        *(int *)(block + 0x31C) = count;
        *(float *)(block + 0x320) = 1.0f / (float)count;
    }
}
