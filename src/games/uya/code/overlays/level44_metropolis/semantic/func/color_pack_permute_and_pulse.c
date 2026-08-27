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
unsigned int packColorRgba8_Metropolis(
    float red, float green, float blue, float alpha)
{
    unsigned int g = (unsigned int)(int)(green * 255.0f) & 0xFFu;
    unsigned int r = (unsigned int)(int)(red * 255.0f) & 0xFFu;
    unsigned int b = (unsigned int)(int)(blue * 255.0f) & 0xFFu;
    unsigned int a = (unsigned int)(int)(alpha * 255.0f);

    return r | (g << 8) | (b << 16) | (a << 24);
}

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

/* packRgbBytesMaybeSwap_Metropolis  33 instructions
 * contract : preserve alpha and sequentially permute RGB bytes by the low flags
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : any nonzero flags value enters the unpack/repack path even when none
 *            of bits zero through two are set
 *
 * ## ZERO RETURNS THE ORIGINAL WORD DIRECTLY; NONZERO REPACKS ALL FOUR BYTES
 */
unsigned int packRgbBytesMaybeSwap_Metropolis(
    unsigned int rgba, int flags)
{
    if (flags != 0) {
        int red = (int)(rgba & 0xFFu);
        int green = (int)((rgba & 0xFF00u) >> 8);
        int blue = (int)((rgba >> 16) & 0xFFu);

        permute3ByFlags_Metropolis(&red, &green, &blue, flags);
        rgba = (rgba & 0xFF000000u) |
            ((unsigned int)blue << 16) |
            ((unsigned int)green << 8) |
            (unsigned int)red;
    }
    return rgba;
}

/* colorPulseStepPhaseAndLerp_Metropolis  31 instructions
 * contract : sample sine weight from the old phase, advance/wrap phase, and lerp colors
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : sine is evaluated before phase advancement; color lerp sees an
 *            unclamped weight if the trig helper returns outside [-1,1]
 *
 * ## INTEGER A0-A2 HOLD PHASE/COLORS WHILE F12 HOLDS THE INDEPENDENT PHASE STEP
 */
unsigned int colorPulseStepPhaseAndLerp_Metropolis(
    float phaseStep, float *phase,
    unsigned int firstColor, unsigned int secondColor)
{
    float blend = vaFastSinf_Metropolis(*phase) * 0.5f + 0.5f;

    *phase = angleAddWrapPi_Metropolis(*phase, phaseStep);
    return vaColorLerpFunc_Metropolis(blend, firstColor, secondColor);
}
