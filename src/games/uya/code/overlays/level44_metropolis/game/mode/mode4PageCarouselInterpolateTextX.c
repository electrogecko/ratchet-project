/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

int mode4PageCarouselInterpolateTextX_Metropolis(float start, float end, float t)
{
    return (int)(start * t + (end - start) * (t * t));
}
