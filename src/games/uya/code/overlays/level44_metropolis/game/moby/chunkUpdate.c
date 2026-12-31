// shelf-compile-profile: g8_opt_stack_eeas_loop6_g1

#include "metropolis_chunk.h"

extern void effectMotionPVarOffsetToWorld_Metropolis(u8 *, float *);
extern int chunkUnpackCollisionData_Metropolis(u8 *, float *, int);
extern void mobyBuildBanglePathVector_Metropolis(u8 *, float *, float *, int);
extern int chunkBlockTypeMove_Metropolis(u8 *);
extern int vaFastDecTimeShort_Metropolis(short *);
extern int chunkRodTypeMove_Metropolis(u8 *);
extern int chunkBallsTypeMove_Metropolis(u8 *);
extern int chunkSphereTypeMove_Metropolis(u8 *);

int chunkUpdate_Metropolis(u8 *obj)
{
    float offset[4] __attribute__((aligned(16)));
    float points[128] __attribute__((aligned(16)));
    float path[4] __attribute__((aligned(16)));
    ChunkState *block = *(ChunkState **)(obj + 104);
    int done = 0;
    float *pos;

    effectMotionPVarOffsetToWorld_Metropolis(obj, offset);
    switch (block->type) {
    case 0:
    case 2:
        if (block->type == 0)
            block->count = chunkUnpackCollisionData_Metropolis(obj, points, 32);
        else
            mobyBuildBanglePathVector_Metropolis(obj, path, points, block->bangle);
        /* The collision points are local to this update. */
        block->points = points;
        done = chunkBlockTypeMove_Metropolis(obj);
        if (block->mode || vaFastDecTimeShort_Metropolis(&block->timer))
            done = 1;
        block->points = 0;
        break;
    case 4:
        done = chunkRodTypeMove_Metropolis(obj);
        break;
    case 5:
        done = chunkBallsTypeMove_Metropolis(obj);
        break;
    case 1:
    case 3:
        done = chunkSphereTypeMove_Metropolis(obj);
        if (vaFastDecTimeShort_Metropolis(&block->timer))
            done = 1;
        break;
    }
    pos = (float *)obj;
    if (pos[4] < 2 || pos[4] > 1021 ||
        pos[5] < 2 || pos[5] > 1021 ||
        pos[6] < 2 || pos[6] > 1021)
        return 1;
    return done;
}
