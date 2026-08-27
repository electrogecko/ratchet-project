/* Shield-effect compact emitters, source-joint update, and player gate
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>
#include <stdint.h>

extern unsigned char g_obfStoreA[];                         /* 0x3b6fe0 */
extern int g_renderGameMode_Metropolis;                     /* 0x2412a8 */
extern int g_shieldVisualThemeMode_Metropolis;              /* 0x24145c */
extern int g_shieldSourceJointSuppressMode_Metropolis;      /* 0x247a64 */
extern unsigned int g_shieldSparkDefaultColorA_Metropolis;  /* 0x2479d8 */
extern unsigned int g_shieldSparkDefaultColorB_Metropolis;  /* 0x2479dc */
extern unsigned char *g_partType61TexTable;                 /* 0x29315c */

extern unsigned int g_shieldPreParticleR_Metropolis;        /* 0x247a00 */
extern unsigned int g_shieldPreParticleG_Metropolis;        /* 0x247a04 */
extern unsigned int g_shieldPreParticleB_Metropolis;        /* 0x247a08 */
extern unsigned int g_shieldPreParticleA_Metropolis;        /* 0x247a0c */
extern int g_shieldPreParticleLifetime_Metropolis;          /* 0x247a10 */
extern int g_shieldPreParticleTailA_Metropolis;             /* 0x247a14 */
extern int g_shieldPreParticleTailB_Metropolis;             /* 0x247a18 */
extern float g_shieldPreParticleSpeed_Metropolis;           /* 0x247a1c */
extern int g_shieldPreParticleCount_Metropolis;             /* 0x247a20 */
extern int g_shieldPreParticleSolid_Metropolis;             /* 0x247a24 */
extern float g_shieldPreParticleMinXY_Metropolis;           /* 0x247a28 */
extern float g_shieldPreParticleMaxXY_Metropolis;           /* 0x247a2c */
extern float g_shieldPreParticleMinZ_Metropolis;            /* 0x247a30 */
extern float g_shieldPreParticleMaxZ_Metropolis;            /* 0x247a34 */

extern float randomFloatRange_Metropolis(float minimum, float maximum);
extern float randomSignedFloatRange_Metropolis(
    float minimumMagnitude, float maximumMagnitude);
extern float randomAngleRadians_Metropolis(void);
extern int randomIntMod_Metropolis(int modulus);
extern int randomIntRangeInclusive_Metropolis(int low, int high);
extern void randomScatterVectorSmall_Metropolis(
    float minimum, float maximum, float *out);
extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);
extern void vecFromSphericalAngles_Metropolis(
    float radius, float angleA, float angleB, float *out);
extern void vaPartType04Spawn_Metropolis(
    const float *from, const float *to,
    unsigned int color, unsigned int endColor,
    int lifetime, short tailA, short tailB, int solid);
extern void *vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(
    const float *position, const unsigned int *target,
    int lifetime, unsigned int rgb, int flag,
    int alphaStart, int alphaEnd, int texIndex,
    float heightStart, float heightEnd, float extra);
extern void *vaPartType35SpawnTwoPhaseScaleFade_Metropolis(
    const float *position, short lifetime, unsigned int color,
    int seedMode, int flag, const unsigned int *extra,
    int scaleInt, float heightA, float heightB, float rate);
extern float mode8GetSharedMeterValue_Metropolis(void);
extern void mobyGetJointWorldPosition_Metropolis(
    void *moby, int joint, float *out);
extern void shieldEffectUpdateRingHistoryVisuals_Metropolis(Moby *moby);
extern void shieldEffectDrawShellVisuals_Metropolis(Moby *moby);
extern void shieldEffectEmitLoopParticles_Metropolis(Moby *moby);
int shieldEffectPlayerCanStayActive_Metropolis(
    float shieldAmount, Moby *moby);

static unsigned int shieldDecodeStoreAWord(const unsigned char *field)
{
    union {
        unsigned char bytes[8];
        unsigned int words[2];
    } gathered;
    unsigned int marker = *field;
    unsigned int address;
    unsigned int row;
    unsigned int key;
    int index;

    if (marker == 0)
        return 0;
    address = (unsigned int)(uintptr_t)field;
    row = (address - marker) & 7u;
    for (index = 0; index < 8; ++index) {
        gathered.bytes[index] = g_obfStoreA[
            (((row + (unsigned int)index * 5u) & 7u) * 255u) +
            marker + 1u];
    }
    key = gathered.words[0] ^ address;
    return gathered.words[1] ^ key;
}

static float shieldDecodeStoreAFloat(const unsigned char *field)
{
    union {
        unsigned int word;
        float value;
    } decoded;

    decoded.word = shieldDecodeStoreAWord(field);
    return decoded.value;
}

/* shieldEffectEmitPreSpawnSparkles_Metropolis  111 instructions
 * contract : emit two randomized type-0x61 sparkles with theme-selected color,
 *            equal start/end heights, and a post-spawn texture-frame override
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : theme mode and texture table are trusted; every spawner argument is
 *            restored from the mixed f12-f14/a0-t3 ABI
 *
 * ## THEME SWITCH COVERS TWO DISJOINT MODE SETS
 */
void shieldEffectEmitPreSpawnSparkles_Metropolis(const float *position)
{
    int sparkle;

    for (sparkle = 0; sparkle < 2; ++sparkle) {
        float target[4];
        float height;
        unsigned int rgb;
        int lifetime;
        unsigned char *part;

        randomScatterVectorSmall_Metropolis(
            0.0666666701f, 0.0916666687f, target);
        target[2] = fabsf(target[2]) +
            randomFloatRange_Metropolis(2.0f, 3.5f) *
            0.0166666675f;
        height = randomFloatRange_Metropolis(0.06f, 0.22f);
        rgb = randomIntMod_Metropolis(3) == 0
            ? g_shieldSparkDefaultColorA_Metropolis
            : g_shieldSparkDefaultColorB_Metropolis;

        switch (g_shieldVisualThemeMode_Metropolis) {
        case 0x0C:
        case 0x12:
        case 0x28:
        case 0x2A:
        case 0x2B:
        case 0x2C:
            rgb = randomIntMod_Metropolis(3) == 0
                ? 0x005A523Eu : 0x00605129u;
            break;
        case 0x29:
        case 0x2D:
        case 0x2F:
            rgb = randomIntMod_Metropolis(3) == 0
                ? 0x00273538u : 0x00263438u;
            break;
        default:
            break;
        }

        lifetime = randomIntRangeInclusive_Metropolis(0x5A, 0x96);
        part = (unsigned char *)
            vaPartType61SpawnAlphaMoveWorldOffset_Metropolis(
                position, (const unsigned int *)target, lifetime, rgb,
                -2, 0x7F, 0x7F, 0,
                height * 210000.0f, height * 210000.0f,
                0.00433333358f);
        if (part != 0) {
            part[3] = 0x44;
            part[2] = g_partType61TexTable[
                0x0A + randomIntMod_Metropolis(3)];
        }
    }
}

/* shieldEffectEmitPreSpawnParticles_Metropolis  64 instructions
 * contract : emit configured type-four particles from position with randomized
 *            normalized velocity and separately packed start/end colors
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * hand_reason: NO -- retail rebuilds and copies velocity with MMI `por`, `sq`, `lq`
 * risks    : negative/zero count emits none; color component globals are unmasked
 *
 * ## END COLOR DELIBERATELY OMITS THE ALPHA COMPONENT
 */
void shieldEffectEmitPreSpawnParticles_Metropolis(const float *position)
{
    int emitted;

    for (emitted = 0; emitted < g_shieldPreParticleCount_Metropolis;
         ++emitted) {
        float velocity[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        unsigned int startColor;
        unsigned int endColor;

        velocity[0] = randomFloatRange_Metropolis(
            g_shieldPreParticleMinXY_Metropolis,
            g_shieldPreParticleMaxXY_Metropolis);
        velocity[1] = randomFloatRange_Metropolis(
            g_shieldPreParticleMinXY_Metropolis,
            g_shieldPreParticleMaxXY_Metropolis);
        velocity[2] = randomFloatRange_Metropolis(
            g_shieldPreParticleMinZ_Metropolis,
            g_shieldPreParticleMaxZ_Metropolis);
        vecNormalizeToLength_Metropolis(
            g_shieldPreParticleSpeed_Metropolis * 0.0166666675f,
            velocity, velocity);

        startColor = (g_shieldPreParticleA_Metropolis << 24) |
                     (g_shieldPreParticleB_Metropolis << 16) |
                     (g_shieldPreParticleG_Metropolis << 8) |
                     g_shieldPreParticleR_Metropolis;
        endColor = (g_shieldPreParticleB_Metropolis << 16) |
                   (g_shieldPreParticleG_Metropolis << 8) |
                   g_shieldPreParticleR_Metropolis;
        vaPartType04Spawn_Metropolis(
            position, velocity, startColor, endColor,
            g_shieldPreParticleLifetime_Metropolis,
            (short)g_shieldPreParticleTailA_Metropolis,
            (short)g_shieldPreParticleTailB_Metropolis,
            g_shieldPreParticleSolid_Metropolis);
    }
}

/* shieldEffectUpdateSourceJoint_Metropolis  33 instructions
 * contract : in gameplay mode zero, gate by shared meter/player state/mode 0x28,
 *            refresh owner joint ten into pvar +0x30, then run three visual passes
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar, owner player, and player +0x2524 source moby are trusted
 *
 * ## MODE 0X28 SUPPRESSES JOINT UPDATE AND ALL THREE VISUAL PASSES
 */
void shieldEffectUpdateSourceJoint_Metropolis(Moby *moby)
{
    unsigned char *pvars;
    float shieldAmount;

    if (g_renderGameMode_Metropolis != 0)
        return;
    pvars = (unsigned char *)moby->pVar;
    shieldAmount = mode8GetSharedMeterValue_Metropolis();
    if (shieldEffectPlayerCanStayActive_Metropolis(shieldAmount, moby) &&
        g_shieldSourceJointSuppressMode_Metropolis != 0x28) {
        unsigned char *ownerPlayer = *(unsigned char **)(pvars + 0x40);

        mobyGetJointWorldPosition_Metropolis(
            *(void **)(ownerPlayer + 0x2524), 10,
            (float *)(pvars + 0x30));
        shieldEffectUpdateRingHistoryVisuals_Metropolis(moby);
        shieldEffectDrawShellVisuals_Metropolis(moby);
        shieldEffectEmitLoopParticles_Metropolis(moby);
    }
}

/* shieldEffectEmitSourceSparkParticles_Metropolis  126 instructions
 * contract : emit eight randomized mirrored type-0x35 spark pairs around source,
 *            overriding both successful particles' render byte with 0x74
 * confidence: high
 * matchable: NO -- retail qword-copies source position and direction payloads
 * risks    : source/color are trusted; input color's high byte is ORed, not masked
 *
 * ## FIRST SEED FLAG IS RANDOM PLUS/MINUS ONE; SECOND USES ITS NEGATION
 */
void shieldEffectEmitSourceSparkParticles_Metropolis(
    const float *source, unsigned int colorLow24)
{
    int pair;

    for (pair = 0; pair < 8; ++pair) {
        float position[4];
        float direction[4];
        float baseScale = randomFloatRange_Metropolis(1.0f, 6.0f);
        int seedFlag = randomIntMod_Metropolis(2) != 0 ? 1 : -1;
        float radius = randomFloatRange_Metropolis(0.5f, 6.0f) *
            0.0166666675f;
        float angleA = randomAngleRadians_Metropolis();
        float angleB = randomAngleRadians_Metropolis();
        unsigned char *part;

        vecFromSphericalAngles_Metropolis(
            radius, angleA, angleB, direction);
        position[0] = source[0] +
            randomSignedFloatRange_Metropolis(0.0f, 0.1f);
        position[1] = source[1] +
            randomSignedFloatRange_Metropolis(0.0f, 0.1f);
        position[2] = source[2] +
            randomSignedFloatRange_Metropolis(0.0f, 0.1f);
        position[3] = source[3];

        part = (unsigned char *)vaPartType35SpawnTwoPhaseScaleFade_Metropolis(
            position, 20, colorLow24 | 0x7F000000u, 0,
            seedFlag, (const unsigned int *)direction, 1,
            baseScale * 0.1f, baseScale, 0.0f);
        if (part != 0)
            part[9] = 0x74;

        part = (unsigned char *)vaPartType35SpawnTwoPhaseScaleFade_Metropolis(
            position, 20, 0x7F7F7F7Fu, 1,
            -seedFlag, (const unsigned int *)direction, 1,
            baseScale * 0.04f, baseScale * 0.4f, 0.0f);
        if (part != 0)
            part[9] = 0x74;
    }
}

/* shieldEffectPlayerCanStayActive_Metropolis  122 instructions
 * contract : require shield amount not <= zero, primary state not 0x31,
 *            secondary state not 0x14, and decoded health not <= zero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar owner pointer and obfuscation store are trusted; unordered
 *            (NaN) scalars pass both retail c.le.s comparison gates
 *
 * ## ALL THREE GUARDED FIELDS ARE DECODED INLINE IN RETAIL
 */
int shieldEffectPlayerCanStayActive_Metropolis(
    float shieldAmount, Moby *moby)
{
    unsigned char *pvars;
    unsigned char *player;

    if (shieldAmount <= 0.0f)
        return 0;
    pvars = (unsigned char *)moby->pVar;
    player = *(unsigned char **)(pvars + 0x40);
    if (shieldDecodeStoreAWord(player + 0x19E4) == 0x31u)
        return 0;
    if (shieldDecodeStoreAWord(player + 0x19E6) == 0x14u)
        return 0;
    return !(shieldDecodeStoreAFloat(player + 0x2476) <= 0.0f);
}
