/* Public camera distance, height, clamp, and projection request setters
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void cameraUpdateForwardProjectionRequest_Metropolis(
    void *cameraCtx, const Vec4 *delta, float maximumAngle);                    /* 0x42f190 */

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern unsigned char g_playerViewBlocks[];   /* 0x2536d0, stride 0xb0 */

#define PCB_ACTIVE_CONTEXT    0x0050
#define CONTEXT_EXTERNAL_MODE 0x0086
#define CONTEXT_FOLLOW_STATE  0x0070

static unsigned char *cameraRequestContext(int playerIndex)
{
    return *(unsigned char **)(g_playerCameraBlocks + playerIndex * 0x460 +
                               PCB_ACTIVE_CONTEXT);
}

static unsigned char *cameraRequestState(int playerIndex)
{
    unsigned char *context = cameraRequestContext(playerIndex);
    if (*(short *)(context + CONTEXT_EXTERNAL_MODE) != 0) return 0;
    return *(unsigned char **)(context + CONTEXT_FOLLOW_STATE);
}

/* cameraRequestDistanceSpring  76 bytes / 19 instructions
 * contract : (int playerIndex, int copyToHold, float target, float rate) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The real lanes are `$4=playerIndex`, `$5=copyToHold`, `$f12=target`, `$f13=rate`; Ghidra's
 * source-order signature interleaves them incorrectly.
 */
void cameraRequestDistanceSpring_Metropolis(
    int playerIndex, int copyToHold, float target, float rate)
{
    unsigned char *state = cameraRequestState(playerIndex);
    if (state == 0) return;
    *(short *)(state + 0x1BC) = 1;
    *(float *)(state + 0x1C8) = rate;
    *(float *)(state + 0x1C0) = target;
    if (copyToHold) *(float *)(state + 0x1D8) = target;
}

/* cameraRequestDistanceOffset  68 bytes / 17 instructions
 * contract : (int playerIndex, float target, float rate) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
void cameraRequestDistanceOffset_Metropolis(int playerIndex, float target, float rate)
{
    unsigned char *state = cameraRequestState(playerIndex);
    if (state == 0) return;
    *(float *)(state + 0x1D4) = rate;
    *(short *)(state + 0x1BE) = 1;
    *(float *)(state + 0x1CC) = target;
}

/* cameraRequestHeightOffset  112 bytes / 28 instructions
 * contract : (int playerIndex, int relativeToCurrentHeight, float offset, float rate) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Relative mode follows `0x2536d0 + player*0xb0 -> +0x70` and adds its `+0x130` height. The
 * request rate is the independent `$f13` lane omitted from Ghidra's named inputs.
 */
void cameraRequestHeightOffset_Metropolis(
    int playerIndex, int relativeToCurrentHeight, float offset, float rate)
{
    unsigned char *state = cameraRequestState(playerIndex);
    if (state == 0) return;
    *(short *)(state + 0x15A) = 1;
    *(float *)(state + 0x138) = rate;
    if (relativeToCurrentHeight) {
        unsigned char *view = *(unsigned char **)(
            g_playerViewBlocks + playerIndex * 0xB0 + 0x70);
        *(float *)(state + 0x134) = *(float *)(view + 0x130) + offset;
    } else {
        *(float *)(state + 0x134) = offset;
    }
}

/* cameraSetDistanceClampVector  108 bytes / 27 instructions
 * contract : (int playerIndex, float x, float y, float z) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : -1.0 is a per-component retain sentinel
 *
 * All three values are independent `$f12/$f13/$f14` lanes. Each `-1.0` leaves its old component
 * untouched, so a literal clamp component of -1 cannot be requested through this API.
 */
void cameraSetDistanceClampVector_Metropolis(
    int playerIndex, float x, float y, float z)
{
    unsigned char *state = cameraRequestState(playerIndex);
    if (state == 0) return;
    if (x != -1.0f) *(float *)(state + 0x24C) = x;
    if (y != -1.0f) *(float *)(state + 0x250) = y;
    if (z != -1.0f) *(float *)(state + 0x254) = z;
}

/* cameraOrDistanceRequestFlags  88 bytes / 22 instructions
 * contract : (int playerIndex, int flags) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * `flags=-1` is special-cased to OR only bits three's low pair (`0x3`), not all bits.
 */
void cameraOrDistanceRequestFlags_Metropolis(int playerIndex, int flags)
{
    unsigned char *state = cameraRequestState(playerIndex);
    if (state == 0) return;
    *(unsigned int *)(state + 0x1F0) |= flags == -1 ? 3u : (unsigned int)flags;
}

/* cameraRequestForwardProjection  96 bytes / 24 instructions
 * contract : (int playerIndex, const Vec4 *delta, float requestScale,
 *             float maximumAngle) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Ghidra exposes only the scale and player index. Assembly also forwards `$5=delta` and moves
 * hidden `$f13` into the callee's `$f12` maximum-angle lane. A zero request scale suppresses both
 * the state write and projection update.
 */
void cameraRequestForwardProjection_Metropolis(
    int playerIndex, const Vec4 *delta, float requestScale, float maximumAngle)
{
    unsigned char *context = cameraRequestContext(playerIndex);
    unsigned char *state;
    if (*(short *)(context + CONTEXT_EXTERNAL_MODE) != 0 || requestScale == 0.0f) return;
    state = *(unsigned char **)(context + CONTEXT_FOLLOW_STATE);
    *(float *)(state + 0x1F4) = requestScale;
    cameraUpdateForwardProjectionRequest_Metropolis(context, delta, maximumAngle);
}
