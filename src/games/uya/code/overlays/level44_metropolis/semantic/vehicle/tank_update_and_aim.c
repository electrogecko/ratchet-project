/* Tank manipulator, aim-rotation, and main update logic
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern float D_246D58;                                    /* 0x246d58 */
extern float D_246DC0;                                    /* 0x246dc0 */
extern float D_246DC4;                                    /* 0x246dc4 */
extern float D_246DC8;                                    /* 0x246dc8 */
extern float D_246DCC;                                    /* 0x246dcc */
extern float D_246DD0;                                    /* 0x246dd0 */
extern unsigned char D_1A5FB8;                            /* 0x1a5fb8 */

extern float angleAddWrapPi_Metropolis(float angle, float add);
extern void quatFromAxisAngle_Metropolis(
    float angle, float *outQuaternion, int axis);
extern void mobyBuildJointWorldMatrix_Metropolis(
    Moby *moby, int joint, float *outMatrix);
extern void vecScale_Metropolis(
    float scale, float *out, const float *in);
extern int playerResolveRelativeLineTrace_Metropolis(
    float radius, void *player, const float *origin,
    const float *direction, float *outStart, float *outDirection,
    Moby *sourceMoby, int arg6, int arg7, int arg8, int arg9);
extern void vaFastDecTimeInt_Metropolis(int *timer);
extern Moby *gravityBombShot3Create_Metropolis(
    Moby *parent, const float *position, const float *direction,
    int arg3, Moby *sourceMoby, void *sourcePlayer);
extern void vehicleWeaponNetEventCreateForPlayer_Metropolis(
    void *player, int eventType, Moby *spawnedMoby, void *arg3,
    const float *traceStart);

extern void matrixCopy3x3To4x4_Metropolis(
    float *out, const float *in);
extern float vecDot3_Metropolis(const float *a, const float *b);
extern void vecCross_Metropolis(
    float *out, const float *a, const float *b);
extern float vaFastArcTan_Metropolis(float y, float x);
extern void matrixFromEuler4x4Scalar_Metropolis(
    float *out, const float *angles);
extern void matrixMultiply4x4_Metropolis(
    float *out, const float *a, const float *b);
extern void vecTransformByMatrix4_Metropolis(
    float *out, const float *in, const float *matrix);
extern void springAngleToTarget_Metropolis(
    float target, float rate, float damping, float maxStep,
    float *value, float *velocity, int mode);
extern void matrixExtractEulerLikeRotation_Metropolis(
    const float *matrix, float *rotation);

extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern void mobyRegisterTrackedMoby_Metropolis(Moby *moby, int slot);
extern void effectMotionMeasureGroundClearanceAtPoint_Metropolis(
    const float *point, Moby *moby, float *outPoint);
extern int func_0x00197588(int kind);
extern void vehicleChildRegisterCallbacks_Metropolis(
    int type, void (*init)(Moby *), void *arg2, void *arg3,
    void *arg4, void *arg5, void *arg6, void *arg7);
extern void *vehicleChildSpawn_Metropolis(
    float scale, int type, Moby *owner, int handle, int classId, int arg4);
extern void mobyAttachManipulator_Metropolis(
    Moby *moby, int sequence, void *manipulator);
extern void mobySetStateAndRememberPrevious_Metropolis(
    void *moby, int state, int previousState);
extern int vaGetLocalPlayerIndexForPlayer_Metropolis(void *player);
extern void vecMoveTowardByMaxStep_Metropolis(
    float maxStep, float *position, const float *target);
extern void tankUpdatePilotControlAndWeapon_Metropolis(Moby *moby);
extern void vehicleChildSpawnDelayedDeathEffect_Metropolis(
    void *child, Moby *moby);
extern void vaRegisterDrawFunction_Metropolis(
    void (*callback)(Moby *), Moby *moby);
extern void tankChildInit_Metropolis(Moby *moby);
extern void tankDrawCallback_Metropolis(Moby *moby);

static void tankCopyVec4(void *destination, const void *source)
{
    unsigned int *out = (unsigned int *)destination;
    const unsigned int *in = (const unsigned int *)source;
    int component;

    for (component = 0; component < 4; ++component)
        out[component] = in[component];
}

/* tankUpdateManipulators_Metropolis  140 instructions
 * contract : update yaw/pitch quaternions, trace the weapon line, and fire on input
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player/control/child pointers are trusted; retail qword-copies one
 *            joint-matrix row before a ten-integer-argument line-trace call
 *
 * ## YAW USES RAW QUADRATIC INPUT; PITCH APPLIES A 0.07 DEADBAND FIRST
 */
void tankUpdateManipulators_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *child = *(unsigned char **)(pvars + 0x160);
    unsigned char *player = *(unsigned char **)(child + 0x2D8);
    unsigned char *controls = *(unsigned char **)(player + 0x2534);
    float jointMatrix[16];
    float traceOrigin[4];
    float traceDirection[4];
    float input;
    float delta;
    float angle;

    input = *(float *)(controls + 0x100);
    delta = input * fabsf(input) * D_246DC0;
    angle = angleAddWrapPi_Metropolis(
        *(float *)(pvars + 0x150), delta);
    *(float *)(pvars + 0x150) = angle;
    if (angle > D_246DC4)
        *(float *)(pvars + 0x150) = D_246DC4;
    if (*(float *)(pvars + 0x150) < -D_246DC4)
        *(float *)(pvars + 0x150) = -D_246DC4;
    quatFromAxisAngle_Metropolis(
        *(float *)(pvars + 0x150), (float *)(pvars + 0x80), 2);

    input = *(float *)(controls + 0x104);
    if (fabsf(input) < 0.0700000003f)
        input = 0.0f;
    else
        input = (input - 0.0700000003f) / 0.9300000072f;
    delta = input * fabsf(input) * D_246DD0;
    angle = angleAddWrapPi_Metropolis(
        *(float *)(pvars + 0x154), delta);
    *(float *)(pvars + 0x154) = angle;
    if (angle > D_246DC8)
        *(float *)(pvars + 0x154) = D_246DC8;
    if (*(float *)(pvars + 0x154) < D_246DCC)
        *(float *)(pvars + 0x154) = D_246DCC;
    quatFromAxisAngle_Metropolis(
        *(float *)(pvars + 0x154), (float *)(pvars + 0xC0), 1);

    mobyBuildJointWorldMatrix_Metropolis(moby, 2, jointMatrix);
    tankCopyVec4(traceOrigin, &jointMatrix[12]);
    vecScale_Metropolis(
        0.7833333611f, traceDirection, &jointMatrix[0]);
    *(int *)(pvars + 0x164) =
        playerResolveRelativeLineTrace_Metropolis(
            0.0055555557f, player, traceOrigin, traceDirection,
            (float *)(pvars + 0x120), (float *)(pvars + 0x130),
            moby, 0, 0, 0, 0);

    vaFastDecTimeInt_Metropolis((int *)(pvars + 0x168));
    if (*(int *)(pvars + 0x168) <= 0 &&
        (*(unsigned int *)(controls + 0x1A4) & 0x28u) != 0) {
        Moby *shot = gravityBombShot3Create_Metropolis(
            moby, traceOrigin, traceDirection, 0, moby, player);

        vehicleWeaponNetEventCreateForPlayer_Metropolis(
            player, 5, shot, 0, (const float *)(pvars + 0x120));
        *(int *)(pvars + 0x168) = 0x3C;
    }
}

/* tankBuildWeaponAimRotation_Metropolis  168 instructions
 * contract : spring target yaw into a corrected basis and preserve output lane two
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : dot/sqrt is intentionally unclamped; cross-z 0.99 skips both basis
 *            corrections; three independent input floats occupy f12-f14
 *
 * ## THE FINAL EULER EXTRACTION'S THIRD WORD IS DISCARDED AND RESTORED
 */
void tankBuildWeaponAimRotation_Metropolis(
    const float *baseMatrix, float *outRotation, float *springVelocity,
    const float *targetVector, float springRate, float springDamping,
    float springMaxStep)
{
    float matrix[16];
    float correctionMatrix[16];
    float cross[4];
    float angles[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float sprungAngle = 0.0f;
    float dot;
    float targetAngle;
    float yawCorrection = 0.0f;
    float pitchCorrection = 0.0f;
    float preservedLane2 = outRotation[2];

    matrixCopy3x3To4x4_Metropolis(matrix, baseMatrix);
    dot = vecDot3_Metropolis(targetVector, &matrix[8]);
    targetAngle = vaFastArcTan_Metropolis(
        dot, sqrtf(1.0f - dot * dot));
    vecCross_Metropolis(cross, targetVector, &matrix[8]);

    if (cross[2] < 0.9900000095f) {
        yawCorrection = vaFastArcTan_Metropolis(cross[0], cross[1]);
        angles[0] = 0.0f;
        angles[1] = 0.0f;
        angles[2] = -yawCorrection;
        matrixFromEuler4x4Scalar_Metropolis(correctionMatrix, angles);
        matrixMultiply4x4_Metropolis(
            matrix, correctionMatrix, matrix);
        vecTransformByMatrix4_Metropolis(
            cross, cross, correctionMatrix);

        pitchCorrection = vaFastArcTan_Metropolis(cross[2], cross[0]);
        angles[0] = 0.0f;
        angles[1] = -pitchCorrection;
        angles[2] = 0.0f;
        matrixFromEuler4x4Scalar_Metropolis(correctionMatrix, angles);
        matrixMultiply4x4_Metropolis(
            matrix, correctionMatrix, matrix);
        vecTransformByMatrix4_Metropolis(
            cross, cross, correctionMatrix);
    }

    springAngleToTarget_Metropolis(
        targetAngle, springRate, springDamping, springMaxStep,
        &sprungAngle, springVelocity, 0);

    angles[0] = 0.0f;
    angles[1] = 0.0f;
    angles[2] = sprungAngle;
    matrixFromEuler4x4Scalar_Metropolis(correctionMatrix, angles);
    matrixMultiply4x4_Metropolis(matrix, correctionMatrix, matrix);

    angles[0] = 0.0f;
    angles[1] = pitchCorrection;
    angles[2] = 0.0f;
    matrixFromEuler4x4Scalar_Metropolis(correctionMatrix, angles);
    matrixMultiply4x4_Metropolis(matrix, correctionMatrix, matrix);

    angles[0] = 0.0f;
    angles[1] = 0.0f;
    angles[2] = yawCorrection;
    matrixFromEuler4x4Scalar_Metropolis(correctionMatrix, angles);
    matrixMultiply4x4_Metropolis(matrix, correctionMatrix, matrix);

    matrixExtractEulerLikeRotation_Metropolis(matrix, outRotation);
    outRotation[2] = preservedLane2;
}

static void tankCallPlayerIdle(unsigned char *player)
{
    unsigned char *vtable = *(unsigned char **)(player + 0x14);
    void (*callback)(void *, int, int, int, int) =
        *(void (**)(void *, int, int, int, int))(vtable + 0x34);

    callback(player, 0, 1, 0, 1);
}

static void tankInitialize(Moby *moby, unsigned char *pvars)
{
    int handle = -1;
    unsigned char *child;
    int sequence;

    *(unsigned char **)(pvars + 0x00) = pvars + 0x30;
    moby->modeBits |= 0x5020u;
    pvars[0x3E] = 1;
    *(float *)(pvars + 0x30) = 40.0f;
    *(short *)(pvars + 0x34) = 0x28;
    *(float *)(pvars + 0x40) = D_246D58;
    *((unsigned char *)moby->pClass + 0x46) = 5;
    *((unsigned char *)moby + 0xBE) &= 0xE7u;

    mobyRegisterTrackedMoby_Metropolis(moby, -1);
    effectMotionMeasureGroundClearanceAtPoint_Metropolis(
        moby->position, moby, moby->position);
    if (D_1A5FB8 != 0)
        handle = func_0x00197588(3);

    vehicleChildRegisterCallbacks_Metropolis(
        3, tankChildInit_Metropolis, 0, 0, 0, 0, 0, 0);
    child = (unsigned char *)vehicleChildSpawn_Metropolis(
        2.0f, 3, moby, handle, 0xE10, 0);
    *(unsigned char **)(pvars + 0x160) = child;
    moby->guberMoby = child;

    for (sequence = 0; sequence < 2; ++sequence) {
        unsigned char *manipulator = pvars + 0x70 + sequence * 0x40;

        if (manipulator[1] == 0)
            mobyAttachManipulator_Metropolis(
                moby, sequence, manipulator);
    }
    mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    if (*(int *)(pvars + 0x16C) == 0)
        *((unsigned char *)moby + 0xBC) = 8;
}

/* tankUpdate_Metropolis  235 instructions
 * contract : run tank lifecycle states, synchronize child transforms, and draw
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : child/player/owner/vtable pointers are trusted; retail uses qword
 *            transform copies and an eight-register callback registration ABI
 *
 * ## STATE TWO CHOOSES LOCAL STATE FOUR OR REMOTE HANDOFF STATE THREE
 */
void tankUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned char *child = *(unsigned char **)(pvars + 0x160);

    if (pvars[0x62] == 1) {
        vaMobyDeleteFunc_Metropolis(moby);
        return;
    }

    switch ((unsigned char)moby->state) {
    case 0:
        tankInitialize(moby, pvars);
        child = *(unsigned char **)(pvars + 0x160);
        break;

    case 1:
        if (D_1A5FB8 != 0 && *(int *)(child + 0x00) == -1)
            *(int *)(child + 0x00) = func_0x00197588(3);
        if (*(int *)(child + 0x00) != -1)
            mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
        break;

    case 2: {
        unsigned char *pilot = *(unsigned char **)(child + 0x2D8);
        int localIndex = vaGetLocalPlayerIndexForPlayer_Metropolis(pilot);

        if (localIndex >= 0) {
            mobySetStateAndRememberPrevious_Metropolis(moby, 4, -1);
        } else if (pilot != 0) {
            tankCopyVec4(child + 0x250, moby->position);
            tankCopyVec4(child + 0x260, moby->rotation);
            tankCallPlayerIdle(pilot);
            mobySetStateAndRememberPrevious_Metropolis(moby, 3, -1);
        }
        break;
    }

    case 3:
        vecMoveTowardByMaxStep_Metropolis(
            0.0333333351f, moby->position,
            (const float *)(child + 0xB0));
        springAngleToTarget_Metropolis(
            *(float *)(child + 0x208), 0.0250000004f,
            0.1500000060f, 0.0523598827f,
            &moby->rotation[2], (float *)(child + 0x288), 0);
        if (*(void **)(child + 0x2D8) == 0)
            mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
        tankCopyVec4(child + 0x250, moby->position);
        tankCopyVec4(child + 0x260, moby->rotation);
        break;

    case 4:
        if (*((unsigned char *)*(void **)(child + 0x2D0) + 0xBC) != 10) {
            if (*(void **)(child + 0x2D8) == 0) {
                mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
            } else {
                tankUpdateManipulators_Metropolis(moby);
                tankUpdatePilotControlAndWeapon_Metropolis(moby);
                tankCopyVec4(child + 0x230, moby->position);
                tankCopyVec4(child + 0x240, moby->rotation);
            }
        }
        break;

    default:
        break;
    }

    vehicleChildSpawnDelayedDeathEffect_Metropolis(child, moby);
    vaRegisterDrawFunction_Metropolis(tankDrawCallback_Metropolis, moby);
}
