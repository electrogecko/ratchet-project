// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas

#include "metropolis_chunk.h"
#include "metropolis_vector.h"

extern float D_0025BA40[];
extern void chunkMoveFreeSphere_Metropolis(u8 *);
extern int chunkDoCollisionSphere_Metropolis(u8 *);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern void vecCross_Metropolis(float *, const float *, const float *);
extern void chunkClampDirectionVariance_Metropolis(u8 *, float *, float *);
extern void effectMotionGetMovementAxisVector_Metropolis(void *, float *, int);
extern float vecDot3_Metropolis(const float *, const float *);
extern float vecLength_Metropolis(const float *);
extern void dampFloatTowardTarget_Metropolis(float *, float, float);
extern void vecNormalizeToLengthWrapper_Metropolis(float *, const float *, float);
extern void func_00452B18(float *, float *, float *, float);
extern int vaSoundMobyPlayFunc_Metropolis(int, int, u8 *);
extern int soundPlayGlobalDefinition_Metropolis(int, int, u8 *);
extern void soundMarkHandleFlag40_Metropolis(int, float *);
extern void vecReflectAcrossNormalIfIncoming_Metropolis(float *, float *, float *);

int chunkSphereTypeMove_Metropolis(u8 *obj)
{
    ChunkState *block = *(ChunkState **)(obj + 104);
    float cross[4] __attribute__((aligned(16)));
    float axis[4] __attribute__((aligned(16)));
    float impulse[4] __attribute__((aligned(16)));
    float roll[4] __attribute__((aligned(16)));
    float magnitude;
    float speed;
    float impact, bounce;
    int handle;

    chunkMoveFreeSphere_Metropolis(obj);
    if (chunkDoCollisionSphere_Metropolis(obj)) {
        vecNormalizeToLength_Metropolis(D_0025BA40, D_0025BA40, 1.0f);
        vecCross_Metropolis(cross, D_0025BA40, block->velocity);
        chunkClampDirectionVariance_Metropolis(obj, block->direction, cross);
        effectMotionGetMovementAxisVector_Metropolis(obj + 16, axis, 1);
        if (vecDot3_Metropolis(axis, D_0025BA40) > 0.7f) {
            impact = vecDot3_Metropolis(block->velocity, D_0025BA40);
            bounce = impact * 0.5f;
            if (__builtin_fabsf(bounce) < 1.0f / 30.0f)
                bounce = 0;
            vecNormalizeToLength_Metropolis(impulse, D_0025BA40, impact + bounce);
            storeDifferenceXYZ(block->velocity, block->velocity, impulse);
            /* Small impacts transition to rolling along the surface. */
            if (bounce == 0) {
                speed = vecLength_Metropolis(block->velocity);
                dampFloatTowardTarget_Metropolis(&speed, 1.0f / 30.0f, 0.00194444449f);
                vecNormalizeToLength_Metropolis(block->velocity, block->velocity, speed);
                vecCross_Metropolis(roll, block->velocity, D_0025BA40);
                vecNormalizeToLengthWrapper_Metropolis(roll, roll, (vecLength_Metropolis(roll) * -0.5f) / block->radius);
                func_00452B18(block->direction, block->direction, roll, 0.1f);
            }
            __asm__ ("abs.s %0,%1" : "=f"(magnitude) : "f"(impact));
            if (magnitude >= 1.0f / 30.0f) {
                if (block->soundId != 255)
                    handle = vaSoundMobyPlayFunc_Metropolis(block->soundId, 0, obj);
                else
                    handle = soundPlayGlobalDefinition_Metropolis(8, 0, obj);
                if (handle != -1)
                    soundMarkHandleFlag40_Metropolis(handle, block->center);
            }
        } else {
            vecReflectAcrossNormalIfIncoming_Metropolis(block->velocity, block->velocity, D_0025BA40);
        }
    }
    return 0;
}
