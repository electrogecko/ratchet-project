/* shelf-compile-profile: opt_stack */
/* Subsystem: func | Shelf: permute3ByFlags */

/* Shared color packing, channel permutation, and pulsed interpolation helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vaFastSinf_Metropolis(float angle);
extern float angleAddWrapPi_Metropolis(float angle, float add);
extern unsigned int vaColorLerpFunc_Metropolis(
    float blend, unsigned int first, unsigned int second);

/* packColorRgba8_Metropolis  25 instructions
 * contract : truncate four normalized float lanes times 255 and pack RGBA bytes
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : inputs are neither clamped nor rounded; conversion exceptions retain
 *            EE trunc.w.s behavior and only each result's low byte survives
 *
 * ## TRUNCATION ORDER IS GREEN, RED, BLUE, ALPHA; GHIDRA'S FCSR ARMS ARE ARTIFACTS
 */

/* permute3ByFlags_Metropolis  23 instructions
 * contract : apply three ordered swaps to caller-owned words according to flag bits
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : swaps are sequential, so combined flags form rotations/permutations
 *            rather than independent exchanges of the original values
 *
 * ## BIT ORDER IS A<->B, THEN B<->C, THEN C<->A
 */
void permute3ByFlags_Metropolis(
    int *first, int *second, int *third, int flags)
{
    int temporary;

    if ((flags & 1) != 0) {
        temporary = *first;
        *first = *second;
        *second = temporary;
    }
    if ((flags & 2) != 0) {
        temporary = *second;
        *second = *third;
        *third = temporary;
    }
    if ((flags & 4) != 0) {
        temporary = *third;
        *third = *first;
        *first = temporary;
    }
}