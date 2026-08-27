/* Blitz Cannon target-guide distance selection
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *vaGuberGetObjectByMoby_Metropolis(Moby *moby);

/* blitzCannonBuildTargetGuideMetrics_Metropolis  44 instructions
 * contract : select near/far guide distances from whether the target has a
 *            usable guber object, writing either output only when non-NULL
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a present guber whose byte +3 low nibble is nonzero is treated
 *            exactly like no guber at all
 *
 * ## SELECTS 4/7 OR 7/15 TARGET-GUIDE DISTANCES
 */
void blitzCannonBuildTargetGuideMetrics_Metropolis(
    Moby *target, float *outNearDistance, float *outFarDistance)
{
    unsigned char *guber = vaGuberGetObjectByMoby_Metropolis(target);

    if (guber != 0 && (guber[3] & 0x0f) != 0)
        guber = 0;

    if (guber != 0) {
        if (outNearDistance != 0)
            *outNearDistance = 4.0f;
        if (outFarDistance != 0)
            *outFarDistance = 7.0f;
    } else {
        if (outNearDistance != 0)
            *outNearDistance = 7.0f;
        if (outFarDistance != 0)
            *outFarDistance = 15.0f;
    }
}
