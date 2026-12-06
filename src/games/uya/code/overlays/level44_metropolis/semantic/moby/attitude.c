/* Moby attitude controller and frame stats (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vaFastArcTan_Metropolis(float dx, float dy);
extern void mobyAttitudeUpdateController_Metropolis(Moby *m, float *target, float angle);
extern void *mobyAttitudeGetController_Metropolis(void *owner);

/* EE Timer 0 counter, read directly. Declared volatile because the value changes
 * without any store the compiler can see -- omitting that would let it hoist the
 * read out of a loop, which is exactly the kind of silent difference a semantic
 * reconstruction is supposed to avoid. */
#define EE_T0_COUNT (*(volatile unsigned int *)0x10000000)

extern int g_mobyAttitudeFrameCount;    /* %gp_rel 0x1d7ce8 */
extern float g_mobyAttitudeTimeAccum;   /* %gp_rel 0x1d7ce4 */

/* mobyAttitudeAccumulateFrameStats  22 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Bumps a frame counter and adds the hardware timer to a float accumulator. A
 * profiling hook.
 *
 * The branch on the timer's sign is not a validity test -- it is the standard
 * unsigned-to-float conversion. MIPS `cvt.s.w` treats its input as signed, so a
 * counter above 0x7fffffff would convert negative. Retail halves the value with
 * `(x >> 1) | (x & 1)`, converts, and doubles the result, which preserves the low
 * bit that a plain shift would lose.
 *
 * Written below as a cast from `unsigned`, which is what the idiom means. GCC
 * generates this same sequence for that cast, so the shape should survive.
 */
void mobyAttitudeAccumulateFrameStats_Metropolis(void)
{
    unsigned int now = EE_T0_COUNT;

    g_mobyAttitudeFrameCount++;
    g_mobyAttitudeTimeAccum += (float)now;
}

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

/* mobyAttitudeSetControllerTuning  25 instructions
 * contract : (void *owner, float a, float b, float c, float d) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Writes five tuning values into the owner's controller, doing nothing when it has
 * none.
 *
 * Two of the four arguments are each stored to **two** fields:
 *
 *   a -> +0x20 and +0x24
 *   c -> +0x14 and +0x18
 *
 * Adjacent pairs receiving one value is the shape of "current and target" being
 * seeded together at configuration time. Recorded as observed; the reconstruction
 * does not merge them, because they are separate fields that later diverge.
 *
 * Four float arguments arrive in $f12..$f15. The EE ABI assigns float and integer
 * arguments independently, so the owner pointer in $a0 does not displace them --
 * worth stating because a reconstruction that assumed a shared sequence would
 * shift every float by one position.
 */
void mobyAttitudeSetControllerTuning_Metropolis(void *owner, float a, float b,
                                                float c, float d)
{
    unsigned char *ctl = (unsigned char *)mobyAttitudeGetController_Metropolis(owner);

    if (ctl == 0) {
        return;
    }
    *(float *)(ctl + 0x1C) = d;
    *(float *)(ctl + 0x24) = a;
    *(float *)(ctl + 0x28) = b;
    *(float *)(ctl + 0x18) = c;
    *(float *)(ctl + 0x20) = a;
    *(float *)(ctl + 0x14) = c;
}
