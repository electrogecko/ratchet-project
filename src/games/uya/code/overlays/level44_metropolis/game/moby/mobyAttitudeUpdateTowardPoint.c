/* shelf-compile-profile: opt_stack */
/* Subsystem: moby | Shelf: mobyAttitudeUpdateTowardPoint */

#include "uya_overlay_types.h"
extern float vaFastArcTan_Metropolis(float dx, float dy);
extern void mobyAttitudeUpdateController_Metropolis(Moby *m, float *target, float angle);
extern void *mobyAttitudeGetController_Metropolis(void *owner);
#define EE_T0_COUNT (*(volatile unsigned int *)0x10000000)
extern int g_mobyAttitudeFrameCount;    /* %gp_rel 0x1d7ce8 */
extern float g_mobyAttitudeTimeAccum;   /* %gp_rel 0x1d7ce4 */

/* mobyAttitudeUpdateTowardPoint  22 instructions
 * contract : (Moby *m, float *target) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 * note     : the angle is taken from the XY deltas only -- target[0]/[1] against
 *            position[0]/[1]. Z is never read, so this is a heading in the
 *            horizontal plane rather than a full 3D direction.
 * note     : both arguments are passed on to the controller unchanged, so the
 *            arctangent is the whole of this function's contribution.
 */
void mobyAttitudeUpdateTowardPoint_Metropolis(Moby *m, float *target)
{
    float dx = target[0] - m->position[0];
    float dy = target[1] - m->position[1];

    mobyAttitudeUpdateController_Metropolis(m, target,
                                            vaFastArcTan_Metropolis(dx, dy));
}

