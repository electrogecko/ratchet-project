/* Attached-moby 0x1c0d trail creation and rendering.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern Moby *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);
extern void mobySetStateAndRememberPrevious_Metropolis(Moby *moby, int state,
                                                       int previousState);
extern float collSampleRaisedPointLineHit_Metropolis(
    float zRaise, const float *point, unsigned int flags,
    const void *ignoreMoby);
extern int randomIntMod_Metropolis(int modulus);
extern float randomFloatRange_Metropolis(float minimum, float maximum);
extern void attachedMobyTrail1c0dFillSegment_Metropolis(
    float variationScale, float zero, float initialWidth, float initialAlpha,
    float decay, Moby *moby, int segmentIndex, const float *position,
    const float *rotationMatrix);
extern void vaSetupEffectTex_Metropolis(unsigned char *packet,
                                        unsigned long long textureKey,
                                        int clampIndex, long long extra);
extern void matrixFromEuler3x3_Metropolis(float *matrix,
                                          const float *eulerRadians);
extern void attachedMobyTrail1c0dResolveCorner_Metropolis(
    float x, float y, float z, const float *origin, const float *matrix,
    float *out);
extern void vaFastDrawQuadReal_Metropolis(void *drawData, float *matrix,
                                          int count);

/* attachedMobyCreateTrailVisualOClass1c0d  141 instructions
 * contract : five float lanes plus seven integer/pointer lanes -> Moby *
 * confidence: high
 *             independent FPR/GPR argument banks across a twelve-argument call.
 * matchable: NO -- retail transfers position as a quadword and uses the EE's
 *             independent FPR/GPR argument banks across a twelve-argument call.
 * risks    : styleA/styleB are texture identifiers and enabled is a byte, but
 *            their wider source-level types remain unknown.
 *
 * Allocates a ten-segment-capacity 0x1c0d trail and initializes at most the
 * caller-requested first ten segments.  Mode zero is drawn as an ordinary moby;
 * nonzero modes are deferred-draw effects carrying alternating texture IDs and
 * two independently randomized cross-section radii.  Mode one also chooses one
 * of two persistent packed colors at creation time.
 */
Moby *attachedMobyCreateTrailVisualOClass1c0d_Metropolis(
    float initialWidth, float initialAlpha, float decay, float variationScale,
    float zero, Moby *owner, const float position[4], int segmentCount,
    int visualMode, int styleA, int styleB, int enabled)
{
    Moby *trail = vaMobyCreateFunc_Metropolis(0x1C0D, 0x3F0);
    unsigned char *pvars;
    int segment;

    if (trail == 0) {
        return 0;
    }

    pvars = (unsigned char *)trail->pVar;
    trail->updateDist = (char)(unsigned char)owner->updateDist;
    trail->drawDist = (short)(unsigned char)owner->updateDist;
    trail->position[0] = position[0];
    trail->position[1] = position[1];
    trail->position[2] = position[2];
    trail->position[3] = position[3];
    mobySetStateAndRememberPrevious_Metropolis(trail, 0, -1);

    pvars[0x3D1] = (unsigned char)enabled;
    pvars[0x3D0] = (unsigned char)visualMode;
    pvars[0x3D2] = (unsigned char)segmentCount;
    *(float *)(pvars + 0x3D4) =
        collSampleRaisedPointLineHit_Metropolis(0.5f, position, 0, 0) + 0.1f;

    if (pvars[0x3D0] == 1) {
        *(unsigned int *)(pvars + 0x3EC) =
            randomIntMod_Metropolis(2) == 0 ? 0x7F50A0A0u : 0x7F205050u;
    }

    for (segment = 0; segment < segmentCount && segment < 10; ++segment) {
        attachedMobyTrail1c0dFillSegment_Metropolis(
            variationScale, zero, initialWidth, initialAlpha, decay,
            trail, segment, position, owner->rMtx);
    }

    if (visualMode == 0) {
        unsigned int slot;

        trail->drawn = 1;
        trail->opacity = 0x7F;
        trail->modeBits &= 0xFFFEu;
        slot = (unsigned int)randomIntMod_Metropolis(4);
        *(short *)((unsigned char *)trail + 0x7C) =
            (short)((1u << (slot & 31)) - 0x8000u);
    } else {
        trail->drawn = 0;
        trail->modeBits |= 1;
        *(short *)(pvars + 0x3C4) = (short)styleA;
        *(short *)(pvars + 0x3C6) = (short)styleB;
        *(float *)(pvars + 0x3D8) =
            randomFloatRange_Metropolis(0.06f, 0.1f) * variationScale;
        *(float *)(pvars + 0x3DC) =
            randomFloatRange_Metropolis(0.06f, 0.1f) * variationScale;
    }

    return trail;
}

/* attachedMobyTrail1c0dDrawCallback  140 instructions
 * contract : render up to ten initialized trail segments as textured quads
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the draw packet is represented by offsets because its engine type
 *            is absent; the called corner helper owns the VU transform/add.
 *
 * Each segment selects a packed RGB by visual mode and replaces its alpha with
 * segment byte +0x55.  Even and odd segments alternate the two texture IDs.  Four
 * local corners use every sign combination of the two randomized radii, are
 * rotated by the segment's Euler triplet and translated by its origin, then sent
 * as one immediate quad.  Mode three intentionally consumes and discards a
 * random draw before choosing its fixed color.
 */
void attachedMobyTrail1c0dDrawCallback_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int segmentCount = pvars[0x3D2];
    int segmentIndex;

    for (segmentIndex = 0;
         segmentIndex < segmentCount && segmentIndex < 10;
         ++segmentIndex) {
        unsigned char *segment = pvars + segmentIndex * 0x60;
        unsigned char packet[0x90];
        float rotationMatrix[12];
        unsigned int rgb;
        unsigned int color;
        int parity = segmentIndex & 1;
        short textureId;

        *(unsigned int *)(packet + 0x50) = 0;
        *(unsigned int *)(packet + 0x54) = 0;
        *(unsigned int *)(packet + 0x58) = 0;
        *(float *)(packet + 0x5C) = 1.0f;
        *(float *)(packet + 0x60) = 1.0f;
        *(unsigned int *)(packet + 0x64) = 0;
        *(float *)(packet + 0x68) = 1.0f;
        *(float *)(packet + 0x6C) = 1.0f;

        switch (pvars[0x3D0]) {
        case 1:
            rgb = *(unsigned int *)(pvars + 0x3EC);
            break;
        case 2:
            rgb = parity == 0 ? 0x7F297E38u : 0x7F00E7B9u;
            break;
        case 3:
            (void)randomIntMod_Metropolis(2);
            rgb = 0x7F54F6D9u;
            break;
        default:
            rgb = 0x7F808080u;
            break;
        }

        color = (rgb & 0x00FFFFFFu) | ((unsigned int)segment[0x55] << 24);
        *(unsigned int *)(packet + 0x40) = color;
        *(unsigned int *)(packet + 0x44) = color;
        *(unsigned int *)(packet + 0x48) = color;
        *(unsigned int *)(packet + 0x4C) = color;

        textureId = parity == 0
                  ? *(short *)(pvars + 0x3C6)
                  : *(short *)(pvars + 0x3C4);
        vaSetupEffectTex_Metropolis(
            packet, (unsigned long long)(long long)textureId, 0, 0x80);
        matrixFromEuler3x3_Metropolis(rotationMatrix,
                                      (const float *)(segment + 0x40));

        attachedMobyTrail1c0dResolveCorner_Metropolis(
            0.0f, *(float *)(pvars + 0x3D8),
            -*(float *)(pvars + 0x3DC),
            (const float *)segment, rotationMatrix, (float *)(packet + 0x00));
        attachedMobyTrail1c0dResolveCorner_Metropolis(
            0.0f, *(float *)(pvars + 0x3D8),
            *(float *)(pvars + 0x3DC),
            (const float *)segment, rotationMatrix, (float *)(packet + 0x10));
        attachedMobyTrail1c0dResolveCorner_Metropolis(
            0.0f, -*(float *)(pvars + 0x3D8),
            -*(float *)(pvars + 0x3DC),
            (const float *)segment, rotationMatrix, (float *)(packet + 0x20));
        attachedMobyTrail1c0dResolveCorner_Metropolis(
            0.0f, -*(float *)(pvars + 0x3D8),
            *(float *)(pvars + 0x3DC),
            (const float *)segment, rotationMatrix, (float *)(packet + 0x30));

        vaFastDrawQuadReal_Metropolis(packet, 0, 0);
    }
}
