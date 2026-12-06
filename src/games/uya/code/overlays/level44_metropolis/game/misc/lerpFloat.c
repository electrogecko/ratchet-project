/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

float lerpFloat_Metropolis(float a, float b, float t) {
    return a + (b - a) * t;
}
