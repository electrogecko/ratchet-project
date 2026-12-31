/* shelf-compile-profile: g8_ps2eeas */

/* Unnamed numeric conversion and byte-flag helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

float func_003E7CF0(int sampleCount, float span)
{
    return -span / (float)(sampleCount - 1);
}