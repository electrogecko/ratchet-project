/* Chunk/debris spawning and top-level movement dispatch
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern void mobyAnimGetBlendShapeRange_Metropolis(
    Moby *moby, int *outCount, int *outShift);                         /* 0x46ac68 */
extern int metropolisRecoveredDirectCall_0046ae50(
    Moby *moby, int sourcePartIndex);                                  /* 0x46ae50 */
extern Moby *vaMobyCreateFunc_Metropolis(int oClass, int pvarSize);    /* 0x46a400 */
extern unsigned char *mobyGetLinkedStateObjectValue_Metropolis(
    Moby *moby);                                                       /* 0x478bb0 */
extern void mobySpawnInitFromSource_Metropolis(
    Moby *moby, Moby *source);                                        /* 0x482fd8 */
extern void mobySetPackedColorRgb_Metropolis(
    Moby *moby, unsigned int packedColor);                            /* 0x47cbd0 */
extern void matrixFromEuler3x3_Metropolis(
    float *outMatrix, const float *euler);                            /* 0x452718 */
extern void mobyRefreshTransformBoundsOnly_Metropolis(Moby *moby);   /* 0x46d7c8 */
extern float vaFastSinf_Metropolis(float angle);                      /* 0x4524c0 */
extern void randomScatterVectorSmall_Metropolis(
    float radiusA, float radiusB, float *out);                        /* 0x474950 */
extern void mobyAnimRefreshFramePointers_Metropolis(Moby *moby);     /* 0x46a8e0 */
extern void mobyAnimTickMain_Metropolis(Moby *moby);                 /* 0x46c990 */
extern void chunkInit_Metropolis(
    Moby *moby, int chunkType, int sourcePartIndex,
    const float *initialVector, const float *scatterQuaternion,
    int soundId, int lifetime, float initRate);                       /* 0x43f200 */
extern void chunkMobyUpdate_Metropolis(Moby *moby);                  /* 0x3bcd30 */

extern void effectMotionPVarOffsetToWorld_Metropolis(
    Moby *moby, float *out);                                          /* 0x47ec28 */
extern int chunkUnpackCollisionData_Metropolis(
    Moby *moby, float (*outSamples)[4], int maxSamples);              /* 0x4405a0 */
extern void mobyBuildBanglePathVector_Metropolis(
    Moby *moby, float *scratch, float (*outSamples)[4], int part);    /* 0x46ae80 */
extern int chunkBlockTypeMove_Metropolis(Moby *moby);                /* 0x43f5a0 */
extern int chunkSphereTypeMove_Metropolis(Moby *moby);               /* 0x43f728 */
extern int chunkRodTypeMove_Metropolis(Moby *moby);                  /* 0x43f990 */
extern int chunkBallsTypeMove_Metropolis(Moby *moby);                /* 0x43f998 */
extern int vaFastDecTimeShort_Metropolis(short *timer);              /* 0x451ba8 */

extern void chunkMoveFree_Metropolis(Moby *moby);                    /* 0x43f9a0 */
extern void chunkMovePivot_Metropolis(Moby *moby);                   /* 0x43fb40 */
extern int chunkDoCollision_Metropolis(Moby *moby);                  /* 0x43fd40 */
extern void vecNormalizeToLength_Metropolis(
    float length, float *out, const float *in);                       /* 0x4521a0 */
extern void vecCross_Metropolis(
    float *out, const float *lhs, const float *rhs);                  /* 0x451fd8 */
extern void chunkClampDirectionVariance_Metropolis(
    Moby *moby, float *direction, const float *variance);             /* 0x440398 */
extern void effectMotionGetMovementAxisVector_Metropolis(
    const float *position, float *out, int axis);                     /* 0x47ecc0 */
extern int chunkReflectVector_Metropolis(
    float speedScale, float minimumStep,
    float *velocity, const float *normal, const float *axis);         /* 0x4404b8 */
extern int vaSoundMobyPlayFunc_Metropolis(
    int soundId, int flags, Moby *moby);                              /* 0x4b78b0 */
extern void chunkAttachPivot_Metropolis(
    Moby *moby, unsigned char collisionIndex);                        /* 0x440050 */
extern int soundMarkHandleFlag40_Metropolis(
    int handle, const void *payload);                                 /* 0x4b7c90 */

extern float g_chunkCollisionNormal_Metropolis[4]; /* 0x25ba40 */

#define CHUNK_COLLISION_SAMPLES       0x30
#define CHUNK_LIFETIME_TIMER          0x34
#define CHUNK_SOURCE_PART             0x36
#define CHUNK_REFLECT_SPEED_SCALE     0x38
#define CHUNK_REFLECT_MINIMUM_STEP    0x3c
#define CHUNK_SOURCE_MOBY             0x54
#define CHUNK_COLLISION_SAMPLE_COUNT  0x58
#define CHUNK_PIVOT_COUNT             0x5c
#define CHUNK_TYPE                    0x5d
#define CHUNK_SOUND_ID                0x5e

/* chunkSpawn_Metropolis  194 instructions
 * contract : validate one source-part request, allocate and initialize a chunk,
 *            install its update callback, and return it (or null on rejection)
 * confidence: high
 * matchable: NO -- mechanical retail classes: sq-lq-callee-saved-frame; evidence: `lq` and `sq` — YES for data movement, NO for the register frame
 * risks    : the thirteen-argument signature spans two float registers, a0-a7,
 *            and three stack words. The middle stack word is passed by both known
 *            callers but never read. The scatter quaternion's xyz generation is
 *            delegated to a helper whose two float lanes Ghidra collapsed.
 *
 * ## VALIDATION APPLIES ONLY TO TYPES 1/2 UNLESS OCLASS IS 0xCDB
 *
 * For those two types the selected blend-shape bit must exist. Type 2 additionally
 * runs the source-part validator at 0x46ae50. Other types and oClass 0xCDB bypass
 * both checks. Retail still probes the linked-state color after allocation even if
 * allocation returned null; that call ordering is preserved.
 */
Moby *chunkSpawn_Metropolis(
    Moby *source, int chunkType, int oClass, int sourcePartIndex,
    const float *position, const float *rotation, const float *initialVector,
    int soundId, float scatterAngleDegrees, float initRate,
    int lifetime, int unusedStackWord, int pvarSize)
{
    Moby *chunk;
    unsigned char *linkedState;
    unsigned int packedColor = 0;
    float scatterQuaternion[4];

    (void)unusedStackWord;

    if (oClass != 0xCDB && (unsigned int)(chunkType - 1) < 2u) {
        int blendShapeBits;
        int blendShapeShift;

        mobyAnimGetBlendShapeRange_Metropolis(
            source, &blendShapeBits, &blendShapeShift);
        (void)blendShapeShift;

        if (((blendShapeBits >> (sourcePartIndex & 31)) & 1) == 0)
            return 0;
        if (chunkType == 2 &&
            metropolisRecoveredDirectCall_0046ae50(
                source, sourcePartIndex) == 0) {
            return 0;
        }
    }

    chunk = vaMobyCreateFunc_Metropolis(oClass, pvarSize);
    linkedState = mobyGetLinkedStateObjectValue_Metropolis(source);
    if (linkedState != 0) {
        packedColor = 0x80000000u |
            (unsigned int)linkedState[4] |
            ((unsigned int)linkedState[5] << 8) |
            ((unsigned int)linkedState[6] << 16);
    }

    if (chunk == 0)
        return 0;

    mobySpawnInitFromSource_Metropolis(chunk, source);
    if (packedColor != 0)
        mobySetPackedColorRgb_Metropolis(chunk, packedColor);

    chunk->position[0] = position[0];
    chunk->position[1] = position[1];
    chunk->position[2] = position[2];
    chunk->position[3] = position[3];
    chunk->rotation[0] = rotation[0];
    chunk->rotation[1] = rotation[1];
    chunk->rotation[2] = rotation[2];
    chunk->rotation[3] = rotation[3];
    matrixFromEuler3x3_Metropolis(chunk->rMtx, chunk->rotation);

    if (source != 0) {
        float sourceClassScale =
            *(float *)((unsigned char *)source->pClass + 0x24);
        float chunkClassScale =
            *(float *)((unsigned char *)chunk->pClass + 0x24);
        chunk->scale = chunkClassScale * (source->scale / sourceClassScale);
    }

    mobyRefreshTransformBoundsOnly_Metropolis(chunk);

    {
        unsigned short baseMode = chunk->modeBits & 0xABDBu;
        chunk->modeBits = baseMode | 0x0140u;
        if (source != 0 && (source->modeBits & 0x0800u) != 0)
            chunk->modeBits = baseMode | 0x0940u;
    }

    if (source != 0 &&
        (((unsigned char *)source)[0x7e] & 0x80u) != 0) {
        unsigned char color =
            (unsigned char)((((unsigned char *)chunk)[0x7e] | 0x80u) & 0x8fu);
        ((unsigned char *)chunk)[0x7e] = color;
        ((unsigned char *)chunk)[0x7e] =
            (unsigned char)(color | (((unsigned char *)source)[0x7e] & 0x70u));
    }

    *(unsigned int *)((unsigned char *)chunk + 0x98) = 0;
    *(Moby **)((unsigned char *)chunk->pVar + CHUNK_SOURCE_MOBY) = source;

    {
        float scatter = scatterAngleDegrees * 0.01745329238f;
        scatter *= 0.01666666754f;
        scatter *= 0.5f;
        scatter = vaFastSinf_Metropolis(scatter);
        randomScatterVectorSmall_Metropolis(
            scatter, scatter, scatterQuaternion);
        scatterQuaternion[3] = sqrtf(1.0f - scatter * scatter);
    }

    if (chunkType == 1) {
        if (source != 0) {
            ((unsigned char *)chunk)[0x42] = ((unsigned char *)source)[0x43];
            ((unsigned char *)chunk)[0x43] = ((unsigned char *)source)[0x43];
        }
        mobyAnimRefreshFramePointers_Metropolis(chunk);
        *(unsigned int *)((unsigned char *)chunk + 0x48) = 0;
        *(unsigned int *)((unsigned char *)chunk + 0x44) = 0;
        mobyAnimTickMain_Metropolis(chunk);
    }

    chunkInit_Metropolis(
        chunk, chunkType, sourcePartIndex, initialVector,
        scatterQuaternion, soundId & 0xff, lifetime, initRate);

    {
        unsigned short mode = *(unsigned short *)((unsigned char *)chunk + 0x34);
        if ((*(unsigned short *)((unsigned char *)chunk + 0x7c) & 0x8000u) != 0 &&
            (mode & 0x0010u) != 0) {
            chunk->modeBits = mode & 0xffefu;
            mode = chunk->modeBits;
        }
        chunk->pUpdate = (void *)chunkMobyUpdate_Metropolis;
        chunk->modeBits = mode & 0xfffdu;
    }

    return chunk;
}

/* chunkUpdate_Metropolis  102 instructions
 * contract : dispatch movement by chunk type, maintain collision scratch/timer
 *            state, and report completion or escape from the 2..1021 world cube
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : collision samples deliberately point into this function's stack only
 *            during block movement. The type-2 path's path-vector scratch/result
 *            shape is inferred from its call lanes. The handwritten timer helper
 *            prevents an ordinary-C match.
 *
 * ## NAN COORDINATES ARE NOT OUT OF BOUNDS
 *
 * Retail tests each coordinate with strict `< 2` and `1021 < value`. Unordered
 * comparisons therefore fall through and preserve the movement result; expressing
 * the bounds as chained `<=` comparisons would incorrectly expire NaN positions.
 */
int chunkUpdate_Metropolis(Moby *moby)
{
    unsigned char *chunk = (unsigned char *)moby->pVar;
    float worldOffset[4];
    float collisionSamples[32][4];
    float pathScratch[4];
    int result = 0;

    effectMotionPVarOffsetToWorld_Metropolis(moby, worldOffset);

    switch (chunk[CHUNK_TYPE]) {
    case 0:
    case 2:
        if (chunk[CHUNK_TYPE] == 0) {
            chunk[CHUNK_COLLISION_SAMPLE_COUNT] = (unsigned char)
                chunkUnpackCollisionData_Metropolis(
                    moby, collisionSamples, 32);
        } else {
            mobyBuildBanglePathVector_Metropolis(
                moby, pathScratch, collisionSamples,
                *(short *)(chunk + CHUNK_SOURCE_PART));
        }

        *(float (**)[4])(chunk + CHUNK_COLLISION_SAMPLES) = collisionSamples;
        result = chunkBlockTypeMove_Metropolis(moby);
        if (chunk[CHUNK_PIVOT_COUNT] != 0 ||
            vaFastDecTimeShort_Metropolis(
                (short *)(chunk + CHUNK_LIFETIME_TIMER)) != 0) {
            result = 1;
        }
        *(float (**)[4])(chunk + CHUNK_COLLISION_SAMPLES) = 0;
        break;

    case 1:
    case 3:
        result = chunkSphereTypeMove_Metropolis(moby);
        if (vaFastDecTimeShort_Metropolis(
                (short *)(chunk + CHUNK_LIFETIME_TIMER)) != 0) {
            result = 1;
        }
        break;

    case 4:
        result = chunkRodTypeMove_Metropolis(moby);
        break;

    case 5:
        result = chunkBallsTypeMove_Metropolis(moby);
        break;
    }

    if (moby->position[0] < 2.0f || 1021.0f < moby->position[0] ||
        moby->position[1] < 2.0f || 1021.0f < moby->position[1] ||
        moby->position[2] < 2.0f || 1021.0f < moby->position[2]) {
        return 1;
    }
    return result;
}

/* chunkBlockTypeMove_Metropolis  98 instructions
 * contract : move a block chunk, resolve one collision, update its pivot, reflect
 *            velocity, and attach the active sound payload
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : movement/collision/pivot callees are architectural declines. The
 *            collision normal is a shared global written by those routines.
 *
 * ## THE SOUND FLAG HELPER ALSO RECEIVES CHUNK +0x20
 *
 * Ghidra omitted a1 from `soundMarkHandleFlag40`, but the delay slot at 0x43f6f8
 * passes pvars +0x20. This exposed and corrects the same missing payload argument
 * in two earlier delivered weapon reconstructions.
 */
int chunkBlockTypeMove_Metropolis(Moby *moby)
{
    unsigned char *chunk = (unsigned char *)moby->pVar;
    unsigned int pivotCount = chunk[CHUNK_PIVOT_COUNT];

    if (pivotCount >= 3u)
        return 1;

    if (pivotCount == 0)
        chunkMoveFree_Metropolis(moby);
    else
        chunkMovePivot_Metropolis(moby);

    {
        int collisionIndex = chunkDoCollision_Metropolis(moby);
        if (collisionIndex != -1) {
            float variance[4];
            float movementAxis[4];
            int soundHandle = -1;
            int reflected;
            signed char soundId = (signed char)chunk[CHUNK_SOUND_ID];

            vecNormalizeToLength_Metropolis(
                1.0f, g_chunkCollisionNormal_Metropolis,
                g_chunkCollisionNormal_Metropolis);
            vecCross_Metropolis(
                variance, g_chunkCollisionNormal_Metropolis,
                (float *)chunk);
            chunkClampDirectionVariance_Metropolis(
                moby, (float *)(chunk + 0x10), variance);
            effectMotionGetMovementAxisVector_Metropolis(
                moby->position, movementAxis, 1);
            reflected = chunkReflectVector_Metropolis(
                *(float *)(chunk + CHUNK_REFLECT_SPEED_SCALE),
                *(float *)(chunk + CHUNK_REFLECT_MINIMUM_STEP),
                (float *)chunk, g_chunkCollisionNormal_Metropolis,
                movementAxis);

            if (!reflected) {
                if (soundId != -1 && chunk[CHUNK_PIVOT_COUNT] == 0) {
                    soundHandle = vaSoundMobyPlayFunc_Metropolis(
                        soundId, 0, moby);
                }
                chunkAttachPivot_Metropolis(
                    moby, (unsigned char)collisionIndex);
            } else if (soundId != -1) {
                soundHandle = vaSoundMobyPlayFunc_Metropolis(
                    soundId, 0, moby);
            }

            if (soundHandle != -1) {
                soundMarkHandleFlag40_Metropolis(
                    soundHandle, chunk + 0x20);
            }
        }
    }

    return 0;
}
