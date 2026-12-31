// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_chunk.h"
#include "metropolis_vector.h"

typedef float Vec[4] __attribute__((aligned(16)));
extern void vecLerp3_Metropolis(float *, float *, float *, float);
extern void vecTransformByMatrix3_Metropolis(float *, const float *, const void *);
extern void effectMotionGetMovementAxisVector_Metropolis(void *, float *, int);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern void vecCross_Metropolis(float *, const float *, const float *);
extern void chunkClampDirectionVariance_Metropolis(u8 *, float *, float *);
extern void chunkRemoveRotationAroundAxis_Metropolis(u8 *, float *, float *);
extern void matrixBuildRotation3x3FromVector_Metropolis(float *, float *);
extern void matrixMultiply3x3_Metropolis(void *, const void *, const void *);

void chunkMovePivot_Metropolis(u8 *obj)
{
    ChunkState *chunk = *(ChunkState **)(obj + 104);
    float *direction;
    Vec pivot, before, after, shift, edge, axis, arm, torque;
    float rotation[12] __attribute__((aligned(16)));

    /* Bytes 89 and 90 index the two pivot points that define an edge. */
    if (chunk->mode >= 2) {
        vecLerp3_Metropolis(pivot, chunk->points + chunk->pad[0] * 4, chunk->points + chunk->pad[1] * 4, 0.5f);
        storeLoadedDifferenceXYZ(edge, chunk->points + chunk->pad[0] * 4, chunk->points + chunk->pad[1] * 4);
        vecTransformByMatrix3_Metropolis(edge, edge, obj + 192);
    } else {
        *(UyaQuadword *)pivot = *(UyaQuadword *)(chunk->points + chunk->pad[0] * 4);
    }
    direction = chunk->direction;
    vecTransformByMatrix3_Metropolis(before, pivot, obj + 192);
    effectMotionGetMovementAxisVector_Metropolis(obj + 16, axis, 1);
    {
        UyaQuadword local, origin;
        __asm__ volatile ("lqc2 %0,%1" : "=j"(local) : "m"(*(UyaQuadword *)pivot));
        __asm__ volatile ("lqc2 %0,%1" : "=j"(origin) : "m"(*(UyaQuadword *)chunk->center));
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(local) : "j"(origin));
        storeVector(arm, local);
    }
    vecTransformByMatrix3_Metropolis(arm, arm, obj + 192);
    vecNormalizeToLength_Metropolis(arm, arm, 1.0f);
    vecCross_Metropolis(torque, arm, axis);
    vecNormalizeToLength_Metropolis(torque, torque, chunk->minAngle);
    chunkClampDirectionVariance_Metropolis(obj, direction, torque);
    if (chunk->mode >= 2)
        chunkRemoveRotationAroundAxis_Metropolis(obj, direction, edge);
    matrixBuildRotation3x3FromVector_Metropolis(direction, rotation);
    matrixMultiply3x3_Metropolis(obj + 192, rotation, obj + 192);
    vecTransformByMatrix3_Metropolis(after, pivot, obj + 192);
    /* Offset the rotation so the pivot stays fixed in world space. */
    storeLoadedDifferenceXYZ(shift, after, before);
    storeLoadedDifferenceXYZ((float *)(obj + 16), (float *)(obj + 16), shift);
}
