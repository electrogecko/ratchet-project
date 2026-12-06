/* shelf-compile-profile: sony991111_g8_o1 */

#include "uya_overlay_types.h"

extern float vecDot3_Metropolis(const float *a, const float *b);

int effect109dGroupChooseVectorSide_Metropolis(const float *a, const float *b)
{
    if (!(0.0f > vecDot3_Metropolis(a, b))) {
        return -1;
    }
    return 1;
}
