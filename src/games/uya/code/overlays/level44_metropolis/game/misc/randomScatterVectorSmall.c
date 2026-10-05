/* shelf-compile-profile: opt_stack */
/* Subsystem: misc | Shelf: randomScatterVectorSmall */

#include "uya_overlay_types.h"

extern float randomFloatRange_Metropolis(float minimum, float maximum);
extern float randomAngleRadians_Metropolis(void);
extern float vaFastCosf_Metropolis(float angle);
extern float vaFastSinf_Metropolis(float angle);

void randomScatterVectorSmall_Metropolis(
    float minimumRadius, float maximumRadius, float *out)
{
    float radius = randomFloatRange_Metropolis(minimumRadius, maximumRadius);
    float angleA = randomAngleRadians_Metropolis();
    float angleB = randomAngleRadians_Metropolis();
    float cosA = vaFastCosf_Metropolis(angleA);
    float sinB = vaFastSinf_Metropolis(angleB);
    float sinA;

    out[0] = cosA * sinB * radius;
    sinA = vaFastSinf_Metropolis(angleA);
    sinB = vaFastSinf_Metropolis(angleB);
    out[1] = sinA * sinB * radius;
    out[2] = vaFastCosf_Metropolis(angleB) * radius;
}
