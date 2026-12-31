#include "metropolis_chunk.h"
#include "metropolis_vector.h"

typedef float Vec[4] __attribute__((aligned(16)));
extern void vecTransformByMatrix3_Metropolis(float *, const float *, const void *);
extern void gfxWaitFrameDmaMask_Metropolis(int);
extern int vaCollsphereFix_Metropolis(float *, float, int, int);
extern int vaCollLineList_Metropolis(float *, float *, int, int);
extern void vecNormalizeToLength_Metropolis(float *, const float *, float);
extern float vecDot3_Metropolis(const float *, const float *);
extern int D_0024915C, g_gfxFrameDmaBufferSize_Metropolis, D_00249150, D_0024145C;
extern int g_gfxFrameDmaBufs_Metropolis[];
extern int D_00248288;
extern float D_0025BA20[];

int chunkDoCollision_Metropolis(u8 *obj)
{
    ChunkState *ch = *(ChunkState **)(obj + 104);
    Vec center, point, delta, fix;
    int mask, list, j, i;

    vecTransformByMatrix3_Metropolis(center, ch->center, obj + 192);
    storeSumXYZ(center, center, (float *)(obj + 16));
    D_00248288 = g_gfxFrameDmaBufs_Metropolis[D_0024915C] + g_gfxFrameDmaBufferSize_Metropolis - 32768;
    if (D_00248288 < D_00249150) {
        gfxWaitFrameDmaMask_Metropolis(1);
        D_00248288 = g_gfxFrameDmaBufs_Metropolis[1 - D_0024915C] + g_gfxFrameDmaBufferSize_Metropolis - 32768;
    }
    switch (D_0024145C) {
    case 42:
    case 45: mask = 2848; break;
    case 41: mask = 3360; break;
    default: mask = 32;
    }
    list = vaCollsphereFix_Metropolis(center, ch->radius, mask | 0x42, ch->mask);
    if (list) {
        for (i = 0; i < ch->count; i++) {
            /* Skip vertices already supporting the chunk. */
            int found = 0;
            for (j = 0; j < ch->mode; j++) {
                if (ch->pad[j] == i) {
                    found = 1;
                    break;
                }
            }
            if (found)
                continue;
            {
                float *base = ch->points;
                vecTransformByMatrix3_Metropolis(point, base + i * 4, obj + 192);
            }
            storeLoadedSumXYZ(point, point, (float *)(obj + 16));
            if (vaCollLineList_Metropolis(center, point, list, 0)) {
                /* Project the penetration onto the contact normal. */
                UyaQuadword p = loadVector(point), hit;
                __asm__("lqc2 %0,%1" : "=j"(hit) : "m"(*D_0025BA20));
                __asm__("vsub.xyz %0,%0,%1" : "+j"(p) : "j"(hit));
                storeVector(delta, p);
                vecNormalizeToLength_Metropolis(D_0025BA20 + 8, D_0025BA20 + 8, 1);
                {
                    float amount = vecDot3_Metropolis(delta, D_0025BA20 + 8);
                    vecNormalizeToLength_Metropolis(fix, D_0025BA20 + 8, -amount);
                    storeLoadedSumXYZ((float *)(obj + 16), (float *)(obj + 16), fix);
                }
                return i;
            }
        }
    } else {
        ch->mode = 0;
    }
    return -1;
}
