/* Sound attenuation and listener-state helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern unsigned char D_1FE1A0[];
extern unsigned char D_1FE1C0[];
extern unsigned char D_1A5990[];
extern unsigned int D_1FFCC0;
extern int modeAllowsNetworkedGameplaySystems_Metropolis(void);
extern void memCopyBlock16_Metropolis(void *out, const void *in, int size);

/* soundEvaluateAttenuationCurve_Metropolis  73 instructions
 * contract : return near/far volume or rounded linear/quadratic interpolation
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : interpolation obeys live FCSR rounding; equal endpoints can divide by zero
 *
 * ## EVALUATES THE DEFINITION'S DISTANCE-TO-VOLUME CURVE
 */
int soundEvaluateAttenuationCurve_Metropolis(
    float distance, float nearDistance, float farDistance,
    const unsigned char *curve, int forceQuadratic)
{
    int farVolume = *(const int *)(curve + 8);
    int nearVolume = *(const int *)(curve + 0x0C);
    float scaled;

    if (modeAllowsNetworkedGameplaySystems_Metropolis() != 0)
        farVolume = 0;

    if (distance <= nearDistance)
        return nearVolume;
    if (farDistance <= distance)
        return farVolume;

    if ((curve[0x19] & 1u) != 0 || forceQuadratic != 0) {
        float remaining = farDistance - distance;
        float range = farDistance - nearDistance;
        scaled = remaining * remaining * (float)(nearVolume - farVolume) /
                 (range * range);
    } else {
        scaled = (farDistance - distance) *
                 (float)(nearVolume - farVolume) /
                 (farDistance - nearDistance);
    }
    return farVolume + (int)lrintf(scaled);
}

/* soundCopyListenerStateBlock_Metropolis  60 instructions
 * contract : snapshot six listener words, derive new fields, and OR changed-word bits
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the six-bit dirty mask accumulates and is not cleared here
 *
 * ## UPDATES THE LISTENER CONTROL BLOCK AND ACCUMULATES ITS WORD DIFF MASK
 */
void soundCopyListenerStateBlock_Metropolis(void)
{
    int sourceA;
    int sourceB;
    int index;

    memCopyBlock16_Metropolis(D_1FE1C0, D_1FE1A0, 0x20);

    sourceA = *(int *)(D_1A5990 + 0x0C);
    sourceB = *(int *)(D_1A5990 + 0x10);
    *(int *)(D_1FE1A0 + 0x04) = sourceA;
    *(int *)(D_1FE1A0 + 0x08) = sourceB;
    *(int *)(D_1FE1A0 + 0x14) = (sourceB * 25) / 32;
    *(int *)(D_1FE1A0 + 0x10) = (sourceB * 6) / 10;
    *(int *)(D_1FE1A0 + 0x0C) = (sourceB * 6) / 10;
    *(int *)(D_1FE1A0 + 0x00) = (sourceB * 7) / 10;

    for (index = 0; index < 6; ++index) {
        if (*(unsigned int *)(D_1FE1C0 + index * 4) !=
            *(unsigned int *)(D_1FE1A0 + index * 4))
            D_1FFCC0 |= 1u << index;
    }
}
