/* Unnamed camera-owner, integer-step, and history-ring helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern unsigned char *g_cameraTargetModeTable; /* 0x247ed0, stride 0x20 */

/* func_0042EC80  20 instructions
 * contract : (owner object) -> -1 if camera is unavailable, 1 if released, else 0
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : owner +0x94 is an unchecked view index and all pointer links are trusted
 *
 * ## UNAVAILABLE AND NOT-OWNER ARE DISTINCT RESULTS
 *
 * A nonzero camera short +0x86 returns -1 without following +0x70. Otherwise
 * request owner +0x260 is cleared only when it is exactly the input object.
 */
int func_0042EC80(unsigned char *owner)
{
    int viewIndex = *(int *)(owner + 0x94);
    unsigned char *block = g_playerCameraBlocks + viewIndex * 0x460;
    unsigned char *cameraCtx = *(unsigned char **)(block + 0x50);
    unsigned char *request;

    if (*(short *)(cameraCtx + 0x86) != 0)
        return -1;
    request = *(unsigned char **)(cameraCtx + 0x70);
    if (*(unsigned char **)(request + 0x260) != owner)
        return 0;
    *(void **)(request + 0x260) = 0;
    return 1;
}

/* func_0042ECD0  41 instructions
 * contract : (candidate owner) -> -1 unavailable, 1 accepted/already owner, else 0
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : view/mode indices and both levels of priority pointers are unchecked
 *
 * ## A HIGHER UNSIGNED MODE PRIORITY CAN STEAL THE REQUEST
 *
 * Empty ownership accepts immediately, and the current owner is idempotently
 * accepted. Otherwise mode short +0x84 selects a 0x20-byte table entry whose
 * +0x1c pointer supplies priority byte +0x1c. Only strictly higher priority
 * replaces the existing owner, in a branch-likely delay slot.
 */
int func_0042ECD0(unsigned char *candidate)
{
    int viewIndex = *(int *)(candidate + 0x94);
    unsigned char *block = g_playerCameraBlocks + viewIndex * 0x460;
    unsigned char *cameraCtx = *(unsigned char **)(block + 0x50);
    unsigned char *request;
    unsigned char *current;

    if (*(short *)(cameraCtx + 0x86) != 0)
        return -1;
    request = *(unsigned char **)(cameraCtx + 0x70);
    current = *(unsigned char **)(request + 0x260);
    if (current == 0) {
        *(unsigned char **)(request + 0x260) = candidate;
        return 1;
    }
    if (current == candidate)
        return 1;
    {
        short currentMode = *(short *)(current + 0x84);
        short candidateMode = *(short *)(candidate + 0x84);
        unsigned char *currentDef =
            *(unsigned char **)(g_cameraTargetModeTable + currentMode * 0x20 + 0x1C);
        unsigned char *candidateDef =
            *(unsigned char **)(g_cameraTargetModeTable + candidateMode * 0x20 + 0x1C);
        if (currentDef[0x1C] < candidateDef[0x1C]) {
            *(unsigned char **)(request + 0x260) = candidate;
            return 1;
        }
    }
    return 0;
}

/* func_00477D88  20 instructions
 * contract : (current, target, maximum step) -> absolute integer residual as float
 * confidence: high
 * matchable: NO -- retail uses trapping `neg` in a branch-likely delay slot
 * hazard: absolute-value negation traps when the residual is INT_MIN
 * reach: caller range constraints have not been audited; reach remains unproven
 * risks    : signed subtraction and negation preserve retail wrap behavior at integer extremes
 *
 * ## THE STATE UPDATE IS INTEGER; ONLY THE RESIDUAL BECOMES FLOAT
 *
 * The target delta is clamped to [-maximumStep,+maximumStep], added to the
 * pointed state, and the absolute target residual is converted to float.
 */
float func_00477D88(int *current, int target, int maximumStep)
{
    int delta = target - *current;
    int applied;
    int residual;

    if (delta > maximumStep)
        applied = maximumStep;
    else if (delta < -maximumStep)
        applied = -maximumStep;
    else
        applied = delta;

    *current += applied;
    residual = target - *current;
    if (residual <= 0)
        residual = -residual;
    return (float)residual;
}

/* func_004F5668  20 instructions
 * contract : (history owner, requested lookback) -> selected float sample
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative requested/available counts can produce a negative remainder and under-read
 *
 * ## GHIDRA DROPPED THE FLOAT RETURN
 *
 * The lookback is signed-min-clamped first to 31 and then to available count
 * +0x2344. Retail computes a signed C-style remainder after adding 31, so this
 * is not an unsigned ring mask when malformed negative state reaches it.
 */
float func_004F5668(unsigned char *owner, int requestedLookback)
{
    int lookback = requestedLookback < 32 ? requestedLookback : 31;
    int available = *(int *)(owner + 0x2344);
    int cursor;
    int index;

    if (available < lookback)
        lookback = available;
    cursor = *(int *)(owner + 0x2340) - lookback;
    index = (cursor + 31) % 32;
    return *(float *)(owner + 0x1FC0 + index * 4);
}
