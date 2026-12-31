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

extern unsigned char *D_002482CC;
extern unsigned char *D_28FE00[];

extern int func_00452158(float localVector[4], const void *transform);
extern int spawnPointTransformLocalVector_Metropolis(
    const float *localVector, int index, int flags);
extern int runtimeTableTransformLocalVectorA_Metropolis(
    const float *localVector, int index);
extern int runtimeTableTransformLocalVectorB_Metropolis(
    const float *localVector, int index);
extern int polylineTestCrossesScanline_Metropolis(
    float *localVector, void *points, int count);

int func_004830A8(float localVector[4], int regionIndex)
{
    int offset;
    FuncTriggerRegion *region;
    int i;

    if (regionIndex < 0 || regionIndex >= *(int *)D_002482CC)
        return 0;

    offset = regionIndex * 0x30 + 0x20;
    if (!func_00452158(localVector, D_002482CC + offset))
        return 0;

    region = (FuncTriggerRegion *)(D_002482CC + offset);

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
        unsigned char *path = D_28FE00[region->polylineIndices[i]];
        if (polylineTestCrossesScanline_Metropolis(
            localVector, path + 0x10, *(int *)path))
            return 1;
    }

    return 0;
}
