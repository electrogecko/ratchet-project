/* Node/anti-vehicle turret manipulator tween targets
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float angleSubWrapPi_Metropolis(float angle, float subtract);
extern void mobyUpdateManipulatorTween_Metropolis(
    Moby *moby, void *tween, int sequence, float gain, float damping);

/* The four tuning constants are loaded gp-relative by retail. */
extern float turretTweenGainPrimary_Metropolis;       /* gp - 0x095c */
extern float turretTweenDampingPrimary_Metropolis;    /* gp - 0x0958 */
extern float turretTweenGainSecondary_Metropolis;     /* gp - 0x0954 */
extern float turretTweenDampingSecondary_Metropolis;  /* gp - 0x0950 */

/* turretUpdateManipulatorTweens_Metropolis  41 instructions
 * contract : target three 0x80-byte turret manipulators from the source yaw
 *            pair and immediately advance each tween
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : Ghidra dropped angleSubWrapPi's f13 moby-yaw lane and both float
 *            tuning arguments on all three tween calls
 *
 * ## DRIVES THREE TURRET MANIPULATORS FROM TWO SOURCE ANGLES
 */
void turretUpdateManipulatorTweens_Metropolis(
    Moby *moby, void *turretVariables)
{
    unsigned char *pvars = (unsigned char *)turretVariables;
    unsigned char *firstTween = pvars + 0x80;
    unsigned char *secondTween = pvars + 0x100;
    unsigned char *thirdTween = pvars + 0x180;
    float sourceYaw = *(float *)(pvars + 0x214);

    *(float *)(firstTween + 0x68) = angleSubWrapPi_Metropolis(
        *(float *)(pvars + 0x210), moby->rotation[2]);
    mobyUpdateManipulatorTween_Metropolis(
        moby, firstTween, 0,
        turretTweenGainPrimary_Metropolis,
        turretTweenDampingPrimary_Metropolis);

    *(float *)(secondTween + 0x60) = sourceYaw;
    mobyUpdateManipulatorTween_Metropolis(
        moby, secondTween, 2,
        turretTweenGainSecondary_Metropolis,
        turretTweenDampingSecondary_Metropolis);

    *(float *)(thirdTween + 0x60) = sourceYaw * 0.35f;
    mobyUpdateManipulatorTween_Metropolis(
        moby, thirdTween, 3,
        turretTweenGainSecondary_Metropolis,
        turretTweenDampingSecondary_Metropolis);
}
