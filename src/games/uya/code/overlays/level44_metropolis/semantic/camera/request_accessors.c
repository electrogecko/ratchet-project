/* Small camera request/context accessors
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern float g_cameraDistanceScaleByPlayer[]; /* 0x242508 */

#define PLAYER_CAMERA_STRIDE     0x0460
#define PCB_ACTIVE_CONTEXT      0x0050
#define PCB_AUX_CONTEXT         0x0124

#define CONTEXT_MODE_FLAG       0x007D
#define CONTEXT_MODE_STATE      0x007E
#define CONTEXT_EXTERNAL_MODE   0x0086
#define CONTEXT_FOLLOW_STATE    0x0070

#define STATE_FOLLOW_MODE       0x0010
#define STATE_SMOOTH_DIRTY      0x0159
#define STATE_MODE_BLEND_RATE_0 0x015C
#define STATE_MODE_BLEND_RATE_1 0x0160
#define STATE_MODE_TARGET_RATE_0 0x0164
#define STATE_MODE_TARGET_RATE_1 0x0168
#define STATE_COLLISION_TARGET  0x0204
#define STATE_COLLISION_RESET   0x0266

static unsigned char *cameraPlayerBlock(int playerIndex)
{
    return g_playerCameraBlocks + playerIndex * PLAYER_CAMERA_STRIDE;
}

static unsigned char *cameraWritableFollowState(int playerIndex)
{
    unsigned char *context = *(unsigned char **)(
        cameraPlayerBlock(playerIndex) + PCB_ACTIVE_CONTEXT);
    if (*(short *)(context + CONTEXT_EXTERNAL_MODE) != 0) return 0;
    return *(unsigned char **)(context + CONTEXT_FOLLOW_STATE);
}

/* cameraSetCollisionDistanceTarget  52 bytes / 13 instructions
 * contract : (int playerIndex, float target) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Ghidra reverses the mixed lanes and prints `(target,playerIndex)`. Assembly has player index in
 * `$4` and the target in `$f12`. Like the sibling setters, an external-mode short at context
 * `+0x86` suppresses the write.
 */
void cameraSetCollisionDistanceTarget_Metropolis(int playerIndex, float target)
{
    unsigned char *state = cameraWritableFollowState(playerIndex);
    if (state != 0) *(float *)(state + STATE_COLLISION_TARGET) = target;
}

/* cameraSetFollowModeShort  52 bytes / 13 instructions
 * contract : (int playerIndex, short mode) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
void cameraSetFollowModeShort_Metropolis(int playerIndex, short mode)
{
    unsigned char *state = cameraWritableFollowState(playerIndex);
    if (state != 0) *(short *)(state + STATE_FOLLOW_MODE) = mode;
}

/* cameraSetModeBlendRates  88 bytes / 22 instructions
 * contract : (int playerIndex, float rate0, float rate1) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : zero is a sentinel and cannot be requested through this setter
 *
 * `$f12/$f13` are independent rates; Ghidra exposes only the first named float. Each nonzero
 * input updates its own field, so either old value can be retained independently.
 */
void cameraSetModeBlendRates_Metropolis(int playerIndex, float rate0, float rate1)
{
    unsigned char *state = cameraWritableFollowState(playerIndex);
    if (state == 0) return;
    if (rate0 != 0.0f) *(float *)(state + STATE_MODE_BLEND_RATE_0) = rate0;
    if (rate1 != 0.0f) *(float *)(state + STATE_MODE_BLEND_RATE_1) = rate1;
}

/* cameraSetModeTargetRates  88 bytes / 22 instructions
 * contract : (int playerIndex, float rate0, float rate1) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : zero is a sentinel and cannot be requested through this setter
 */
void cameraSetModeTargetRates_Metropolis(int playerIndex, float rate0, float rate1)
{
    unsigned char *state = cameraWritableFollowState(playerIndex);
    if (state == 0) return;
    if (rate0 != 0.0f) *(float *)(state + STATE_MODE_TARGET_RATE_0) = rate0;
    if (rate1 != 0.0f) *(float *)(state + STATE_MODE_TARGET_RATE_1) = rate1;
}

/* cameraRequestCollisionDistanceReset  52 bytes / 13 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
void cameraRequestCollisionDistanceReset_Metropolis(int playerIndex)
{
    unsigned char *state = cameraWritableFollowState(playerIndex);
    if (state != 0) *(short *)(state + STATE_COLLISION_RESET) = 1;
}

/* cameraMarkSmoothingRequestDirty  52 bytes / 13 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
void cameraMarkSmoothingRequestDirty_Metropolis(int playerIndex)
{
    unsigned char *state = cameraWritableFollowState(playerIndex);
    if (state != 0) state[STATE_SMOOTH_DIRTY] = 1;
}

/* cameraSetDistanceScalePlayerIndex  20 bytes / 5 instructions
 * contract : (int playerIndex, float scale) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the historical name describes the table, but the stored value is demonstrably float
 *
 * The body is a single `swc1 $f12` into `0x242508[playerIndex]`. The previous helper notes called
 * this value a player-index source; the instruction proves it is a float scale and corrects that
 * field interpretation.
 */
void cameraSetDistanceScalePlayerIndex_Metropolis(int playerIndex, float scale)
{
    g_cameraDistanceScaleByPlayer[playerIndex] = scale;
}

/* cameraSetContextMode1AndClearFlag  44 bytes / 11 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
void cameraSetContextMode1AndClearFlag_Metropolis(int playerIndex)
{
    unsigned char *context = *(unsigned char **)(
        cameraPlayerBlock(playerIndex) + PCB_ACTIVE_CONTEXT);
    *(short *)(context + CONTEXT_MODE_STATE) = 1;
    context[CONTEXT_MODE_FLAG] = 0;
}

/* cameraClearPlayerAuxContextValue98  40 bytes / 10 instructions
 * contract : (int playerIndex) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 */
void cameraClearPlayerAuxContextValue98_Metropolis(int playerIndex)
{
    unsigned char *aux = *(unsigned char **)(
        cameraPlayerBlock(playerIndex) + PCB_AUX_CONTEXT);
    if (aux != 0) *(int *)(aux + 0x98) = 0;
}
