/* Moby linked-manipulator pitch distribution (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern float angleSubWrapPi_Metropolis(float a, float b);
extern float angleAddWrapPi_Metropolis(float a, float b);

/* 0x3FC90FDB is pi/2. Every angle in this function is clamped to it, so a
 * manipulator can pitch through a right angle in either direction and no further. */
#define PITCH_LIMIT 1.5707963f

#define CTL_MANIP_A 0x48
#define CTL_MANIP_B 0x4C
#define CTL_FLAGS   0x38
#define MANIP_PITCH 0x68
#define MOBY_YAW    0xF8

/* mobyAttitudeUpdateLinkedManipulatorPitch  ~90 instructions
 * contract : (Moby *m, void *ctl, float targetAngle) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Distributes a pitch delta across one or two linked manipulators.
 *
 * ## The split is by count, computed as a reciprocal
 *
 * Each present manipulator contributes 1.0 to a total, and both weights are then
 * divided by it -- so one manipulator gets the whole delta and two get half each.
 * Written as a reciprocal multiply rather than a branch on the count, which is why
 * the weights exist as floats at all rather than as an `if (both) delta *= 0.5f`.
 *
 * The division is unguarded, but it cannot divide by zero: the function returns
 * early when **both** pointers are null, so the total is always 1.0 or 2.0 by the
 * time it is reached. That early return is load-bearing, not defensive.
 *
 * ## The delta is clamped before distribution, and each result again after
 *
 * `targetAngle` minus the moby's yaw is wrapped, clamped to +/-pi/2, optionally
 * negated, and only then split. Each manipulator's accumulated pitch is wrapped and
 * clamped to the same limit after adding its share.
 *
 * So the clamp appears three times with the same constant, and they are not
 * redundant: the first bounds a single frame's movement, the other two bound the
 * accumulated angle. Removing the first would let a large target angle move a
 * manipulator its full range in one frame; removing the others would let repeated
 * small deltas walk past the limit.
 *
 * ## modeBits bit 15 mirrors the pitch
 *
 * The delta is negated wholesale when that bit is set, before the split, so both
 * manipulators mirror together rather than independently.
 */
void mobyAttitudeUpdateLinkedManipulatorPitch_Metropolis(Moby *m, void *ctl,
                                                         float targetAngle)
{
    unsigned char *c = (unsigned char *)ctl;
    unsigned char *manipA = *(unsigned char **)(c + CTL_MANIP_A);
    unsigned char *manipB = *(unsigned char **)(c + CTL_MANIP_B);
    float weightA, weightB, scale;
    float delta;

    if (manipA == 0 && manipB == 0) {
        return;
    }
    if (*(unsigned int *)(c + CTL_FLAGS) & 0x10) {
        return;
    }

    weightA = (manipA != 0) ? 1.0f : 0.0f;
    weightB = (manipB != 0) ? 1.0f : 0.0f;

    scale = 1.0f / (weightA + weightB);   /* never zero -- see the early return */
    weightA *= scale;
    weightB *= scale;

    delta = angleSubWrapPi_Metropolis(targetAngle,
                                      *(float *)((char *)m + MOBY_YAW));
    if (delta > PITCH_LIMIT) {
        delta = PITCH_LIMIT;
    } else if (delta < -PITCH_LIMIT) {
        delta = -PITCH_LIMIT;
    }

    if (m->modeBits & 0x8000) {
        delta = -delta;
    }

    if (manipA != 0) {
        float p = angleAddWrapPi_Metropolis(delta * weightA,
                                            *(float *)(manipA + MANIP_PITCH));

        if (p > PITCH_LIMIT) {
            p = PITCH_LIMIT;
        } else if (p < -PITCH_LIMIT) {
            p = -PITCH_LIMIT;
        }
        *(float *)(manipA + MANIP_PITCH) = p;
    }

    if (manipB != 0) {
        float p = angleAddWrapPi_Metropolis(delta * weightB,
                                            *(float *)(manipB + MANIP_PITCH));

        if (p > PITCH_LIMIT) {
            p = PITCH_LIMIT;
        } else if (p < -PITCH_LIMIT) {
            p = -PITCH_LIMIT;
        }
        *(float *)(manipB + MANIP_PITCH) = p;
    }
}
