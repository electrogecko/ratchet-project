// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_chunk.h"
#include "metropolis_vector.h"

typedef float Vec[4] __attribute__((aligned(16)));
extern void vecTransformByMatrix3_Metropolis(float *, const float *, const void *);
extern float vecDot3_Metropolis(const float *, const float *);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern void vecCross_Metropolis(float *, const float *, const float *);

void chunkRemoveUnusedPivots_Metropolis(u8 *obj, int index, float *normal)
{
    ChunkState *chunk = *(ChunkState **)(obj + 104);
    Vec base, points[3], projected, ac, bc, ab, ba;
    int i;

    /* Project onto the plane perpendicular to the contact normal. */
    vecTransformByMatrix3_Metropolis(base, chunk->points + 4 * chunk->pad[index], obj + 192);
    vecNormalizeToLength_Metropolis(projected, normal, vecDot3_Metropolis(normal, base));
    storeLoadedDifferenceXYZ(base, base, projected);
    for (i = 0; i < chunk->mode; ++i) {
        if (chunk->pad[i] == index) {
            *(UyaQuadword *)points[i] = *(UyaQuadword *)base;
        } else {
            storeLoadedDifferenceXYZ(points[i], chunk->points + 4 * chunk->pad[i], chunk->points + 4 * chunk->pad[index]);
            vecTransformByMatrix3_Metropolis(points[i], points[i], obj + 192);
            vecNormalizeToLength_Metropolis(projected, normal, vecDot3_Metropolis(normal, points[i]));
            storeLoadedDifferenceXYZ(points[i], points[i], projected);
            if (vecDot3_Metropolis(points[i], base) > 0) {
                chunk->pad[i] = chunk->pad[chunk->mode - 1];
                --chunk->mode;
            }
        }
    }
    /* Test the two candidate edges against the third pivot. */
    if (chunk->mode == 3) {
        vecCross_Metropolis(ac, points[0], points[2]);
        vecCross_Metropolis(bc, points[1], points[2]);
        vecCross_Metropolis(ab, points[0], points[1]);
        vecCross_Metropolis(ba, points[1], points[0]);
        if (vecDot3_Metropolis(ac, ab) < 0) {
            chunk->pad[1] = chunk->pad[2];
            --chunk->mode;
        } else if (vecDot3_Metropolis(bc, ba) < 0) {
            chunk->pad[0] = chunk->pad[2];
            --chunk->mode;
        }
    }
}
