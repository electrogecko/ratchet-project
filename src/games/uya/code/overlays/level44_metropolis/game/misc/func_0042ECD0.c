/* shelf-compile-profile: g8_ps2eeas */

/* Unnamed camera-owner, integer-step, and history-ring helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_playerCameraBlocks[];
 /* 0x24a040, stride 0x460 */
extern unsigned char *g_cameraTargetModeTable;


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