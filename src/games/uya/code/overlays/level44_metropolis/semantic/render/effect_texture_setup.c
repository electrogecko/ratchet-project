/* Render effect-texture packet setup wrapper (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct RenderEffectQword {
    unsigned long long lo;
    unsigned long long hi;
} RenderEffectQword;

extern void vaSetupEffectTex_Metropolis(
    unsigned char *packet, unsigned long long key,
    int clampIndex, long long extra);                                     /* 0x44faa0 */

/* renderSetupEffectTexture80  148 bytes / 37 instructions
 * contract : (packet,key,fillWord,pairs,qwords,clampIndex) -> void; initializes texture state and overlays four vertex records
 * confidence: high -- six-register ABI, nested argument remap, four-iteration loop, offsets, lwc1/swc1 copies, and lq/sq copies are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : Ghidra exposed only four public arguments and mistyped raw pair words as floats
 *
 * ## THE PUBLIC SIXTH ARGUMENT BECOMES THE NESTED THIRD ARGUMENT
 *
 * The setup call is `vaSetupEffectTex(packet, key, clampIndex, 0x80)`: original `$t1` is moved
 * into `$a2`, while the wrapper's original `$a2`, `$a3`, and `$t0` remain the fill word, pair
 * source, and qword source used afterward. Ghidra omitted `$t0/$t1` and consequently obscured this
 * remapping.
 *
 * Four iterations copy qwords to packet +0x00..0x3f with `lq`/`sq`, repeat fillWord at
 * +0x40..0x4c, and copy four two-word pairs to +0x50..0x6c. Pair bits travel through
 * `lwc1`/`swc1` without floating arithmetic; they must not be numerically converted.
 */
void renderSetupEffectTexture80_Metropolis(
    unsigned char *packet, unsigned long long key, unsigned int fillWord,
    const unsigned int pairs[8], const RenderEffectQword qwords[4],
    int clampIndex)
{
    int i;

    vaSetupEffectTex_Metropolis(packet, key, clampIndex, 0x80);
    for (i = 0; i < 4; ++i) {
        *(RenderEffectQword *)(packet + i * 0x10) = qwords[i];
        *(unsigned int *)(packet + 0x40 + i * 4) = fillWord;
        *(unsigned int *)(packet + 0x50 + i * 8) = pairs[i * 2];
        *(unsigned int *)(packet + 0x54 + i * 8) = pairs[i * 2 + 1];
    }
}
