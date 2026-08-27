/* Moby screen-effect colour blending (Task 13, semantic reconstruction -- not
 * linked). */
#include "uya_overlay_types.h"

extern int screenEffectFindActiveVolumeEntry_Metropolis(float *position,
                                                        float *outBlend,
                                                        int *outIndex);

/* Screen-effect volumes, 128 bytes each:
 *   +0x40 base colour   +0x44 effect colour   +0x48/+0x4c packed words
 *   +0x50 flags, bit 0 enables the blend
 */
extern unsigned char g_screenEffectVolumes[];   /* 0x261680, stride 0x80 */

/* mobyApplyScreenEffectColor  ~75 instructions
 * contract : (Moby *m) -> void
 * confidence: high
 *            (pextlb, pcpyh, pextlh, pmulth, paddub, psrlh, ppach, ppacb). GCC
 *            emits none of those from portable C, so the arithmetic below is
 *            equivalent and structurally unrelated. The function also saves $ra
 *            into $t9 by hand and returns with `jr $t9`.
 * matchable : no -- hand-written, and the blend is done entirely in R5900 MMI
 *            (pextlb, pcpyh, pextlh, pmulth, paddub, psrlh, ppach, ppacb). GCC
 *            emits none of those from portable C, so the arithmetic below is
 *            equivalent and structurally unrelated. The function also saves $ra
 *            into $t9 by hand and returns with `jr $t9`.
 * risks    : none
 *
 * Blends the moby's colour toward a screen-effect volume's colour by a weight
 * derived from how far inside the volume it is.
 *
 * ## The blend is a fixed-point lerp, not a float one
 *
 * The float blend fraction is scaled to 0..255 once, and both weights are integers
 * from then on: `(base * (255 - w) + effect * w) >> 8`. The SIMD does four channels
 * at a time by widening bytes to halfwords, multiplying, adding, shifting and
 * packing back down -- which is why `psrlh` shifts by 8 rather than dividing by 255.
 *
 * That last detail is a real approximation, not a rounding choice: dividing by 256
 * where the weights sum to 255 means a full-weight blend lands one 256th short of
 * the target colour. Reproduced, because it is what the original does.
 *
 * ## It writes both halves of the lighting pair, separately
 *
 * The blended colour goes to +0x3c (`primaryColor`) and a packed word built from
 * the volume's +0x48, +0x4c and the weight goes to +0x38 (`lights`). Sixth
 * appearance of that field pair in this cluster, and the first where the two are
 * written with unrelated data -- which is the strongest evidence yet that they are
 * genuinely two fields rather than one wide one.
 */
void mobyApplyScreenEffectColor_Metropolis(Moby *m)
{
    unsigned char *p = (unsigned char *)m;
    float blend;
    int index;
    unsigned char *vol;
    unsigned int weight, inverse;
    unsigned int base, effect, out;
    int c;

    if (screenEffectFindActiveVolumeEntry_Metropolis(m->position, &blend,
                                                     &index) == 0) {
        return;
    }

    vol = g_screenEffectVolumes + (unsigned int)index * 0x80;
    if (!(*(unsigned int *)(vol + 0x50) & 1)) {
        return;
    }

    weight = (unsigned int)(255.0f * blend);
    inverse = 255u - weight;

    base = *(unsigned int *)(vol + 0x40);
    effect = *(unsigned int *)(vol + 0x44);
    out = 0;

    for (c = 0; c < 4; c++) {
        unsigned int b = (base >> (c * 8)) & 0xFF;
        unsigned int e = (effect >> (c * 8)) & 0xFF;

        out |= (((b * inverse) + (e * weight)) >> 8) << (c * 8);
    }

    *(unsigned int *)(p + 0x3C) = out;

    *(unsigned int *)(p + 0x38) = *(unsigned int *)(vol + 0x48)
                                | (*(unsigned int *)(vol + 0x4C) << 8)
                                | (weight << 16);
}
