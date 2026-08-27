/* Attached-moby 0x10ae child creation.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern Moby *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);
extern void mobyInitFromOClass_Metropolis(Moby *moby, int oClass);
extern float randomFloatRange_Metropolis(float minimum, float maximum);
extern int randomIntRangeInclusive_Metropolis(int minimum, int maximum);
extern float randomAngleRadians_Metropolis(void);
extern void mobyAttitudeSetControllerTuning_Metropolis(
    void *owner, float a, float b, float c, float d);
extern void attachedMoby10aeChildListAdd_Metropolis(Moby *childMoby);
extern void *mobyGetPVarStateObject_Metropolis(Moby *moby);
extern void metropolisRecoveredDirectCall_00474d00(Moby *moby, int zero,
                                                    int mode);
extern void vaMobyDeleteFunc_Metropolis(Moby *moby);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *moby);

extern unsigned char DAT_0026f8fd;
extern void *mobyClassByMClass_Metropolis[];
extern void *mobyUpdateByMClass_Metropolis[];

/* attachedMobySpawnOClass10aeChild  163 instructions
 * contract : (Moby *parentMoby, int timerOrArg) -> Moby *
 * confidence: high
 *             through a potentially null state-object pointer.
 * matchable: NO -- retail uses quadword stores for position/rotation and writes
 *             through a potentially null state-object pointer.
 * risks    : the stateObject+0x17 store deliberately remains before its null
 *            check, preserving the same retail fault as the 0x10aa sibling.
 *
 * Creates the larger 0x10ae attached child.  As in the 0x10aa sibling, class
 * initialization preserves the freshly allocated pVar and intentionally obtains
 * pClass from a replacement global mClass while retaining pUpdate from the
 * allocation's original mClass.  Unlike 0x10aa, this child always receives a
 * random yaw, class-scale multiplier, attitude-controller tuning block, and a
 * dedicated sixteen-entry child-list registration.
 */
Moby *attachedMobySpawnOClass10aeChild_Metropolis(Moby *parentMoby,
                                                  int timerOrArg)
{
    Moby *child = vaMobyCreateFunc_Metropolis(0x10AE, 0x200);
    unsigned char *pvars;
    unsigned char originalMClass;
    unsigned char replacementMClass;
    unsigned char *stateObject;

    if (child == 0) {
        return 0;
    }

    pvars = (unsigned char *)child->pVar;
    originalMClass = (unsigned char)child->mClass;
    mobyInitFromOClass_Metropolis(child, 0x10AD);

    replacementMClass = DAT_0026f8fd;
    child->mClass = (char)replacementMClass;
    child->pClass = mobyClassByMClass_Metropolis[replacementMClass];
    child->pUpdate = mobyUpdateByMClass_Metropolis[originalMClass];
    child->pVar = pvars;
    child->updateDist = 0x7F;
    child->drawDist = 0x7F;
    child->drawn = 1;
    *(float *)((unsigned char *)child + 0x48) =
        randomFloatRange_Metropolis(0.85f, 1.15f);
    child->scale = *(float *)((unsigned char *)child->pClass + 0x24) * 0.9f;

    child->position[0] = parentMoby->position[0];
    child->position[1] = parentMoby->position[1];
    child->position[2] = parentMoby->position[2];
    child->position[3] = parentMoby->position[3];
    child->rotation[0] = 0.0f;
    child->rotation[1] = 0.0f;
    child->rotation[2] = 0.0f;
    child->rotation[3] = 0.0f;
    child->rotation[2] = randomAngleRadians_Metropolis();
    child->state = 0;

    *(short *)(pvars + 0x166) = 0;
    *(short *)(pvars + 0x164) =
        (short)randomIntRangeInclusive_Metropolis(120, 300);
    *(int *)(pvars + 0x180) = 600;
    *(int *)(pvars + 0x184) = 30;
    *(int *)(pvars + 0x18C) = timerOrArg;
    *(int *)(pvars + 0x16C) = 0;
    *(int *)(pvars + 0x188) = 0;
    child->state = 4;

    *(void **)(pvars + 0x1C) = pvars + 0x30;
    *(unsigned int *)(pvars + 0x64) = 0x3F000000u;
    *(unsigned int *)(pvars + 0x34) = 0x3E800000u;
    *(unsigned int *)(pvars + 0x30) = 0x3EE66666u;
    *(unsigned int *)(pvars + 0x60) = 0x40060A92u;
    *(unsigned int *)(pvars + 0x5C) = 0x3B326750u;
    *(unsigned int *)(pvars + 0x38) = 0x3F400000u;
    *(unsigned int *)(pvars + 0x3C) = 0x3F800000u;
    *(unsigned int *)(pvars + 0x40) = 0x3FC90FDBu;

    mobyAttitudeSetControllerTuning_Metropolis(
        child, 0.00055555557f, 0.012500002f,
        0.0034906585f, 0.20943953f);
    attachedMoby10aeChildListAdd_Metropolis(child);

    *(void **)((unsigned char *)child + 0x98) =
        *(void **)((unsigned char *)child->pClass + 0x10);
    *(int *)(pvars + 0x170) = -1;
    *(float *)(pvars + 0x178) = 4.0f;

    stateObject = (unsigned char *)mobyGetPVarStateObject_Metropolis(parentMoby);

    /* Retail defect: this store is deliberately before the null check. */
    stateObject[0x17] = 0x8F;

    if ((child->modeBits & 0x1000) != 0) {
        metropolisRecoveredDirectCall_00474d00(parentMoby, 0, 3);
    }
    if (stateObject == 0 || stateObject[0x0E] != 1) {
        vaMobyDeleteFunc_Metropolis(parentMoby);
    } else {
        stateObject[0x0E] = 2;
    }

    mobyRefreshTransformBoundsAndGrid_Metropolis(child);
    return child;
}
