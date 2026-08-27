/* Full aim-pose state initializer
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct FuncAimQword {
    unsigned int word[4];
} FuncAimQword;

extern unsigned int g_funcAimPoseFrameValue_Metropolis; /* 0x2429f8 */
extern void matrixFromEuler3x3_Metropolis(void *matrix, const float angles[4]);

/* func_00456B30  91 instructions
 * contract : (pose, position qword, owner, angles in f12/f13) -> initialized pose
 * confidence: high
 * risks    : pose, position, and owner pointers are trusted; numerous fields remain layout-only
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * hand_reason: no -- retail zeros a qword with the R5900 MMI `por`; the scanner's
 *             documented MMI gap does not detect it, and portable C cannot emit it
 *
 * ## INITIALIZES AIM-POSE LIMITS, CACHES, MATRIX, POSITION, AND OWNER
 *
 * The two live float arguments become pose +0x40/+0x60 and the Euler y/z inputs.
 * Retail writes a fixed bank of tuning constants, clears all cached state, copies
 * the input position to +0x30 and +0x140, stores the owner at +0xbc, builds the
 * Euler matrix at the pose base, and publishes the global frame value at +0x134.
 */
void func_00456B30(
    unsigned char *pose,
    const unsigned char position[16],
    void *owner,
    float angleZ,
    float angleY)
{
    float angles[4] = {0.0f, angleY, angleZ, 0.0f};

    *(unsigned int *)(pose + 0x48) = 0x3DD67751u;
    *(unsigned int *)(pose + 0x4C) = 0x3CD67751u;
    *(unsigned int *)(pose + 0x50) = 0x3BBEA2F2u;
    *(unsigned int *)(pose + 0x54) = 0x3AFE2E98u;
    *(unsigned int *)(pose + 0x5C) = 0x3F000000u;
    *(unsigned int *)(pose + 0x68) = 0x3D0EFA36u;
    *(unsigned int *)(pose + 0x6C) = 0x3ABEA2F2u;
    *(unsigned int *)(pose + 0x70) = 0x3F19999Au;
    *(unsigned int *)(pose + 0x74) = 0x3F2A7EFAu;
    *(unsigned int *)(pose + 0x78) = 0x3F59999Au;
    *(unsigned int *)(pose + 0x7C) = 0x3E860A92u;
    *(unsigned int *)(pose + 0xB4) = 0x3FC6D3F2u;
    *(unsigned int *)(pose + 0xB8) = 0xBFC6D3F2u;
    *(unsigned int *)(pose + 0x120) = 0x41F00000u;

    *(unsigned int *)(pose + 0x40) = *(unsigned int *)&angleZ;
    *(unsigned int *)(pose + 0x60) = *(unsigned int *)&angleY;
    *(void **)(pose + 0xBC) = owner;

    *(unsigned int *)(pose + 0x44) = 0;
    *(unsigned int *)(pose + 0x64) = 0;
    *(unsigned int *)(pose + 0x80) = 0;
    *(unsigned short *)(pose + 0x84) = 0;
    *(unsigned short *)(pose + 0x86) = 0;
    *(unsigned int *)(pose + 0x88) = 0;
    *(unsigned int *)(pose + 0x8C) = 0;
    *(FuncAimQword *)(pose + 0xA0) = (FuncAimQword){{0, 0, 0, 0}};
    *(unsigned int *)(pose + 0xB0) = 0;
    *(unsigned int *)(pose + 0x12C) = 0;
    *(unsigned int *)(pose + 0x138) = 0;

    matrixFromEuler3x3_Metropolis(pose, angles);
    *(FuncAimQword *)(pose + 0x30) = *(const FuncAimQword *)position;
    *(FuncAimQword *)(pose + 0x140) = *(const FuncAimQword *)position;
    *(unsigned int *)(pose + 0x134) = g_funcAimPoseFrameValue_Metropolis;
}
