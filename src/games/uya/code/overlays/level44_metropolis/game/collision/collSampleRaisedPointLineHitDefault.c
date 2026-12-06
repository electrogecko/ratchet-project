/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

extern float collSampleRaisedPointLineHit_Metropolis(
    float zRaise, const float *point, unsigned int flags,
    const void *ignoreMoby);

float collSampleRaisedPointLineHitDefault_Metropolis(const float *point)
{
    return collSampleRaisedPointLineHit_Metropolis(0.5f, point, 32, 0);
}
