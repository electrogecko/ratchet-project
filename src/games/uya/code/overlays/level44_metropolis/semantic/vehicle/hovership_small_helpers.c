/* Small hovership child/manipulator helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_hovershipDeathJointDescriptor_Metropolis[]; /* gp D_1db890 */
extern void hovershipUpdateManipulators_Metropolis(Moby *moby);
extern void hovershipUpdateOscillation_Metropolis(Moby *moby);
extern void hovershipUpdateManipulatorQuats_Metropolis(Moby *moby);
extern void vehicleChildSpawnDelayedDeathJointEffects_Metropolis(
    void *childState, Moby *moby, int jointCount, const void *descriptor);

typedef struct HovershipRawQword {
    unsigned int word[4];
} HovershipRawQword;

/* hovershipChildInit_Metropolis  15 instructions
 * contract : reset child transform state and initialize its owner hovership rig
 * confidence: high
 * matchable: NO -- retail clears +0x270 with aligned R5900 sq
 * risks    : moby, pVar, child-state, and manipulator pointers are trusted
 *
 * ## INITIALIZES THE CHILD'S QWORD STATE, TWO 60.0 LIMITS, AND OWNER RIG
 *
 * Child +0x2d0 is the owner Moby passed to `hovershipUpdateManipulators`, not a
 * manipulator pointer. The callee immediately reads its Moby pVar at +0x68.
 */
void hovershipChildInit_Metropolis(Moby *moby)
{
    unsigned char *pvar = (unsigned char *)moby->pVar;
    unsigned char *child = *(unsigned char **)(pvar + 0x384);
    Moby *owner;
    HovershipRawQword zero = {{0}};

    *(HovershipRawQword *)(child + 0x270) = zero;
    owner = *(Moby **)(child + 0x2D0);
    *(float *)(child + 0x30C) = 60.0f;
    *(float *)(child + 0x308) = 60.0f;
    *(int *)(child + 0x310) = 0;
    hovershipUpdateManipulators_Metropolis(owner);
}

/* hovershipUpdateManipulatorCallback_Metropolis  20 instructions
 * contract : update oscillation/quaternions, then process six delayed-death joints
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : moby and both nested state pointers are trusted
 *
 * ## RUNS ALL THREE MANIPULATOR UPDATE STAGES IN FIXED ORDER
 */
void hovershipUpdateManipulatorCallback_Metropolis(Moby *moby)
{
    unsigned char *pvar = (unsigned char *)moby->pVar;
    void *childState = *(void **)(pvar + 0x384);

    hovershipUpdateOscillation_Metropolis(moby);
    hovershipUpdateManipulatorQuats_Metropolis(moby);
    vehicleChildSpawnDelayedDeathJointEffects_Metropolis(
        childState, moby, 6, g_hovershipDeathJointDescriptor_Metropolis);
}

/* hovershipApplyChildPositionState_Metropolis  9 instructions
 * contract : choose scalar-y or complete qword child position by pvar +0x3bc
 * confidence: high
 * matchable: NO -- the zero-flag path uses aligned R5900 lq/sq
 * risks    : moby and pVar pointers are trusted
 *
 * ## UPDATES ONLY Y WHEN FLAGGED, OTHERWISE REPLACES THE FULL POSITION QWORD
 */
void hovershipApplyChildPositionState_Metropolis(Moby *moby)
{
    unsigned char *pvar = (unsigned char *)moby->pVar;

    if (*(int *)(pvar + 0x3BC) != 0) {
        moby->position[1] = *(float *)(pvar + 0x368);
    } else {
        *(HovershipRawQword *)moby->position =
            *(const HovershipRawQword *)(pvar + 0x420);
    }
}

/* hovershipHasActivePrimaryPilot_Metropolis  9 instructions
 * contract : test the primary pilot pointer and its +0x1a14 active byte
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : moby, pVar, and child-state pointers are trusted
 *
 * ## REPORTS WHETHER THE PRIMARY PILOT'S ACTIVE BYTE IS NONZERO
 */
int hovershipHasActivePrimaryPilot_Metropolis(const Moby *moby)
{
    const unsigned char *pvar = (const unsigned char *)moby->pVar;
    const unsigned char *child = *(const unsigned char *const *)(pvar + 0x384);
    const unsigned char *pilot = *(const unsigned char *const *)(child + 0x2D8);

    return pilot != 0 && pilot[0x1A14] != 0;
}
