// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_chunk.h"

extern float D_0025BA40[];
extern void chunkMovePivot_Metropolis(u8 *);
extern void chunkMoveFree_Metropolis(u8 *);
extern int chunkDoCollision_Metropolis(u8 *);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern void vecCross_Metropolis(float *, const float *, const float *);
extern void chunkClampDirectionVariance_Metropolis(u8 *, float *, float *);
extern void effectMotionGetMovementAxisVector_Metropolis(void *, float *, int);
extern int chunkReflectVector_Metropolis(float *, float *, float *, float, float);
extern int vaSoundMobyPlayFunc_Metropolis(int, int, void *);
extern void chunkAttachPivot_Metropolis(u8 *, int, float *);
extern void soundMarkHandleFlag40_Metropolis(int, float *);

int chunkBlockTypeMove_Metropolis(u8 *obj)
{
    ChunkState *block = *(ChunkState **)(obj + 104);
    float cross[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    int hit;

    if (block->mode >= 3)
        return 1;
    if (block->mode)
        chunkMovePivot_Metropolis(obj);
    else
        chunkMoveFree_Metropolis(obj);
    hit = chunkDoCollision_Metropolis(obj);
    if (hit != -1) {
        int handle = -1;
        vecNormalizeToLength_Metropolis(D_0025BA40, D_0025BA40, 1.0f);
        vecCross_Metropolis(cross, D_0025BA40, block->velocity);
        chunkClampDirectionVariance_Metropolis(obj, block->direction, cross);
        effectMotionGetMovementAxisVector_Metropolis(obj + 16, axis, 1);
        if (!chunkReflectVector_Metropolis(block->velocity, D_0025BA40, axis, block->bounce, block->drag)) {
            if (block->soundId != 255 && !block->mode)
                handle = vaSoundMobyPlayFunc_Metropolis(block->soundId, 0, obj);
            chunkAttachPivot_Metropolis(obj, hit, axis);
        } else if (block->soundId != 255) {
            handle = vaSoundMobyPlayFunc_Metropolis(block->soundId, 0, obj);
        }
        if (handle != -1)
            soundMarkHandleFlag40_Metropolis(handle, block->center);
    }
    return 0;
}
