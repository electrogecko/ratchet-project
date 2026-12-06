/* shelf-compile-profile: opt_stack */
typedef struct { int f0; int f4; int f8; int fc; } Vec4;
typedef struct {
    int f0; int f4; int f8; int fc;
    int f10[4];
    Vec4 f20[2];
    Vec4 f40[1];
} RegionTable;
extern RegionTable D_00264E80;
int levelRegionPointInsideBounds_Metropolis(void*, void*, void*);
int levelRegionFindContainingPoint_Metropolis(void* a0) {
    int i;
    for (i = D_00264E80.fc - 1; i >= 0; i--) {
        if (levelRegionPointInsideBounds_Metropolis(a0, &D_00264E80.f20[i], &D_00264E80.f40[i]) != 0) {
            return i + 1;
        }
    }
    return 0;
}
