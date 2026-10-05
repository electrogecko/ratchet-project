/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

extern float collSampleRaisedPointLineHit_Metropolis(
    float zRaise, const float *point, unsigned int flags,
    const void *ignoreMoby);

float collSampleRaisedPointLineHitDefault_Metropolis(
    float zRaise, const float *point, unsigned int flags,
    const void *ignoreMoby)
{
    return collSampleRaisedPointLineHit_Metropolis(zRaise, point, flags, ignoreMoby);
}
