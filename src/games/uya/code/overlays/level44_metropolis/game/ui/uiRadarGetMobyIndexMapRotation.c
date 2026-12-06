/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

extern float uiRadarGetMobyMapRotation_Metropolis(int);

float uiRadarGetMobyIndexMapRotation_Metropolis(int arg0)
{
    float var_f0;

    var_f0 = 0.0f;
    if (arg0 >= 0) {
        var_f0 = uiRadarGetMobyMapRotation_Metropolis(*(int *)0x2485DC + (arg0 << 8));
    }
    return var_f0;
}
