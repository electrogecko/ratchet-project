/* Queued camera height pulse and per-player callback list
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void cameraRequestHeightOffset_Metropolis(
    int playerIndex, int relativeToCurrentHeight, float offset, float rate);      /* 0x42ee18 */
extern float g_cameraPulseDecayRate_Metropolis;                                 /* %gp_rel -0x334 */

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern int g_cameraCallbackCounts[];         /* 0x247ec0 */
extern void (*g_cameraCallbacks[][16])(int); /* 0x253990, 0x40/player */

#define PULSE_RECORD 0x03F0

void cameraApplyQueuedHeightOffsetPulse_Metropolis(int playerIndex);
void cameraQueuePerPlayerCallback_Metropolis(
    int playerIndex, void (*callback)(int));
void func_00432C80(int playerIndex);

/* cameraQueueHeightOffsetPulse  68 bytes / 17 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Initializes the 20-byte record at player block `+0x3f0`: words 0/4/12 are zero, word 8 is
 * float 10000, and word 16 is the initial apply callback.
 */
void cameraQueueHeightOffsetPulse_Metropolis(int playerIndex)
{
    unsigned char *record =
        g_playerCameraBlocks + playerIndex * 0x460 + PULSE_RECORD;
    *(int *)(record + 0x04) = 0;
    *(int *)(record + 0x00) = 0;
    *(void (**)(int))(record + 0x10) = cameraApplyQueuedHeightOffsetPulse_Metropolis;
    *(float *)(record + 0x08) = 10000.0f;
    *(int *)(record + 0x0C) = 0;
}

/* cameraApplyQueuedHeightOffsetPulse  132 bytes / 33 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the pulse scalar is maintained by the separate callback at 0x432c80
 *
 * Nonzero player-block `+0x3fc` requests a relative height of `pulse*0.35` with hidden
 * `$f13=0.005`, then queues the decay callback at 0x432c80—not this apply function itself.
 */
void cameraApplyQueuedHeightOffsetPulse_Metropolis(int playerIndex)
{
    float pulse = *(float *)(
        g_playerCameraBlocks + playerIndex * 0x460 + PULSE_RECORD + 0x0C);
    if (pulse == 0.0f) return;
    cameraRequestHeightOffset_Metropolis(
        playerIndex, 1, pulse * 0.35f + 0.0f, 0.005f);
    cameraQueuePerPlayerCallback_Metropolis(
        playerIndex, func_00432C80);
}

/* func_00432C80  25 instructions
 * contract : (playerIndex) -> void; reset the pulse request and decay its scalar toward zero unless its latch was armed
 * confidence: high -- 0x460 stride, record offsets, 10000 write, latch branch, strict negative clamp, and final clears are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00432C80(int playerIndex)
{
    unsigned char *record =
        g_playerCameraBlocks + playerIndex * 0x460 + PULSE_RECORD;

    *(float *)(record + 0x08) = 10000.0f;
    if (*(int *)(record + 0x04) != 0) {
        *(int *)(record + 0x04) = 0;
    } else {
        float pulse = *(float *)(record + 0x0C) -
            g_cameraPulseDecayRate_Metropolis;
        *(float *)(record + 0x0C) = pulse;
        if (pulse < 0.0f)
            *(float *)(record + 0x0C) = 0.0f;
    }
    *(int *)(record + 0x00) = 0;
}

/* cameraQueuePerPlayerCallback  136 bytes / 34 instructions
 * contract : (int playerIndex, void (*callback)(int)) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative callback counts write before the player's callback array
 *
 * Counts at least 16 are rejected. Existing entries are deduplicated, but there is no lower-bound
 * check: a negative count skips the scan and is used directly as the append index.
 */
void cameraQueuePerPlayerCallback_Metropolis(
    int playerIndex, void (*callback)(int))
{
    int count = g_cameraCallbackCounts[playerIndex];
    int i;
    if (count >= 16) return;
    for (i = 0; i < count; ++i) {
        if (g_cameraCallbacks[playerIndex][i] == callback) return;
    }
    count = g_cameraCallbackCounts[playerIndex];
    g_cameraCallbackCounts[playerIndex] = count + 1;
    g_cameraCallbacks[playerIndex][count] = callback;
}

/* cameraRunPerPlayerCallbacks  164 bytes / 41 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callbacks may extend the same list while it is being run
 *
 * The loop reloads the count after every callback. Consequently a callback appended during this
 * pass can run in the same pass. Only the count is cleared afterward; pointer slots remain stale.
 */
void cameraRunPerPlayerCallbacks_Metropolis(int playerIndex)
{
    int i = 0;
    while (i < g_cameraCallbackCounts[playerIndex]) {
        void (*callback)(int) = g_cameraCallbacks[playerIndex][i];
        ++i;
        callback(playerIndex);
    }
    g_cameraCallbackCounts[playerIndex] = 0;
}
