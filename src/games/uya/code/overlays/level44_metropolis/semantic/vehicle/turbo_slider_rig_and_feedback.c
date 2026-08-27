/* Turbo-slider rig initialization/manipulators and local occupant feedback.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

typedef struct TurboSliderQword {
    unsigned int word[4];
} TurboSliderQword;

extern int D_24145C;
extern float D_246C00;
extern float D_246C04;
extern float D_246D28[4];
extern float D_246D38[4];
extern float D_249810[4];
extern unsigned char D_24A040[];

extern void playerPlaySound_Metropolis(int sound, void *soundContext);
extern void quatFromAxisAngle_Metropolis(
    float angle, float *outQuaternion, int axis);
extern float springAngleToTarget_Metropolis(
    float target, float springGain, float damping, float maxVelocity,
    float *angle, float *velocity, int direction);
extern void quatFromEulerXYZ_Metropolis(
    float *outQuaternion, const float *euler);

#define TS_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))
#define TS_U32(base, offset) \
    (*(unsigned int *)((unsigned char *)(base) + (offset)))
#define TS_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define TS_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define TS_U16(base, offset) \
    (*(unsigned short *)((unsigned char *)(base) + (offset)))
#define TS_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))

static void turboSliderConfigureLocalImpactFeedback(int playerIndex)
{
    unsigned char *feedback = D_24A040 + playerIndex * 0x460;

    TS_F32(feedback, 0x20) = 0.3f;
    TS_U32(feedback, 0x28) = 24;
    TS_U32(feedback, 0x2C) = 0;
    TS_F32(feedback, 0x30) = 0.1f;
    TS_U32(feedback, 0x38) = 24;
    TS_U32(feedback, 0x2C) = 0;
    TS_F32(feedback, 0x40) = 0.01f;
    TS_U32(feedback, 0x48) = 24;
    TS_U32(feedback, 0x2C) = 0;
}

static int turboSliderNotifyActiveOccupant(unsigned char *player)
{
    if (player == 0 || TS_U8(player, 0x1A14) == 0) {
        return -1;
    }

    playerPlaySound_Metropolis(0x12, TS_PTR(player, 0x2534));
    return TS_U8(player, 0x24C9);
}

/* turboSliderChildPilotEffectCallback_Metropolis  103 instructions
 * contract : apply a three-channel local feedback envelope to active pilot and
 *            passenger occupants
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : local-player indices directly select unchecked 0x460-byte records;
 *            retail repeats every index load and store
 *
 * ## THIS IS THE HOVERSHIP CALLBACK'S LOWER-AMPLITUDE SIBLING
 * Each nonnull active-local occupant hears player sound 0x12 through +0x2534.
 * Its D_24A040 record receives amplitudes 0.3/0.1/0.01, duration 24 for all
 * three channels, and zero at shared reset word +0x2c after each channel.
 * Unlike the hovership sibling, no final moby sound is played.
 */
void turboSliderChildPilotEffectCallback_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *child = (unsigned char *)TS_PTR(pvars, 0x6D0);
    int localIndex;

    localIndex = turboSliderNotifyActiveOccupant(
        (unsigned char *)TS_PTR(child, 0x2D8));
    if (localIndex >= 0) {
        turboSliderConfigureLocalImpactFeedback(localIndex);
    }

    localIndex = turboSliderNotifyActiveOccupant(
        (unsigned char *)TS_PTR(child, 0x2DC));
    if (localIndex >= 0) {
        turboSliderConfigureLocalImpactFeedback(localIndex);
    }
}

/* turboSliderUpdateSideManipulatorGroup_Metropolis  80 instructions
 * contract : refresh a rear/side three-manipulator group when one of source
 *            angles 0/1 changes by at least 0.0005
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : input index is unchecked; only callers' indices zero and one map
 *            to intentional groups
 *
 * ## INPUT ZERO MAPS TO GROUP 8; INPUT ONE MAPS TO GROUP 11 AND NEGATES
 * The first two quaternions rotate about axis zero by signed angle and its
 * negative. The third uses raw angle * 0.42, then its scale becomes
 * `{1, 1, 1 - rawAngle*1.15}`. Retail updates on unordered/NaN differences too,
 * hence the negated strict-less test rather than a conventional `>=` spelling.
 */
void turboSliderUpdateSideManipulatorGroup_Metropolis(
    void *pvarPointer, int inputIndex)
{
    unsigned char *pvars = (unsigned char *)pvarPointer;
    float sourceAngle = TS_F32(pvars, 0x6B0 + inputIndex * 4);
    float cachedAngle = TS_F32(pvars, 0x6C0 + inputIndex * 4);
    float difference = sourceAngle - cachedAngle;
    int groupIndex = 0;
    float sign = 1.0f;

    if (difference < 0.0f) {
        difference = -difference;
    }
    if (difference < 0.0005f) {
        return;
    }

    if (inputIndex == 0) {
        groupIndex = 8;
    } else if (inputIndex == 1) {
        groupIndex = 11;
        sign = -1.0f;
    }

    TS_F32(pvars, 0x6C0 + inputIndex * 4) = sourceAngle;
    quatFromAxisAngle_Metropolis(
        sourceAngle * sign,
        (float *)(pvars + 0x1F0 + groupIndex * 0x40), 0);
    quatFromAxisAngle_Metropolis(
        -(sourceAngle * sign),
        (float *)(pvars + 0x1F0 + (groupIndex + 1) * 0x40), 0);
    quatFromAxisAngle_Metropolis(
        sourceAngle * 0.42f,
        (float *)(pvars + 0x1F0 + (groupIndex + 2) * 0x40), 0);
    TS_F32(pvars, 0x200 + (groupIndex + 2) * 0x40) = 1.0f;
    TS_F32(pvars, 0x204 + (groupIndex + 2) * 0x40) = 1.0f;
    TS_F32(pvars, 0x208 + (groupIndex + 2) * 0x40) =
        1.0f - sourceAngle * 1.15f;
}

/* turboSliderUpdateFrontManipulatorGroup_Metropolis  107 instructions
 * contract : refresh front three-manipulator groups for source angles 2/3,
 *            including a damped secondary angle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : indices other than two/three leave retail null spring pointers;
 *            callers provide only the valid pair
 *
 * ## INPUT TWO MAPS TO GROUP ZERO; INPUT THREE MAPS TO GROUP FOUR AND NEGATES
 * The primary axis-zero quaternion sees signed source angle. The spring target
 * is the raw source angle because the sign is applied twice; gain is 0.035,
 * damping 0.05, max velocity zero, direction zero. Its result rotates the next
 * manipulator on axis two. The third uses raw angle * 0.32 on axis one and the
 * same `{1,1,1-angle*1.15}` scale rule as the side group.
 */
void turboSliderUpdateFrontManipulatorGroup_Metropolis(
    void *pvarPointer, int inputIndex)
{
    unsigned char *pvars = (unsigned char *)pvarPointer;
    float sourceAngle = TS_F32(pvars, 0x6B0 + inputIndex * 4);
    float cachedAngle = TS_F32(pvars, 0x6C0 + inputIndex * 4);
    float difference = sourceAngle - cachedAngle;
    float *dampedAngle = 0;
    float *dampVelocity = 0;
    int groupIndex = 0;
    float sign = 1.0f;
    float signedAngle;

    if (difference < 0.0f) {
        difference = -difference;
    }
    if (difference < 0.001f) {
        return;
    }

    if (inputIndex == 2) {
        dampedAngle = (float *)(pvars + 0x6E0);
        dampVelocity = (float *)(pvars + 0x6E4);
    } else if (inputIndex == 3) {
        sign = -1.0f;
        groupIndex = 4;
        dampedAngle = (float *)(pvars + 0x6E8);
        dampVelocity = (float *)(pvars + 0x6EC);
    }

    signedAngle = sourceAngle * sign;
    TS_F32(pvars, 0x6C0 + inputIndex * 4) = sourceAngle;
    quatFromAxisAngle_Metropolis(
        signedAngle,
        (float *)(pvars + 0x1F0 + groupIndex * 0x40), 0);
    springAngleToTarget_Metropolis(
        signedAngle * sign, 0.035f, 0.05f, 0.0f,
        dampedAngle, dampVelocity, 0);
    quatFromAxisAngle_Metropolis(
        *dampedAngle,
        (float *)(pvars + 0x1F0 + (groupIndex + 1) * 0x40), 2);
    quatFromAxisAngle_Metropolis(
        sourceAngle * 0.32f,
        (float *)(pvars + 0x1F0 + (groupIndex + 2) * 0x40), 1);
    TS_F32(pvars, 0x200 + (groupIndex + 2) * 0x40) = 1.0f;
    TS_F32(pvars, 0x204 + (groupIndex + 2) * 0x40) = 1.0f;
    TS_F32(pvars, 0x208 + (groupIndex + 2) * 0x40) =
        1.0f - sourceAngle * 1.15f;
}

static void turboSliderClearQword(void *pvars, int offset)
{
    TurboSliderQword zero = {{0, 0, 0, 0}};
    *(TurboSliderQword *)((unsigned char *)pvars + offset) = zero;
}

/* turboSliderInitRig_Metropolis  123 instructions
 * contract : reset child durability, route/aim/motion state, source-angle
 *            caches, all four manipulator groups, and mirrored lean quaternions
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : route-table and child pointers are trusted; retail uses aligned sq
 *            clears and writes four global derived-angle entries as a side effect
 *
 * ## CHILD DURABILITY HAS THREE GAME-MODE CASES
 * Mode 0x12 uses D_246C04, mode 0x14 uses literal 200, and every other mode uses
 * D_246C00. Both health words +0x308/+0x30c receive the selected value after
 * effect vector +0x270 and speed +0x310 are cleared.
 *
 * ## ROUTE FIELDS AND FOUR GLOBAL DERIVED VALUES ARE SEEDED BEFORE RIG UPDATES
 * Route +0x80/+0x70 feed pVar +0x700/+0x6d8. Four source angles +0x6b0 clear,
 * caches +0x6c0 become -1, and D_249810[i] becomes
 * `D_246D38[i] + abs(D_246D28[i])`, forcing all four group updates.
 *
 * Finally manipulator 3 receives Euler `{rigEulerX, turnLean, 0}` and
 * manipulator 7 receives `{rigEulerX, -turnLean, 0}`.
 */
void turboSliderInitRig_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *child = (unsigned char *)TS_PTR(pvars, 0x6D0);
    unsigned char *routeTable = (unsigned char *)TS_PTR(pvars, 0x720);
    float health;
    float euler[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    int i;

    turboSliderClearQword(child, 0x270);
    TS_U32(child, 0x310) = 0;
    if (D_24145C == 0x12) {
        health = D_246C04;
    } else if (D_24145C == 0x14) {
        health = 200.0f;
    } else {
        health = D_246C00;
    }
    TS_F32(child, 0x308) = health;
    TS_F32(child, 0x30C) = health;

    TS_U32(pvars, 0x6F8) = 0;
    turboSliderClearQword(pvars, 0x620);
    TS_U32(pvars, 0x700) = TS_U32(routeTable, 0x80);
    turboSliderClearQword(pvars, 0x6A0);
    TS_U32(pvars, 0x704) = 0;
    turboSliderClearQword(pvars, 0x630);
    TS_U32(pvars, 0x708) = 0;
    turboSliderClearQword(pvars, 0x640);
    TS_U16(pvars, 0x718) = 0;
    turboSliderClearQword(pvars, 0x650);
    TS_U16(pvars, 0x71A) = 0;
    TS_U32(pvars, 0x6DC) = 0;
    TS_U32(pvars, 0x6D4) = 0;
    TS_F32(pvars, 0x724) = -999.0f;
    TS_U32(pvars, 0x6D8) = TS_U32(routeTable, 0x70);
    TS_I32(pvars, 0x72C) = -1;
    TS_U8(pvars, 0x714) = 0;
    TS_U8(pvars, 0x713) = 0;
    TS_U32(pvars, 0x7A4) = 0;
    TS_U32(pvars, 0x7A8) = 0;
    TS_U16(pvars, 0x710) = 0;
    TS_U32(pvars, 0x6F0) = 0;
    TS_U32(pvars, 0x6F4) = 0;
    TS_U32(pvars, 0x74C) = 0;
    TS_U32(pvars, 0x750) = 0;
    TS_U32(pvars, 0x70C) = 0;
    TS_U16(pvars, 0x71C) = 0;
    TS_U16(pvars, 0x71E) = 0;
    TS_U32(pvars, 0x728) = 0;
    TS_U32(pvars, 0x730) = 0;
    TS_U32(pvars, 0x6E8) = 0;
    TS_U32(pvars, 0x6E0) = 0;

    for (i = 0; i < 4; ++i) {
        TS_F32(pvars, 0x6B0 + i * 4) = 0.0f;
        TS_F32(pvars, 0x6C0 + i * 4) = -1.0f;
        D_249810[i] = D_246D38[i] +
            (D_246D28[i] < 0.0f ? -D_246D28[i] : D_246D28[i]);
    }

    turboSliderUpdateSideManipulatorGroup_Metropolis(pvars, 0);
    turboSliderUpdateSideManipulatorGroup_Metropolis(pvars, 1);
    turboSliderUpdateFrontManipulatorGroup_Metropolis(pvars, 2);
    turboSliderUpdateFrontManipulatorGroup_Metropolis(pvars, 3);

    euler[0] = TS_F32(pvars, 0x6F0);
    euler[1] = TS_F32(pvars, 0x74C);
    quatFromEulerXYZ_Metropolis((float *)(pvars + 0x2B0), euler);
    euler[1] = -TS_F32(pvars, 0x74C);
    quatFromEulerXYZ_Metropolis((float *)(pvars + 0x3B0), euler);
}
