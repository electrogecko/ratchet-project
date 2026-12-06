/* shelf-compile-profile: sony991111_g8_o2 */

#include "uya_overlay_types.h"

int lerpIntRound_Metropolis(int a, int b, float t)
{
    return a + (int)((b - a) * t);
}
