/* Unnamed per-player UI fade complement helper
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float g_uiFadeComplements[]; /* gp-relative 0x243800 */
extern int g_uiFadeModes[];         /* gp-relative 0x243810 */

/* func_0049F7F8  23 instructions
 * contract : (player index, progress) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player index is unchecked
 *
 * ## NAN IS PRESERVED RATHER THAN CLAMPED
 *
 * Retail first stores 1-progress, then separately clamps above 1 and below 0,
 * reloading between comparisons. Both ordered comparisons reject NaN, leaving
 * the original NaN in the array. Mode 2 is published in the return delay slot.
 */
void func_0049F7F8(int playerIndex, float progress)
{
    float *value = &g_uiFadeComplements[playerIndex];

    *value = 1.0f - progress;
    if (*value > 1.0f)
        *value = 1.0f;
    if (*value < 0.0f)
        *value = 0.0f;
    g_uiFadeModes[playerIndex] = 2;
}
