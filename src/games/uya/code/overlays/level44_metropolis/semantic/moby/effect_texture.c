/* Moby pending effect-texture placement (Task 13, semantic reconstruction -- not
 * linked). */
#include "uya_overlay_types.h"

extern float collSampleRaisedPointLineHit_Metropolis(float *point, int a, int b,
                                                     float raise);
extern int vaCollHotspot_Metropolis(void);

/* A 32-slot queue of placements, 0x20 bytes each, with the count held separately.
 * Each entry is a position quadword, a second quadword copied from a template, a
 * float height at +0x08 and a float strength at +0x0c -- the two floats overlapping
 * the tail of the first quadword, which is why the position is stored before them
 * and never after. */
extern unsigned char g_effectTextureQueue[];    /* 0x25b080, stride 0x20 */
extern unsigned char g_effectTextureTemplate[]; /* 0x25ba40 */
extern int g_effectTextureCount;                /* 0x2480e0 */

#define EFFECT_TEXTURE_MAX 0x20

/* mobyDefaultEffectTextureIfPending  ~70 instructions
 * contract : (Moby *m, float strength) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Queues a ground-projected effect texture under the moby, if one is pending and
 * there is room.
 *
 * ## The position is written before the probe, and kept if the probe fails
 *
 * The entry's position quadword is stored **before** `collSampleRaisedPointLineHit`
 * runs, and the count is only incremented at the very end. So a failed probe leaves
 * a fully-written but uncounted slot, which the next call overwrites. Writing the
 * position after the probe would be tidier and would change nothing observable --
 * but it is worth knowing that slot `count` is scratch space until the count moves.
 *
 * ## The fade is a clamped linear ramp, not a curve
 *
 * `strength * clamp((8 - |z - hitZ|) * 0.125, 0.25, inf)` -- so the texture is at
 * full strength directly on the surface, falls linearly to a floor of 0.25 at eight
 * units above it, and never fades below that floor however high the moby is. The
 * 0.125 is 1/8, matching the 8.0 span exactly.
 *
 * The clamp is one-sided: there is no upper bound, so a moby *below* the hit point
 * produces a ramp above 1.0 and a strength greater than the caller asked for.
 * Reproduced as written.
 *
 * ## The height stored is the hit point plus 0.1
 *
 * A fixed bias, presumably to keep the projected texture off the surface it sits
 * on. Recorded, not explained.
 */
void mobyDefaultEffectTextureIfPending_Metropolis(Moby *m, float strength)
{
    unsigned char *p = (unsigned char *)m;
    unsigned char *entry;
    float hitZ, fade;
    int slot;
    int i;

    if (p[0x31] == 0) {
        return;
    }

    slot = g_effectTextureCount;
    if (slot >= EFFECT_TEXTURE_MAX) {
        return;
    }

    entry = g_effectTextureQueue + (unsigned int)slot * 0x20;
    for (i = 0; i < 4; i++) {
        *(float *)(entry + i * 4) = m->position[i];
    }

    hitZ = collSampleRaisedPointLineHit_Metropolis(m->position, 0, 0, 0.5f);
    if (vaCollHotspot_Metropolis() == 0) {
        return;
    }

    /* re-read: the count is a global and the probe may have advanced it */
    slot = g_effectTextureCount;
    entry = g_effectTextureQueue + (unsigned int)slot * 0x20;

    *(float *)(entry + 0x08) = hitZ + 0.1f;

    for (i = 0; i < 4; i++) {
        *(float *)(entry + 0x10 + i * 4) =
            *(float *)(g_effectTextureTemplate + i * 4);
    }

    {
        float dz = *(float *)(p + 0x18) - hitZ;
        float ramp;

        if (dz < 0.0f) {
            dz = -dz;
        }
        ramp = (8.0f - dz) * 0.125f;
        if (ramp < 0.25f) {
            ramp = 0.25f;
        }
        fade = strength * ramp;
    }

    g_effectTextureCount = slot + 1;
    *(float *)(entry + 0x0C) = fade;
}
