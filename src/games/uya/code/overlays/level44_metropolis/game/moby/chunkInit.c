// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_chunk.h"
#include "metropolis_vector.h"

extern int mobyBuildBanglePathVector_Metropolis(u8 *, float *, float *, int);
extern void effectMotionTransformVectorToMobyLocal_Metropolis(u8 *, float *, float *, int);
extern void vecScale_Metropolis(float *, const float *, float);
extern void mobyBuildBangleSegmentCenter_Metropolis(u8 *, int, float *);

void chunkInit_Metropolis(u8 *obj, int type, int bangle, float *velocity, float *direction, float gravity, int sound, int timer)
{
    ChunkState *block = *(ChunkState **)(obj + 104);
    float center[4] __attribute__((aligned(16)));
    *(int *)(obj + 152) = 0;
    *(unsigned short *)(obj + 52) |= 0x100;
    *(UyaQuadword *)block->velocity = *(UyaQuadword *)velocity;
    *(UyaQuadword *)block->direction = *(UyaQuadword *)direction;
    block->bounce = 0.45f;
    block->drag = 1.0f / 30.0f;
    block->friction = 0.5f;
    block->maxAngle = 0.0130899707f;
    block->gravity = gravity * (1.0f / 3600.0f);
    block->minAngle = 0.00174532935f;
    block->timer = timer;
    block->soundId = sound;
    block->type = type;
    block->count = 0;
    block->mode = 0;
    block->points = 0;

    /* Derive the local center from the selected bangle or the object bounds. */
    switch (type) {
    case 2:
        block->bangle = bangle;
        *(unsigned short *)(obj + 124) = (1 << bangle) | 0x8000;
        block->count = mobyBuildBanglePathVector_Metropolis(obj, block->center, block->points, bangle);
        {
            UyaQuadword local = *(UyaQuadword *)block->center;
            __asm__ ("vsub.xyz %0,%0,%1" : "+j"(local) : "j"(loadVector((float *)(obj + 16))));
            storeVector(block->center, local);
        }
        effectMotionTransformVectorToMobyLocal_Metropolis(obj, block->center, block->center, 0);
        break;
    case 0:
    case 3:
        vecScale_Metropolis(block->center, (float *)obj, 1.0f / 1024.0f);
        block->radius = ((float *)obj)[3] * (1.0f / 1024.0f);
        storeLoadedDifferenceXYZ(block->center, block->center, (float *)(obj + 16));
        effectMotionTransformVectorToMobyLocal_Metropolis(obj, block->center, block->center, 0);
        break;
    case 1:
        block->bangle = bangle;
        *(unsigned short *)(obj + 124) = (1 << bangle) | 0x8000;
        mobyBuildBangleSegmentCenter_Metropolis(obj, bangle, center);
        storeLoadedDifferenceXYZ(block->center, center, (float *)(obj + 16));
        effectMotionTransformVectorToMobyLocal_Metropolis(obj, block->center, block->center, 0);
        break;
    }
}
