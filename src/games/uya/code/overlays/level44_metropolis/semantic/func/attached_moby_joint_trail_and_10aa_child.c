/* Attached-moby joint trail and 0x10aa child creation helpers.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern Moby *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);
extern void mobyInitFromOClass_Metropolis(Moby *moby, int oClass);
extern float randomFloatRange_Metropolis(float minimum, float maximum);
extern int randomIntRangeInclusive_Metropolis(int minimum, int maximum);
extern float randomAngleRadians_Metropolis(void);
extern void matrixCopy3x3To4x4_Metropolis(float *out, const float *in);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *matrix,
                                                       float *rotation);
extern void effectChildListAdd_Metropolis(void *childMoby);
extern void *mobyGetPVarStateObject_Metropolis(Moby *moby);
extern void metropolisRecoveredDirectCall_00474d00(Moby *moby, int zero,
                                                    int mode);
extern void vaMobyDeleteFunc_Metropolis(Moby *moby);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(Moby *moby);

extern unsigned char DAT_0026f8d0;
extern void *mobyClassByMClass_Metropolis[];
extern void *mobyUpdateByMClass_Metropolis[];
extern int DAT_00242b40;
extern int DAT_00242b3c;

extern void effectMotionLocalOffsetToWorld_Metropolis(
    float x, float y, float z, Moby *source, float out[4]);
extern Moby *attachedMobyCreateTrailVisualOClass1c0d_Metropolis(
    float initialWidth, float initialAlpha, float decay, float variationScale,
    float zero, Moby *owner, const float position[4], int segmentCount,
    int active, int styleA, int styleB, int enabled);

/* attachedMobySpawnJointTrailVisualOClass1c0d  48 instructions
 * contract : two float lanes plus (Moby *, int, int, int) -> Moby *
 * confidence: high
 *             argument lanes at the second call, including $t0-$t2.
 * matchable: NO -- the source ABI mixes five FPR arguments with seven integer
 *             argument lanes at the second call, including $t0-$t2.
 * risks    : the three integer payloads are preserved positionally because their
 *            meanings belong to the larger trail creator still awaiting recovery.
 *
 * Converts a fixed local X offset and the caller's local Z offset through the
 * owner's rotation matrix, then creates an active one-segment 0x1c0d trail.  The
 * caller's first float is not part of the position conversion: it scales the two
 * random trail-variation fields initialized by the callee.
 */
Moby *attachedMobySpawnJointTrailVisualOClass1c0d_Metropolis(
    float variationScale, float localZ, Moby *owner, int styleA, int styleB,
    int segmentCount)
{
    float worldOffset[4];

    effectMotionLocalOffsetToWorld_Metropolis(
        0.35f, 0.0f, localZ, owner, worldOffset);

    return attachedMobyCreateTrailVisualOClass1c0d_Metropolis(
        0.2f, 1.0f, 0.0033333334f, variationScale, 0.0f,
        owner, worldOffset, segmentCount, 1, styleA, styleB, 1);
}

/* attachedMobySpawnOClass10aaChild  129 instructions
 * contract : (Moby *parentMoby, int timerOrArg) -> Moby *
 * confidence: high
 *             an intentional-to-preserve null-unsafe state write.
 * matchable: NO -- retail uses quadword position/rotation transfers and performs
 *             an intentional-to-preserve null-unsafe state write.
 * risks    : the write to stateObject+0x17 precedes the null check in retail.  It
 *            is preserved below even though a null result will fault.
 *
 * Creates a 0x10aa child, reinitializes its class-facing fields from 0x1080 while
 * preserving its allocated pVar, seeds orientation and lifetime state, registers
 * it with the effect-child list, and transfers the parent's state-object phase.
 * The original mClass selects pUpdate while the replacement global mClass selects
 * pClass; using one index for both would silently change the object's behavior.
 */
Moby *attachedMobySpawnOClass10aaChild_Metropolis(Moby *parentMoby,
                                                  int timerOrArg)
{
    Moby *child = vaMobyCreateFunc_Metropolis(0x10AA, 0xA0);
    unsigned char *pvars;
    unsigned char originalMClass;
    unsigned char replacementMClass;
    unsigned char *stateObject;
    float matrix[16];

    if (child == 0) {
        return 0;
    }

    pvars = (unsigned char *)child->pVar;
    originalMClass = (unsigned char)child->mClass;
    mobyInitFromOClass_Metropolis(child, 0x1080);

    replacementMClass = DAT_0026f8d0;
    child->mClass = (char)replacementMClass;
    child->pClass = mobyClassByMClass_Metropolis[replacementMClass];
    child->pUpdate = mobyUpdateByMClass_Metropolis[originalMClass];
    child->pVar = pvars;
    child->updateDist = 0x7F;
    child->drawDist = 0x7F;
    child->drawn = 1;
    *(float *)((unsigned char *)child + 0x48) =
        randomFloatRange_Metropolis(0.85f, 1.15f);

    child->position[0] = parentMoby->position[0];
    child->position[1] = parentMoby->position[1];
    child->position[2] = parentMoby->position[2];
    child->position[3] = parentMoby->position[3];

    if (DAT_00242b40 != 0 || DAT_00242b3c != 0) {
        matrixCopy3x3To4x4_Metropolis(matrix, parentMoby->rMtx);
        matrixExtractEulerLikeRotation_Metropolis(matrix, child->rotation);
        child->state = 0;
    } else {
        child->rotation[0] = 0.0f;
        child->rotation[1] = 0.0f;
        child->rotation[2] = 0.0f;
        child->rotation[3] = 0.0f;
        child->rotation[2] = randomAngleRadians_Metropolis();
        child->state = 0;
    }

    *(short *)(pvars + 0x76) = 0;
    *(short *)(pvars + 0x74) =
        (short)randomIntRangeInclusive_Metropolis(120, 300);
    *(int *)(pvars + 0x90) = 600;
    *(int *)(pvars + 0x94) = 30;
    *(int *)(pvars + 0x9C) = timerOrArg;
    *(int *)(pvars + 0x7C) = 0;
    *(int *)(pvars + 0x98) = 0;

    child->state = 4;
    effectChildListAdd_Metropolis(child);
    *(void **)((unsigned char *)child + 0x98) =
        *(void **)((unsigned char *)child->pClass + 0x10);
    *(float *)(pvars + 0x88) = 1.0f;
    *(int *)(pvars + 0x80) = -1;

    stateObject = (unsigned char *)mobyGetPVarStateObject_Metropolis(parentMoby);

    /* Retail defect: this store is deliberately before the null check. */
    stateObject[0x17] = 9;

    if ((child->modeBits & 0x1000) != 0) {
        metropolisRecoveredDirectCall_00474d00(parentMoby, 0, 3);
    }
    if (stateObject == 0 || stateObject[0x0E] != 1) {
        vaMobyDeleteFunc_Metropolis(parentMoby);
    } else {
        stateObject[0x0E] = 2;
    }

    *(Moby **)(pvars + 0x70) = parentMoby;
    mobyRefreshTransformBoundsAndGrid_Metropolis(child);
    return child;
}
