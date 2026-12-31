// shelf-compile-profile: g8_opt_stack_noczd_fpu2_subsrc_ps2eeas_g8

#include "metropolis_quadword.h"

typedef union { float v[4]; UyaQuadword q; } Corner;
typedef struct { Corner min, max; } Bounds;

extern int D_0024145C;
extern Bounds D_003B7820[];

void vaWorldSpaceToMapSpaceFromPosition_Metropolis(float *pos, float *x, float *y)
{
    int index = D_0024145C % 10;
    Corner min, max;

    if (index >= 7)
        index = 0;

    min.q = D_003B7820[index].min.q;
    max.q = D_003B7820[index].max.q;

    *x = (pos[0] - min.v[0]) / (max.v[0] - min.v[0]);
    *y = (pos[1] - min.v[1]) / (max.v[1] - min.v[1]);
    *x *= .8f;
    *y = (.35f - *y * .7f) + .35f;
    *x += .099999994f;
    *y += .16999999f;

    if (*x > 1.f)
        *x = 1.f;
    if (*x < 0.f)
        *x = 0.f;
    if (*y > 1.f)
        *y = 1.f;
    if (*y < 0.f)
        *y = 0.f;
}
