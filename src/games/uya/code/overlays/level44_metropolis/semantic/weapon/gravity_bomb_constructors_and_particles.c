/* Gravity-bomb shot constructors and shot-two particle bursts.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern int D_24145C;
extern float D_2468FC;
extern float D_246900;
extern float D_246904;
extern unsigned int D_246908;
extern unsigned int D_24690C;
extern unsigned int D_246910;
extern unsigned int D_246914;
extern unsigned int D_246918;
extern unsigned int D_24691C;
extern float D_246920;
extern float D_246924;
extern unsigned char *D_29315C;

extern Moby *vaMobyCreateFunc_Metropolis(int oClass, int pvarSize);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *moby);
extern float randomFloatRange_Metropolis(float minimum, float maximum);
extern int randomIntMod_Metropolis(int modulus);
extern int randomIntRangeInclusive_Metropolis(int minimum, int maximum);
extern float randomAngleRadians_Metropolis(void);
extern void matrixInitIdentity3x3_Metropolis(float *matrix);
extern void matrixFromEuler3x3_Metropolis(
    float *matrix, const float *rotation);
extern void effectMotionGetMovementAxisVector_Metropolis(
    const float *position, float *out, int axis);
extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);
extern void vecCross_Metropolis(
    float *out, const float *first, const float *second);
extern float vecDot3_Metropolis(const float *first, const float *second);
extern float vaFastSinf_Metropolis(float angle);
extern float vaFastCosf_Metropolis(float angle);
extern void vecScale_Metropolis(float scale, float *out, const float *in);
extern void matrixBuildRotation3x3FromVector_Metropolis(
    const float *rotationVector, float *outMatrix);
extern void matrixMultiply3x3_Metropolis(
    float *out, const float *left, const float *right);
extern int gravityBombRegisterShotSlot_Metropolis(
    float xScale, float yScale, float zScale, Moby *moby, int zero);
extern void vecFromSphericalAngles_Metropolis(
    float radius, float azimuth, float elevation, float *out);
extern void vecTransformByMatrix3_Metropolis(
    float *out, const float *in, const float *matrix);
extern void *sharedParticle1a50Create_Metropolis(
    float scale, float sharedScale,
    const float *position, const float *velocity,
    int lifetime, int variant, int enabled, unsigned int color,
    const unsigned int *parameters, int zero, int age, int maxAge);
extern void *vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(
    const float *position, const unsigned int *target,
    int lifetime, unsigned int rgb, int flag,
    int alphaStart, int alphaEnd, int texIndex,
    float heightStart, float heightEnd, float extra);

#define GB_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define GB_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define GB_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define GB_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))

static void gravityBombCopyVector(void *destination, const void *source)
{
    float *out = (float *)destination;
    const float *in = (const float *)source;

    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
}

static void gravityBombRotateMatrixTowardAxis(
    Moby *moby, const float *normalizedAxis)
{
    float crossAxis[4];
    float rotationVector[4];
    float rotationMatrix[12];
    float halfDot;

    vecCross_Metropolis(
        crossAxis, moby->rMtx + 8, normalizedAxis);
    halfDot = vecDot3_Metropolis(
        moby->rMtx + 8, normalizedAxis) * 0.5f;
    vecScale_Metropolis(
        vaFastSinf_Metropolis(halfDot), rotationVector, crossAxis);
    rotationVector[3] = vaFastCosf_Metropolis(halfDot);
    matrixBuildRotation3x3FromVector_Metropolis(
        rotationVector, rotationMatrix);
    matrixMultiply3x3_Metropolis(
        moby->rMtx, rotationMatrix, moby->rMtx);
}

/* gravityBombShot2Create_Metropolis  100 instructions
 * contract : construct the oriented oClass-108f secondary gravity-bomb shot
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : owner state is dereferenced before its null branch; parent/class matrices
 *            and all five restored ABI arguments are trusted
 *
 * ## GHIDRA DECLARED VOID; A0-A3/T0 ARE POSITION/PVAR/VALUE/OWNER/DIRECTION
 * The owner guber word is read before owner nullity. A live owner supplies parent +0x2524
 * and its Euler matrix; the nominal null arm uses identity. Direction is normalized to
 * length -1, crossed/dotted with matrix row +0x20, converted through sin/cos of half the
 * raw dot, then premultiplied into the moby rotation.
 */
Moby *gravityBombShot2Create_Metropolis(
    const float *position, const float *pvarVector, int value,
    void *ownerState, const float *direction)
{
    Moby *moby = vaMobyCreateFunc_Metropolis(0x108F, 0x80);
    unsigned char *pvars;

    if (moby == 0)
        return 0;
    pvars = (unsigned char *)moby->pVar;
    moby->updateDist = (char)0xFF;
    moby->state = 0;
    moby->modeBits |= 0x100u;
    moby->drawDist = 0xFF;
    gravityBombCopyVector(moby->position, position);
    gravityBombCopyVector(pvars + 0x00, pvarVector);
    GB_I32(pvars, 0x2C) = value;
    gravityBombCopyVector(pvars + 0x40, direction);
    GB_PTR(pvars, 0x30) = ownerState;

    moby->guberMoby = GB_PTR(ownerState, 0x00);
    if (ownerState == 0) {
        moby->pParent = 0;
        matrixInitIdentity3x3_Metropolis(moby->rMtx);
    } else {
        Moby *parent = (Moby *)GB_PTR(ownerState, 0x2524);

        moby->pParent = parent;
        matrixFromEuler3x3_Metropolis(moby->rMtx, parent->rotation);
    }
    {
        float axis[4];

        vecNormalizeToLength_Metropolis(-1.0f, axis, direction);
        gravityBombRotateMatrixTowardAxis(moby, axis);
    }
    return moby;
}

/* gravityBombOClass1091Create_Metropolis  94 instructions
 * contract : construct an oClass-1091 effect aligned to its position-derived axis
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : allocation failure dereferences result +0x68 in the branch delay slot;
 *            optional owner state and its player-moby pointer are trusted
 *
 * ## GHIDRA DECLARED VOID; A0-A3 ARE POSITION/PVAR/VALUE/OWNER
 * Unlike shot two, this object stores no parent/guber. It seeds identity or the owner
 * player moby's Euler matrix, derives movement axis one from position, normalizes it to
 * +1, and applies the same half-dot rotation sequence.
 */
Moby *gravityBombOClass1091Create_Metropolis(
    const float *position, const float *pvarVector, int value,
    void *ownerState)
{
    Moby *moby = vaMobyCreateFunc_Metropolis(0x1091, 0x80);
    unsigned char *pvars = (unsigned char *)moby->pVar;

    if (moby != 0) {
        moby->updateDist = (char)0xFF;
        moby->state = 0;
        moby->modeBits |= 0x100u;
        moby->drawDist = 0xFF;
        gravityBombCopyVector(moby->position, position);
        gravityBombCopyVector(pvars + 0x00, pvarVector);
        GB_I32(pvars, 0x2C) = value;
        GB_PTR(pvars, 0x30) = ownerState;

        if (ownerState == 0) {
            matrixInitIdentity3x3_Metropolis(moby->rMtx);
        } else {
            Moby *ownerMoby = (Moby *)GB_PTR(ownerState, 0x2524);

            matrixFromEuler3x3_Metropolis(
                moby->rMtx, ownerMoby->rotation);
        }
        {
            float axis[4];

            effectMotionGetMovementAxisVector_Metropolis(
                moby->position, axis, 1);
            vecNormalizeToLength_Metropolis(1.0f, axis, axis);
            gravityBombRotateMatrixTowardAxis(moby, axis);
        }
    }
    return moby;
}

static Moby *gravityBombCreatePrimaryOrTertiaryShot(
    int oClass, Moby *parent, const float *position, const float *pvarVector,
    int fieldA, int fieldB, int fieldC, int layoutBase,
    int parentBeforeRegistration)
{
    Moby *moby = vaMobyCreateFunc_Metropolis(oClass, 0x80);
    unsigned char *pvars;

    if (moby == 0)
        return 0;
    pvars = (unsigned char *)moby->pVar;
    moby->state = 0;
    moby->updateDist = (char)0xFF;
    moby->drawDist = 0xFF;
    if (parentBeforeRegistration)
        moby->pParent = parent;
    gravityBombCopyVector(moby->position, position);
    gravityBombCopyVector(pvars + 0x00, pvarVector);
    moby->scale = 0.01f;
    GB_F32(pvars, 0x10) = randomFloatRange_Metropolis(
        0.052359883f, 0.104719765f);
    GB_F32(pvars, 0x14) = randomFloatRange_Metropolis(
        0.052359883f, 0.104719765f);
    GB_I32(pvars, 0x18) = 0;
    GB_PTR(pvars, layoutBase + 0x00) = parent;
    GB_I32(pvars, layoutBase + 0x08) = fieldA;
    GB_I32(pvars, layoutBase + 0x0C) = fieldB;
    GB_I32(pvars, layoutBase + 0x10) = fieldC;
    GB_I32(pvars, layoutBase + 0x04) =
        gravityBombRegisterShotSlot_Metropolis(
            1.0f, 1.0f, 1.0f, moby, 0);
    if (!parentBeforeRegistration)
        moby->pParent = parent;
    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    return moby;
}

/* gravityBombShot1Create_Metropolis  80 instructions
 * contract : construct oClass-108e with the primary-shot pvar linkage layout
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : all six restored arguments and external slot registration are trusted
 *
 * ## A0-A3/T0/T1 ARE PARENT/POSITION/PVAR/FIELD48/FIELD4C/FIELD50
 */
Moby *gravityBombShot1Create_Metropolis(
    Moby *parent, const float *position, const float *pvarVector,
    int field48, int field4C, int field50)
{
    return gravityBombCreatePrimaryOrTertiaryShot(
        0x108E, parent, position, pvarVector,
        field48, field4C, field50, 0x40, 0);
}

/* gravityBombShot3Create_Metropolis  80 instructions
 * contract : construct oClass-1090 with the tertiary-shot pvar linkage layout
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : all six restored arguments and external slot registration are trusted
 *
 * ## A0-A3/T0/T1 ARE PARENT/POSITION/PVAR/FIELD38/FIELD3C/FIELD40
 */
Moby *gravityBombShot3Create_Metropolis(
    Moby *parent, const float *position, const float *pvarVector,
    int field38, int field3C, int field40)
{
    return gravityBombCreatePrimaryOrTertiaryShot(
        0x1090, parent, position, pvarVector,
        field38, field3C, field40, 0x30, 1);
}

static unsigned int gravityBombChooseSwirlColor(void)
{
    int choice;

    if (D_24145C == 0x20) {
        choice = randomIntMod_Metropolis(3);
        return choice != 0 ? 0x0096B3B4u : 0x00699A9Cu;
    }
    if (D_24145C == 0x29) {
        choice = randomIntMod_Metropolis(3);
        return choice != 0 ? 0x00605129u : 0x005A523Eu;
    }
    if (D_24145C == 0x2A) {
        choice = randomIntMod_Metropolis(3);
        return choice != 0 ? D_24691C : D_246918;
    }
    return 0;
}

/* gravityBombShot2EmitSwirlParticleBurst_Metropolis  135 instructions
 * contract : emit one mode-colored spherical swirl particle around shot two
 * confidence: high
 * matchable: NO -- shared particle call has two float plus ten integer ABI lanes
 * risks    : mode globals, transform matrix, parameter words, particle class, and random
 *            bounds are trusted; unsupported modes deliberately use color zero
 *
 * A1 is copied as position while A0 supplies the transform matrix. Radius is random
 * [0.4*D_246924,D_246924]/60*D_2468fc, azimuth is fully random, and elevation is
 * 25..45 degrees. Modes 0x20/0x29/0x2a use distinct random color pairs. The spawn
 * restores enabled/color/parameter/age/max-age lanes omitted by Ghidra.
 */
void gravityBombShot2EmitSwirlParticleBurst_Metropolis(
    Moby *shotMoby, const float *position)
{
    float spawnPosition[4];
    float velocity[4];
    unsigned int parameters[4];
    float radius;
    float azimuth;
    float elevation;
    unsigned int color;
    void *particle;
    int variant;
    int lifetime;

    gravityBombCopyVector(spawnPosition, position);
    radius = randomFloatRange_Metropolis(
        D_246924 * 0.4f, D_246924) * 0.016666668f * D_2468FC;
    azimuth = randomAngleRadians_Metropolis();
    elevation = randomFloatRange_Metropolis(
        0.43633232f, 0.78539819f);
    vecFromSphericalAngles_Metropolis(
        radius, azimuth, elevation, velocity);
    vecTransformByMatrix3_Metropolis(
        velocity, velocity, shotMoby->rMtx);
    color = gravityBombChooseSwirlColor();
    parameters[0] = D_246908;
    parameters[1] = D_24690C;
    parameters[2] = D_246910;
    parameters[3] = D_246914;
    variant = randomIntMod_Metropolis(3) == 0;
    lifetime = randomIntRangeInclusive_Metropolis(120, 150);

    particle = sharedParticle1a50Create_Metropolis(
        1.0f, D_246920, spawnPosition, velocity,
        lifetime, variant,
        1, color, parameters, 0, 40, 60);
    if (particle != 0) {
        float randomScale = randomFloatRange_Metropolis(
            D_246900, D_246904);

        GB_F32(particle, 0x2C) =
            GB_F32(GB_PTR(particle, 0x24), 0x24) * randomScale;
    }
}

static unsigned int gravityBombChooseSparkColor(void)
{
    int choice = randomIntMod_Metropolis(3);
    unsigned int color = choice != 0 ? 0x00605129u : 0x005A523Eu;

    if (D_24145C == 0x20) {
        choice = randomIntMod_Metropolis(3);
        color = choice != 0 ? 0x00364E4Eu : 0x00688383u;
    } else if (D_24145C == 0x29) {
        choice = randomIntMod_Metropolis(3);
        color = choice != 0 ? 0x00605129u : 0x005A523Eu;
    } else if (D_24145C == 0x2A) {
        choice = randomIntMod_Metropolis(3);
        color = choice != 0 ? 0x00263438u : 0x00273538u;
    }
    return color;
}

/* gravityBombShot2EmitSparkParticleBurst_Metropolis  139 instructions
 * contract : emit five transformed type-61 sparks with mode-selected RGB and texture
 * confidence: high
 * matchable: NO -- type-61 spawn has three float plus eight integer ABI lanes
 * risks    : texture table pointer and transform are trusted; five full random sequences
 *            execute even when allocation fails
 *
 * A0 is the shot transform owner and A1 is the spawn position. Each spark gets radius
 * 7.5..15 divided by 60, random azimuth, elevation 25..80 degrees, size 0.06..0.22,
 * lifetime 90..150, alpha endpoints 127, flag -2, and post-spawn render/texture bytes.
 */
void gravityBombShot2EmitSparkParticleBurst_Metropolis(
    Moby *shotMoby, const float *position)
{
    int spark;

    for (spark = 0; spark < 5; ++spark) {
        float velocity[4];
        float radius = randomFloatRange_Metropolis(7.5f, 15.0f) *
            0.016666668f;
        float azimuth = randomAngleRadians_Metropolis();
        float elevation = randomFloatRange_Metropolis(
            0.43633232f, 1.3962634f);
        float size;
        unsigned int color;
        void *particle;

        vecFromSphericalAngles_Metropolis(
            radius, azimuth, elevation, velocity);
        vecTransformByMatrix3_Metropolis(
            velocity, velocity, shotMoby->rMtx);
        size = randomFloatRange_Metropolis(0.06f, 0.22f);
        color = gravityBombChooseSparkColor();
        particle = vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(
            position, (const unsigned int *)velocity,
            randomIntRangeInclusive_Metropolis(90, 150), color,
            -2, 127, 127, 0,
            size * 210000.0f, size * 210000.0f, 0.0043333336f);
        if (particle != 0) {
            int textureChoice = randomIntMod_Metropolis(3);

            GB_U8(particle, 3) = 0x44;
            GB_U8(particle, 2) = D_29315C[textureChoice + 10];
        }
    }
}
