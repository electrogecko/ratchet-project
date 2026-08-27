/* Hovership rig initialization and joint-effect placement
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_levelId_Metropolis;                              /* 0x24145c */
extern unsigned int D_2440A0[4];                              /* 0x2440a0 */
extern unsigned char g_hovershipJointEffectSourceA[16];       /* 0x247160 */
extern unsigned char g_hovershipJointEffectSourceB[16];       /* 0x247170 */
extern unsigned char g_hovershipJointEffectSourceC[16];       /* 0x247180 */
extern float g_hovershipJointPositionJitter;                  /* 0x247190 */
extern float g_hovershipJointAngleMinimum;                    /* 0x247194 */
extern float g_hovershipJointAngleMaximum;                    /* 0x247198 */
extern float g_hovershipJointScaleMinimum;                    /* 0x24719c */
extern float g_hovershipJointScaleMaximum;                    /* 0x2471a0 */

extern void mobyAttachManipulator_Metropolis(
    Moby *moby, int joint, void *manipulator);                 /* 0x46b818 */
extern void matrixInitIdentity3x3_Metropolis(float *matrix);   /* 0x452688 */
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previous);                     /* 0x475180 */
extern float angleSubWrapPi_Metropolis(float lhs, float rhs); /* 0x452f50 */
extern void mobyGetJointWorldPosition_Metropolis(
    Moby *moby, int joint, float *out);                       /* 0x46bb60 */
extern void func_0047B998(float *vector, float amplitude);    /* 0x47b998 */
extern float randomFloatRange_Metropolis(float lo, float hi); /* 0x474788 */
extern void vecFromSphericalAngles_Metropolis(
    float radius, float azimuth, float elevation, float *out); /* 0x474bc0 */
extern void vecScale_Metropolis(
    float scale, float *out, const float *in);                /* 0x451f48 */
extern void vaPartType4aSpawnScaleFromSource_Metropolis(
    Moby *moby, const float *position, const float *velocity,
    const void *source, int enabled);                         /* 0x494058 */

typedef struct HovershipRawQword {
    unsigned int word[4];
} HovershipRawQword;

typedef struct HovershipVec4 {
    float x, y, z, w;
} HovershipVec4;

#define PV_MANIPULATOR_A        0x0090
#define PV_MANIPULATOR_B        0x0110
#define PV_MANIPULATOR_C        0x0190
#define PV_MANIPULATOR_STRIDE   0x0040
#define PV_BASE_MATRIX          0x02D0
#define PV_LINKED_VEHICLE       0x0384
#define PV_EFFECT_INTENSITY     0x0310

/* hovershipUpdateManipulators_Metropolis  163 instructions
 * contract : initialize hovership pvars, attach six manipulators, and snapshot pose
 * confidence: high
 * matchable: NO -- retail uses ten aligned R5900 qword stores/copies
 * risks    : field names describe observed use; all moby, pClass, and pVar pointers are trusted
 *
 * ## THIS IS A ONE-TIME RIG INITIALIZER DESPITE ITS UPDATE NAME
 *
 * Four qwords at +0x290/+0x2a0/+0x2b0/+0x3f0 are cleared before any scalar state. Two
 * records in each of the +0x90/+0x110/+0x190 manipulator families are then attached only
 * when that record's +1 active byte is zero, to joints 4/5, 2/3, and 9/10 respectively.
 *
 * ## LEVEL ID SELECTS BOTH A FLOAT AND A SHORT
 *
 * Levels 0x12 and 0x14 select (400.0,400), 0x1a selects (300.0,300), 0x1d selects
 * (100.0,100), and every other level selects (150.0,150). The values are written to
 * pvar +0x30/+0x34 independently even though each observed pair is numerically equal.
 *
 * ## THE IDENTITY INITIALIZATION IS IMMEDIATELY OVERWRITTEN
 *
 * `matrixInitIdentity3x3(pvar+0x2d0)` runs before all three 16-byte rows are replaced by
 * moby rMtx +0xc0/+0xd0/+0xe0. Preserve that otherwise dead call. State is set to zero with
 * previous state two before the position and rotation snapshots, and the global qword at
 * 0x2440a0 is copied into +0x3c0 rather than synthesized.
 */
void hovershipUpdateManipulators_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    HovershipRawQword zero = {{0}};
    float levelValue;
    short levelTicks;
    int levelId;
    int i;

    *(HovershipRawQword *)(pvars + 0x290) = zero;
    *(HovershipRawQword *)(pvars + 0x2A0) = zero;
    *(HovershipRawQword *)(pvars + 0x2B0) = zero;
    *(HovershipRawQword *)(pvars + 0x3F0) = zero;
    *(int *)(pvars + 0x350) = 0;
    *(int *)(pvars + 0x354) = 0;

    levelId = g_levelId_Metropolis;
    if (levelId == 0x12 || levelId == 0x14) {
        levelValue = 400.0f;
        levelTicks = 400;
    } else if (levelId == 0x1A) {
        levelValue = 300.0f;
        levelTicks = 300;
    } else if (levelId == 0x1D) {
        levelValue = 100.0f;
        levelTicks = 100;
    } else {
        levelValue = 150.0f;
        levelTicks = 150;
    }
    *(short *)(pvars + 0x34) = levelTicks;
    *(float *)(pvars + 0x30) = levelValue;

    pvars[0x58] = 30;
    pvars[0x5A] = 32;
    pvars[0x3E] = 3;
    moby->scale = *(float *)((unsigned char *)moby->pClass + 0x24) * 0.8f;
    *(float *)(pvars + 0x368) = moby->position[2];
    *(HovershipRawQword *)(pvars + 0x2C0) = zero;
    *(float *)(pvars + 0x390) = 0.043633234f;
    *(int *)(pvars + 0x3AC) = -1;
    *(int *)(pvars + 0x3D4) = 8;
    *(int *)(pvars + 0x3D8) = 25;
    *(int *)(pvars + 0x3DC) = 5;
    *(int *)(pvars + 0x3E0) = 60;
    *(int *)(pvars + 0x388) = 0;
    *(int *)(pvars + 0x38C) = 0;
    *(int *)(pvars + 0x394) = 0;
    *(int *)(pvars + 0x39C) = 0;
    *(int *)(pvars + 0x398) = 0;
    *(int *)(pvars + 0x3A0) = 0;
    *(int *)(pvars + 0x360) = 0;
    *(int *)(pvars + 0x364) = 0;
    *(int *)(pvars + 0x3A4) = 0;
    *(int *)(pvars + 0x3A8) = 0;
    pvars[0x380] = 0;
    pvars[0x381] = 0;
    *(int *)(pvars + 0x3B8) = 0;
    *(short *)(pvars + 0x37E) = 0;
    *(int *)(pvars + 0x374) = 0;
    *(int *)(pvars + 0x378) = 0;
    *(short *)(pvars + 0x37C) = 0;
    *(int *)(pvars + 0x3E4) = 0;
    *(int *)(pvars + 0x3E8) = 0;

    for (i = 0; i < 2; ++i) {
        unsigned char *a = pvars + PV_MANIPULATOR_A + i * PV_MANIPULATOR_STRIDE;
        unsigned char *b = pvars + PV_MANIPULATOR_B + i * PV_MANIPULATOR_STRIDE;
        unsigned char *c = pvars + PV_MANIPULATOR_C + i * PV_MANIPULATOR_STRIDE;

        if (a[1] == 0)
            mobyAttachManipulator_Metropolis(moby, i + 4, a);
        if (b[1] == 0)
            mobyAttachManipulator_Metropolis(moby, i + 2, b);
        if (c[1] == 0)
            mobyAttachManipulator_Metropolis(moby, i + 9, c);
    }

    matrixInitIdentity3x3_Metropolis((float *)(pvars + PV_BASE_MATRIX));
    *(int *)(pvars + 0x3BC) = 1;
    *(HovershipRawQword *)(pvars + 0x3C0) =
        *(const HovershipRawQword *)D_2440A0;
    mobySetStateAndRememberPrevious_Metropolis(moby, 0, 2);
    *(HovershipRawQword *)(pvars + 0x420) =
        *(const HovershipRawQword *)moby->position;
    *(HovershipRawQword *)(pvars + 0x2D0) =
        *(const HovershipRawQword *)(moby->rMtx + 0);
    *(HovershipRawQword *)(pvars + 0x2E0) =
        *(const HovershipRawQword *)(moby->rMtx + 4);
    *(HovershipRawQword *)(pvars + 0x2F0) =
        *(const HovershipRawQword *)(moby->rMtx + 8);
}

/* hovershipUpdateJointEffects_Metropolis  140 instructions
 * contract : emit three source-scaled particles from joints six and seven
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * hand_reason: NO -- retail zeroes velocity with MMI `por` followed by aligned `sq`
 * risks    : the five floats and three 16-byte source records are opaque data constants
 *
 * ## GHIDRA LOST THE SECOND ANGLE AND EVERY PARTICLE ARGUMENT
 *
 * The wrapped elevation is `angleSubWrapPi(moby+0xf4,pvar+0x2c4)`; azimuth comes from
 * pvar +0x2c8. Each spawn is `(moby, position, velocity, source, 1)` in a0-a3/t0.
 * Ghidra renders all three as zero-argument calls and invents incomplete random bounds.
 *
 * ## THREE POSITIONS ARE JITTERED INDEPENDENTLY, BUT VELOCITY SCALING IS CUMULATIVE
 *
 * Each joint position is copied three times and each copy receives its own xyz jitter using
 * the amplitude at 0x247190. The first source at 0x247160 sees the spherical velocity directly.
 * The second source sees that vector scaled once by random[0x24719c,0x2471a0]; the third sees
 * the already-scaled vector multiplied by a second independent sample from the same range.
 *
 * The intensity is linked-vehicle +0x310 divided by the retail constant 0.40000004 and clamped
 * to [0.5,1]. No null check protects pvar +0x384 before that dereference.
 */
void hovershipUpdateJointEffects_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    float elevation = angleSubWrapPi_Metropolis(
        moby->rotation[1], *(float *)(pvars + 0x2C4));
    float azimuth = *(float *)(pvars + 0x2C8);
    unsigned char *linked = *(unsigned char **)(pvars + PV_LINKED_VEHICLE);
    float intensity = *(float *)(linked + PV_EFFECT_INTENSITY) / 0.40000004f;
    HovershipVec4 velocity = {0.0f, 0.0f, 0.0f, 0.0f};
    int i;

    if (intensity > 1.0f)
        intensity = 1.0f;
    else if (intensity < 0.5f)
        intensity = 0.5f;

    for (i = 0; i < 2; ++i) {
        HovershipVec4 jointPosition;
        HovershipVec4 positionA;
        HovershipVec4 positionB;
        HovershipVec4 positionC;
        float angle;
        float scale;

        mobyGetJointWorldPosition_Metropolis(moby, i == 0 ? 6 : 7,
                                              (float *)&jointPosition);
        jointPosition.w = 0.0f;
        positionA = jointPosition;
        positionB = jointPosition;
        positionC = jointPosition;
        func_0047B998((float *)&positionA, g_hovershipJointPositionJitter);
        func_0047B998((float *)&positionB, g_hovershipJointPositionJitter);
        func_0047B998((float *)&positionC, g_hovershipJointPositionJitter);

        angle = randomFloatRange_Metropolis(
            g_hovershipJointAngleMinimum, g_hovershipJointAngleMaximum);
        vecFromSphericalAngles_Metropolis(
            -(angle * (1.0f / 60.0f)) * intensity,
            azimuth, elevation, (float *)&velocity);
        vaPartType4aSpawnScaleFromSource_Metropolis(
            moby, (float *)&positionA, (float *)&velocity,
            g_hovershipJointEffectSourceA, 1);

        scale = randomFloatRange_Metropolis(
            g_hovershipJointScaleMinimum, g_hovershipJointScaleMaximum);
        vecScale_Metropolis(scale, (float *)&velocity, (float *)&velocity);
        vaPartType4aSpawnScaleFromSource_Metropolis(
            moby, (float *)&positionB, (float *)&velocity,
            g_hovershipJointEffectSourceB, 1);

        scale = randomFloatRange_Metropolis(
            g_hovershipJointScaleMinimum, g_hovershipJointScaleMaximum);
        vecScale_Metropolis(scale, (float *)&velocity, (float *)&velocity);
        vaPartType4aSpawnScaleFromSource_Metropolis(
            moby, (float *)&positionC, (float *)&velocity,
            g_hovershipJointEffectSourceC, 1);
    }
}
