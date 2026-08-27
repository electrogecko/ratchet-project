/* Scanner-blind vehicle/motion wrappers (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void hovershipChildApplyCameraForwardVector_Metropolis(Moby *moby);
extern void effectMotionGetMovementAxisVector_Metropolis(
    const float *position, float *outVector, int mode);
extern void effectMotionOffsetAlongAxis_Metropolis(
    const float *input, float *output, const float *reference, float amount);

/* hovershipChildCameraVectorCallback_Metropolis  7 instructions
 * contract : (moby) -> apply camera-forward vector
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void hovershipChildCameraVectorCallback_Metropolis(Moby *moby)
{
    hovershipChildApplyCameraForwardVector_Metropolis(moby);
}

/* mobyEffectMotionGetAxisVector_Metropolis  7 instructions
 * contract : (moby, outVector, mode) -> movement-axis vector from position
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mobyEffectMotionGetAxisVector_Metropolis(
    Moby *moby, float *outVector, int mode)
{
    effectMotionGetMovementAxisVector_Metropolis(
        moby->position, outVector, mode);
}

/* mobyEffectMotionOffsetAlongAxis_Metropolis  7 instructions
 * contract : (moby, output, reference, amount) -> offset moby position
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mobyEffectMotionOffsetAlongAxis_Metropolis(
    Moby *moby, float *output, const float *reference, float amount)
{
    effectMotionOffsetAlongAxis_Metropolis(
        moby->position, output, reference, amount);
}
