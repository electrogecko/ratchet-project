/* Runtime region multi-source trigger test
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct FuncTriggerRegion {
    unsigned char transformTail[0x10];
    short polylineCount;
    short spawnPointCount;
    short runtimeBCount;
    short runtimeACount;
    unsigned char pad18[4];
    int *polylineIndices;
    int *spawnPointIndices;
    int *runtimeBIndices;
    int *runtimeAIndices;
} FuncTriggerRegion;

extern unsigned char *g_funcTriggerRegionTable_Metropolis; /* 0x2482cc */
extern unsigned char *g_effectActorPaths[];                 /* 0x28fe00 */

extern int func_00452158(float localVector[4], const void *transform);
extern int spawnPointTransformLocalVector_Metropolis(
    const float *localVector, int index, int flags);
extern int runtimeTableTransformLocalVectorA_Metropolis(
    const float *localVector, int index);
extern int runtimeTableTransformLocalVectorB_Metropolis(
    const float *localVector, int index);
extern int polylineTestCrossesScanline_Metropolis(
    float *localVector, void *points, int count);

/* func_004830A8  104 instructions
 * contract : (mutable local vector, region index) -> whether any configured trigger accepts it
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : table, list, and path indices are unchecked; the input vector may be transformed in place
 *
 * ## TRANSFORMS A POINT THEN TESTS FOUR TRIGGER-LIST FAMILIES IN RETAIL ORDER
 *
 * A valid region first passes `func_00452158` using the transform immediately
 * before its descriptor. It then tests spawn-point, runtime-B, runtime-A, and
 * polyline lists, returning one on the first hit. Assembly passes polyline data
 * at path +0x10; Ghidra printed `+4` because it typed the byte address as `int *`.
 */
int func_004830A8(float localVector[4], int regionIndex)
{
    unsigned char *table = g_funcTriggerRegionTable_Metropolis;
    FuncTriggerRegion *region;
    int i;

    if (regionIndex < 0 || regionIndex >= *(int *)table)
        return 0;

    region = (FuncTriggerRegion *)(table + regionIndex * 0x30 + 0x20);
    if (!func_00452158(localVector, region))
        return 0;

    for (i = 0; i < region->spawnPointCount; ++i) {
        if (spawnPointTransformLocalVector_Metropolis(
            localVector, region->spawnPointIndices[i], 0))
            return 1;
    }
    for (i = 0; i < region->runtimeBCount; ++i) {
        if (runtimeTableTransformLocalVectorB_Metropolis(
            localVector, region->runtimeBIndices[i]))
            return 1;
    }
    for (i = 0; i < region->runtimeACount; ++i) {
        if (runtimeTableTransformLocalVectorA_Metropolis(
            localVector, region->runtimeAIndices[i]))
            return 1;
    }
    for (i = 0; i < region->polylineCount; ++i) {
        unsigned char *path = g_effectActorPaths[region->polylineIndices[i]];
        if (polylineTestCrossesScanline_Metropolis(
            localVector, path + 0x10, *(int *)path))
            return 1;
    }

    return 0;
}
