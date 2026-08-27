/* Shared aim-pose initialization, cache refresh, and scripted-camera helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct AimPoseVec4 {
    float x;
    float y;
    float z;
    float w;
} AimPoseVec4;

extern void matrixFromEuler3x3_Metropolis(
    void *out, const float *euler);
extern void aimPoseUpdateFromDirectionVectors_Metropolis(
    void *pose, const float *first, const float *second);
extern void vecFromSphericalAngles_Metropolis(
    float radius, float angleA, float angleB, float *out);
extern float vecLength3_Metropolis(const float *vector);
extern float vaFastArcTan_Metropolis(float y, float x);
extern float angleAddWrapPi_Metropolis(float angle, float add);
extern void cameraSetScriptedModeStartVector_Metropolis(
    int playerIndex, const AimPoseVec4 *start);
extern void cameraSetScriptedModeEndVector_Metropolis(
    int playerIndex, const AimPoseVec4 *end);

/* aimPoseInitFromAnglesAndVector_Metropolis  55 instructions
 * contract : clear transient aim state, initialize its matrix/directions, clamp
 *            pitch, and derive the resulting spherical direction
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : bounds at +0xb4/+0xb8 are trusted even if inverted; retail uses
 *            MMI por plus qword stores for the cleared local/+0xa0 vector and
 *            qword-copies the input into four destinations
 *
 * ## INTEGER A0/A1 CARRY POSE/VECTOR WHILE F12/F13 CARRY YAW/PITCH
 */
void aimPoseInitFromAnglesAndVector_Metropolis(
    void *pose, const AimPoseVec4 *direction, float yaw, float pitch)
{
    unsigned char *bytes = (unsigned char *)pose;
    float euler[4] = {0.0f, pitch, yaw, 0.0f};
    AimPoseVec4 first = *direction;
    AimPoseVec4 second = *direction;
    int component;

    *(int *)(bytes + 0x44) = 0;
    for (component = 0; component < 4; ++component)
        *(int *)(bytes + 0xA0 + component * 4) = 0;
    *(int *)(bytes + 0x64) = 0;
    *(int *)(bytes + 0x80) = 0;
    *(int *)(bytes + 0x8C) = 0;
    *(int *)(bytes + 0xB0) = 0;
    *(float *)(bytes + 0x40) = yaw;
    *(float *)(bytes + 0x60) = pitch;

    matrixFromEuler3x3_Metropolis(pose, euler);
    *(AimPoseVec4 *)(bytes + 0x30) = *direction;
    *(AimPoseVec4 *)(bytes + 0x140) = *direction;
    aimPoseUpdateFromDirectionVectors_Metropolis(
        pose, (const float *)&first, (const float *)&second);

    if (*(float *)(bytes + 0x60) > *(float *)(bytes + 0xB4))
        *(float *)(bytes + 0x60) = *(float *)(bytes + 0xB4);
    else if (*(float *)(bytes + 0x60) < *(float *)(bytes + 0xB8))
        *(float *)(bytes + 0x60) = *(float *)(bytes + 0xB8);

    vecFromSphericalAngles_Metropolis(
        1.0f, *(float *)(bytes + 0x40),
        -*(float *)(bytes + 0x60), (float *)(bytes + 0xF0));
}

/* aimPoseRefreshCachedAngles_Metropolis  25 instructions
 * contract : lazily derive pitch/yaw from the cached +0xf0 direction and set
 *            the corresponding validity bit before invoking helper calls
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the validity bit remains set if either helper has side effects;
 *            zero/NaN direction behavior belongs to the shared math helpers
 *
 * ## GHIDRA DROPPED THE Z/Y SECOND FLOAT LANES FROM BOTH ARCTANGENT CALLS
 */
void aimPoseRefreshCachedAngles_Metropolis(void *pose)
{
    unsigned char *bytes = (unsigned char *)pose;
    unsigned short flags = *(unsigned short *)(bytes + 0xE0);
    const float *direction = (const float *)(bytes + 0xF0);

    if ((flags & 2u) == 0) {
        float horizontalLength;

        *(unsigned short *)(bytes + 0xE0) = flags | 2u;
        horizontalLength = vecLength3_Metropolis(direction);
        *(float *)(bytes + 0x60) =
            -vaFastArcTan_Metropolis(horizontalLength, direction[2]);
        *(float *)(bytes + 0x40) =
            vaFastArcTan_Metropolis(direction[0], direction[1]);
    }
}

/* aimPoseApplyCameraScriptedVectors_Metropolis  33 instructions
 * contract : wrap the cached yaw/pitch by their scripted deltas, then publish
 *            pose +0x30 as camera start and the wrapped vector as camera end
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail MMI-clears and qword-copies the local vector; the camera
 *            context lookup trusts that a scripted-mode state exists
 *
 * ## START USES THE STORED VECTOR; END USES {0, PITCH+D4, YAW+D8, 0}
 */
void aimPoseApplyCameraScriptedVectors_Metropolis(
    void *pose, int playerIndex)
{
    unsigned char *bytes = (unsigned char *)pose;
    AimPoseVec4 end = {0.0f, 0.0f, 0.0f, 0.0f};

    end.y = angleAddWrapPi_Metropolis(
        *(float *)(bytes + 0x60), *(float *)(bytes + 0xD4));
    end.z = angleAddWrapPi_Metropolis(
        *(float *)(bytes + 0x40), *(float *)(bytes + 0xD8));
    cameraSetScriptedModeStartVector_Metropolis(
        playerIndex, (const AimPoseVec4 *)(bytes + 0x30));
    cameraSetScriptedModeEndVector_Metropolis(playerIndex, &end);
}
