// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

typedef unsigned char u8;
typedef struct {
    float center[3], radius;
    u8 pad[32];
} Volume;
typedef struct {
    int count;
    int pad[3];
    Volume volumes[1];
} Cell;
extern int *D_00247F40;
extern float vecLength3_Metropolis(float *);
extern int cameraFocusVolumeContainsPosition_Metropolis(float *, Volume *, float);

Volume *cameraFindFocusVolumeAtPosition_Metropolis(float *point, float margin)
{
    float saved[4] __attribute__((aligned(16)));
    float delta[4] __attribute__((aligned(16)));
    int x, y, i;
    Cell *cell;
    float *pos = saved;

    *(UyaQuadword *)saved = *(UyaQuadword *)point;
    x = (int)(saved[0] * 0.0625f);
    y = (int)(saved[1] * 0.0625f);
    if (x < 0 || y < 0 || x > 64 || y > 64)
        return 0;

    /* Nonzero grid entries are byte offsets from the grid base. */
    cell = (Cell *)D_00247F40[y * 64 + x];
    if (!cell)
        return 0;
    cell = (Cell *)((u8 *)cell + (unsigned)D_00247F40);

    for (i = 0; i < cell->count; ++i) {
        Volume *v = &cell->volumes[i];
        storeLoadedDifferenceXYZ(delta, v->center, pos);
        {
            float radius = v->radius;
            delta[3] = 1.0f;
            if (vecLength3_Metropolis(delta) < radius + margin &&
                cameraFocusVolumeContainsPosition_Metropolis(pos, v, margin))
                return v;
        }
    }
    return 0;
}
