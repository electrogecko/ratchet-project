/* Vehicle-weapon shot 0x15a5 creation, impact burst, and draw callback
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);          /* 0x46a400 */
extern float randomFloatRange_Metropolis(float lo, float hi);                /* 0x474788 */
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);         /* 0x46d628 */
extern int vaSoundMobyPlayFunc_Metropolis(int sound, int flags, void *moby);  /* 0x4b78b0 */
extern int playerProbeNearestActiveCollisionVolume_Metropolis(
    const float *point, float *outDistanceSquared, float radius);             /* 0x4835a8 */
extern void effectEmitDirectionalParticleBurst_Metropolis(
    float a, float b, float c, float d, float e, float f, float g,
    void *moby, const void *otherMoby, const float *vector,
    int h, int i, int j, int k, int l,
    int stack0, int stack1, int stack2, int stack3);                           /* 0x47a9b8 */
extern void renderDrawDefaultEffectTexQuad_Metropolis(
    const Vec4 *position, const void *descriptor, int count);                 /* 0x44fd48 */

extern unsigned char g_vehicleShot15a5DrawDescriptor[]; /* 0x305080 */

#define MOBY_POSITION       0x0010
#define MOBY_STATE          0x0020
#define MOBY_PCLASS         0x0024
#define MOBY_SCALE          0x002C
#define MOBY_UPDATE_DIST    0x0030
#define MOBY_DRAWN          0x0031
#define MOBY_DRAW_DIST      0x0032
#define MOBY_PVAR           0x0068
#define MOBY_ROTATION_Y     0x00F4
#define MOBY_ROTATION_Z     0x00F8

/* vehicleWeaponShot15a5EmitImpactBurst  312 bytes / 78 instructions
 * contract : (void *parentOrOwner, void *otherMoby, const Vec4 *optionalVector,
 *             float impactStrength, float impactRadiusScale) -> void
 * confidence: high
 * matchable: unlikely -- seven float lanes and thirteen integer/stack lanes are hand-shaped
 * risks    : the two preset integers' engine-level meanings remain unnamed
 *
 * ## THE PROBE COPY AND THE EMITTER VECTOR ARE DIFFERENT OBJECTS
 *
 * A null optional vector selects parent `+0x10`. Retail copies the selected vector for the
 * player probe and overwrites only that copy's W with `impactStrength`; the unmodified selected
 * vector is forwarded to the burst emitter. Probe return zero is accepted, unlike a nearby
 * effect helper which requires a strictly positive result.
 *
 * ## SQUARED DISTANCE CHOOSES THREE EXACT PRESETS
 *
 * Above 64 the count/presets are `(0,1,1)`, above 32 through 64 they are `(5,3,1)`, and at or
 * below 32 they are `(10,3,9)`. Both comparisons are strict, so equality enters the nearer band.
 */
void vehicleWeaponShot15a5EmitImpactBurst_Metropolis(
    void *parentOrOwner, void *otherMoby, const Vec4 *optionalVector,
    float impactStrength, float impactRadiusScale)
{
    const Vec4 *vector = optionalVector != 0
        ? optionalVector : (const Vec4 *)((unsigned char *)parentOrOwner + MOBY_POSITION);
    Vec4 probePoint = *vector;
    float distanceSquared;
    int count;
    int presetA;
    int presetB;

    probePoint.w = impactStrength;
    if (playerProbeNearestActiveCollisionVolume_Metropolis(
            (const float *)&probePoint, &distanceSquared, 128.0f) < 0) {
        return;
    }

    if (distanceSquared > 64.0f) {
        count = 0;
        presetA = 1;
        presetB = 1;
    } else if (distanceSquared > 32.0f) {
        count = 5;
        presetA = 3;
        presetB = 1;
    } else {
        count = 10;
        presetA = 3;
        presetB = 9;
    }

    effectEmitDirectionalParticleBurst_Metropolis(
        impactStrength, impactRadiusScale, 4.0f, 2.0f, 9.0f, 1.0f, 15.0f,
        parentOrOwner, otherMoby, (const float *)vector,
        count, presetA, presetB, 0, 1, 1, -1, 0, 0x01010001);
}

/* vehicleWeaponShot15a5Create  448 bytes / 112 instructions
 * contract : (void *parentOrOwner, const Vec4 *position, const Vec4 *targetPosition,
 *             int netEventId, int creatorContextWord,
 *             float yaw, float pitch, float visualScale, float impactRadiusScale) -> void *
 * confidence: high
 * matchable: unlikely -- four independent float lanes and a live `$8` argument were hidden
 * risks    : the semantic role of pvar `+0x64` is known only as creator context
 *
 * ## THE EXPORTED PROTOTYPE DROPS SEVEN LIVE ARGUMENT LANES
 *
 * Assembly and a caller establish five integer-class and four float-class inputs. Creation
 * stores both input vectors, four independent random seeds, the network id, and both caller
 * scalars. The moby's own scale instead comes from pClass float `+0x24`, multiplied by 0.25.
 */
void *vehicleWeaponShot15a5Create_Metropolis(
    void *parentOrOwner, const Vec4 *position, const Vec4 *targetPosition,
    int netEventId, int creatorContextWord,
    float yaw, float pitch, float visualScale, float impactRadiusScale)
{
    unsigned char *moby = (unsigned char *)vaMobyCreateFunc_Metropolis(0x15A5, 0x80);
    unsigned char *pvars;
    unsigned char *pClass;

    if (moby == 0)
        return 0;

    moby[MOBY_UPDATE_DIST] = 0xFF;
    moby[MOBY_DRAWN] = 1;
    *(float *)(moby + MOBY_ROTATION_Z) = yaw;
    *(float *)(moby + MOBY_ROTATION_Y) = pitch;
    *(unsigned short *)(moby + MOBY_DRAW_DIST) = 0x00FF;
    moby[MOBY_STATE] = 0;
    pClass = *(unsigned char **)(moby + MOBY_PCLASS);
    *(float *)(moby + MOBY_SCALE) = *(float *)(pClass + 0x24) * 0.25f;

    pvars = *(unsigned char **)(moby + MOBY_PVAR);
    *(void **)(pvars + 0x30) = parentOrOwner;
    *(int *)(pvars + 0x64) = creatorContextWord;
    *(Vec4 *)(moby + MOBY_POSITION) = *position;
    *(Vec4 *)(pvars + 0x20) = *position;
    *(Vec4 *)(pvars + 0x10) = *targetPosition;
    *(float *)(pvars + 0x50) = randomFloatRange_Metropolis(
        -0.00644666655f, 0.00644666655f);
    *(float *)(pvars + 0x54) = randomFloatRange_Metropolis(
        -0.0160399992f, 0.0160399992f);
    *(float *)(pvars + 0x38) = visualScale;
    *(float *)(pvars + 0x5C) = impactRadiusScale;
    *(int *)(pvars + 0x3C) = 0;
    *(int *)(pvars + 0x40) = 0;
    *(int *)(pvars + 0x44) = 0;
    *(float *)(pvars + 0x48) = randomFloatRange_Metropolis(
        -0.785398006f, 0.785398006f);
    *(float *)(pvars + 0x4C) = randomFloatRange_Metropolis(
        -0.785398006f, 0.785398006f);
    *(int *)(pvars + 0x60) = netEventId;
    *(int *)(pvars + 0x34) = 250;

    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    vaSoundMobyPlayFunc_Metropolis(0, 0, moby);
    return moby;
}

/* vehicleWeaponShot15a5DrawCallback  64 bytes / 16 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: likely
 * risks    : draw descriptor layout is opaque
 *
 * Null and terminal states `0xfd/0xfe` draw nothing. Every other state submits exactly one
 * default effect quad at the moby's position using the fixed descriptor at `0x305080`.
 */
void vehicleWeaponShot15a5DrawCallback_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;

    if (moby == 0 || moby[MOBY_STATE] == 0xFE || moby[MOBY_STATE] == 0xFD)
        return;
    renderDrawDefaultEffectTexQuad_Metropolis(
        (const Vec4 *)(moby + MOBY_POSITION), g_vehicleShot15a5DrawDescriptor, 1);
}
