/* Scripted-camera context lookup and lightweight parameter setters
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern unsigned char g_playerCameraBlocks[]; /* 0x24a040, stride 0x460 */
extern unsigned char g_cameraContextPools[]; /* 0x24b2d0, stride 0x2100/player */

#define PCB_ACTIVE_CONTEXT 0x0050
#define CONTEXT_STATE      0x0070
#define CONTEXT_MODE       0x0086

/* cameraFindPlayerContextByMode  64 bytes / 16 instructions
 * contract : (int playerIndex, short mode) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Searches exactly 48 records at `0x24b2d0 + player*0x2100`, stride 0xb0. The first matching
 * signed short at `+0x86` wins; no match returns null.
 */
void *cameraFindPlayerContextByMode_Metropolis(int playerIndex, short mode)
{
    unsigned char *context = g_cameraContextPools + playerIndex * 0x2100;
    int i;
    for (i = 0; i < 48; ++i, context += 0xB0) {
        if (*(short *)(context + CONTEXT_MODE) == mode) return context;
    }
    return 0;
}

static unsigned char *cameraScriptedState(int playerIndex)
{
    unsigned char *active = *(unsigned char **)(
        g_playerCameraBlocks + playerIndex * 0x460 + PCB_ACTIVE_CONTEXT);
    unsigned char *context;
    if (*(short *)(active + CONTEXT_MODE) == 5) context = active;
    else context = (unsigned char *)cameraFindPlayerContextByMode_Metropolis(playerIndex, 5);
    /* Retail trusts both active and searched context pointers. */
    return *(unsigned char **)(context + CONTEXT_STATE);
}

/* cameraSetScriptedModeStartVector  108 bytes / 27 instructions
 * contract : (int playerIndex, const Vec4 *start) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a missing mode-five context is dereferenced
 */
void cameraSetScriptedModeStartVector_Metropolis(
    int playerIndex, const Vec4 *start)
{
    *(Vec4 *)(cameraScriptedState(playerIndex) + 0x80) = *start;
}

/* cameraSetScriptedModeEndVector  108 bytes / 27 instructions
 * contract : (int playerIndex, const Vec4 *end) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a missing mode-five context is dereferenced
 */
void cameraSetScriptedModeEndVector_Metropolis(
    int playerIndex, const Vec4 *end)
{
    *(Vec4 *)(cameraScriptedState(playerIndex) + 0x90) = *end;
}

/* cameraSetScriptedModeBlendParams  124 bytes / 31 instructions
 * contract : (int playerIndex, float rateA, float rateB) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a missing mode-five context is dereferenced
 *
 * `$4` carries player index while `$f12/$f13` carry the two rates. Ghidra names the first float
 * but misorders the integer lane and represents the second only as `in_f13`.
 */
void cameraSetScriptedModeBlendParams_Metropolis(
    int playerIndex, float rateA, float rateB)
{
    unsigned char *state = cameraScriptedState(playerIndex);
    *(float *)(state + 0x128) = rateB;
    *(float *)(state + 0x124) = rateA;
}
