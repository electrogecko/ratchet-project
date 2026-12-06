/* Region-driven terrain, world-bucket, and moby visibility filtering
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *g_gfxTerrainInstanceBucketBegin_Metropolis;      /* 0x249064 */
extern unsigned char *g_gfxTerrainInstanceBucketEnd_Metropolis;        /* 0x249068 */
extern unsigned char *g_gfxWorldBucketBegin_Metropolis;                /* 0x248f78 */
extern unsigned char *g_gfxWorldBucketEnd_Metropolis;                  /* 0x248f7c */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;                     /* 0x2485dc */
extern unsigned char *mobyDynamicStart_Metropolis;                     /* 0x2485e0 */
extern int levelRegionFindContainingPoint_Metropolis(const void *point);

/* levelRegionApplyVisibilityFilter  70 instructions
 * contract : (activeRegion) -> void; sets region-hidden bits on terrain instances, world buckets, and active static mobys according to their containing region
 * confidence: high -- all three ranges, strides, point addresses, active-moby gate, bit masks, and equality policy are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : end pointers must be exactly reachable by their strides or the equality-terminated loops do not stop; the region query and all records are trusted
 */
void levelRegionApplyVisibilityFilter_Metropolis(int activeRegion)
{
    unsigned char *record;

    for (record = g_gfxTerrainInstanceBucketBegin_Metropolis;
         record != g_gfxTerrainInstanceBucketEnd_Metropolis;
         record += 0x20) {
        if (levelRegionFindContainingPoint_Metropolis(record) == activeRegion)
            record[0x1E] &= 0xFB;
        else
            record[0x1E] |= 0x04;
    }

    for (record = g_gfxWorldBucketBegin_Metropolis;
         record != g_gfxWorldBucketEnd_Metropolis;
         record += 0x20) {
        if (levelRegionFindContainingPoint_Metropolis(record) == activeRegion)
            record[0x16] &= 0xFE;
        else
            record[0x16] |= 0x01;
    }

    for (record = vaBEGIN_MOBY_PTR_Metropolis;
         record != mobyDynamicStart_Metropolis;
         record += 0x100) {
        if (*(short *)(record + 0xAA) != 0) {
            unsigned short flags = *(unsigned short *)(record + 0x34);
            if (levelRegionFindContainingPoint_Metropolis(record + 0x10) ==
                activeRegion)
                flags &= 0xFF7F;
            else
                flags |= 0x0080;
            *(unsigned short *)(record + 0x34) = flags;
        }
    }
}
