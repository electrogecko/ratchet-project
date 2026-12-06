/* Moby animation layers and damage meters (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void mobyAnimLayerAdvanceAndBuildPose_Metropolis(void *owner, void *layer);

/* mobyAnimLayerStartBlendFromCurrent  25 instructions
 * contract : (void *source, void *layer, unsigned char a, unsigned char b,
 *             int durationFrames, int buildNow) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Seeds a blend layer from the source's current animation and sets its rate to
 * `1 / durationFrames`, so the layer's progress reaches 1.0 after exactly that
 * many frames.
 *
 * ## The reciprocal is not guarded
 *
 * `durationFrames` of zero divides by zero. On the R5900 FPU that yields infinity
 * rather than trapping, so the layer would complete on its first step -- surprising
 * but not fatal, which is likely why nothing checks it. Recorded as a note rather
 * than a hazard: the outcome is defined by the hardware and benign, and no caller
 * has been read.
 *
 * Six arguments: four integer in $a0..$a3, then $t0 and $t1. The float 1.0f is
 * materialised once and used twice -- as the numerator and as the layer's initial
 * weight at +0x28 -- which is why the store lands in a delay slot.
 */
void mobyAnimLayerStartBlendFromCurrent_Metropolis(void *source, void *layer,
                                                   unsigned char a, unsigned char b,
                                                   int durationFrames, int buildNow)
{
    unsigned char *s = (unsigned char *)source;
    unsigned char *l = (unsigned char *)layer;

    l[0x22] = s[0x43];
    l[0x23] = a;
    l[0x20] = s[0x41];
    l[0x21] = b;

    *(float *)(l + 0x2C) = 1.0f / (float)durationFrames;
    *(int *)(l + 0x24) = 0;
    *(float *)(l + 0x28) = 1.0f;

    if (buildNow != 0) {
        /* $a0/$a1 are still `source` and `layer`; the callee reads only the second.
         * See semantic/moby/anim_layer_advance.c. */
        mobyAnimLayerAdvanceAndBuildPose_Metropolis(source, layer);
    }
}

/* Two parallel arrays: an owner table of 2 entries, and meter blocks of stride
 * 0x270. The loop below runs a counter from 1 down to 0 inclusive -- two
 * iterations -- so both are two-element, which is consistent with this being
 * split-screen local players rather than the eight network slots. */
extern int g_mobyDamageMeterOwner[2];       /* 0x248780 */
extern unsigned char g_mobyDamageMeters[];  /* 0x290678, stride 0x270 */

#define DAMAGE_METER_STRIDE 0x270

/* mobyAccumulatePlayerDamageMeter  25 instructions
 * contract : (int owner, int meterIndex, float amount) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Adds `amount * 32` to a meter, for every owner-table entry matching `owner`.
 *
 * Three details a casual reading loses:
 *
 * The scale factor is 32.0f, materialised as the literal 0x42000000. The product
 * is converted with `cvt.w.s`, which **truncates toward zero** rather than
 * rounding, so fractional damage below 1/32 accumulates as nothing at all.
 *
 * The meter pointer advances by 0x270 on **both** paths -- match and no-match --
 * so the two owner slots address different meter blocks regardless. Advancing only
 * on a match would make the second slot write the first slot's meter.
 *
 * The loop runs 1, 0 on a `bgez`, i.e. two iterations. Another descending loop
 * terminating on negative, the fourth in this cluster.
 */
void mobyAccumulatePlayerDamageMeter_Metropolis(int owner, int meterIndex, float amount)
{
    unsigned char *meter = g_mobyDamageMeters + (unsigned int)meterIndex * 4;
    int i;

    for (i = 0; i < 2; i++) {
        if (g_mobyDamageMeterOwner[i] == owner) {
            *(int *)meter += (int)(amount * 32.0f);
        }
        meter += DAMAGE_METER_STRIDE;
    }
}
