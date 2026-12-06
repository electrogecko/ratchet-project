/* Control-assist pulse color builder.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern float angleAddWrapPi_Metropolis(float angle, float delta);
extern float vaFastSinf_Metropolis(float angle);
extern unsigned int vaColorLerpFunc_Metropolis(
    unsigned int first, unsigned int second, float weight);

/* controlAssistBuildPulseSpriteColor_Metropolis  54 instructions
 * contract : advance a capped pulse age/phase and return its interpolated sprite color
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : age addition wraps in retail; negative/wrapped ages are not clamped
 *
 * Objdump restores the Ghidra-dropped leading float lane. Its value is multiplied
 * by pi/180 and then 1/60, in that order, before wrapped phase addition. Age is
 * incremented with nontrapping arithmetic and clamped to 20 only when the signed
 * result is at least 21. Five times age supplies the high color byte; sine remaps
 * to 0..1 for the lerp. Any nonzero override returns exact 0x600000ff afterward.
 */
unsigned int controlAssistBuildPulseSpriteColor_Metropolis(
    float degreesPerSecond, float *phase, int *age, int overrideColor)
{
    int nextAge = (int)((unsigned int)*age + 1u);
    unsigned int alpha;
    unsigned int color;
    float weight;

    *age = nextAge;
    if (nextAge >= 21)
        *age = 20;

    *phase = angleAddWrapPi_Metropolis(
        *phase,
        (degreesPerSecond * 0.017453292f) * 0.016666668f);
    alpha = ((unsigned int)*age * 5u) << 24;
    weight = vaFastSinf_Metropolis(*phase) * 0.5f + 0.5f;
    color = vaColorLerpFunc_Metropolis(
        alpha | 0x0000FF0Fu, alpha | 0x00FFFFFFu, weight);
    if (overrideColor != 0)
        color = 0x600000FFu;
    return color;
}
