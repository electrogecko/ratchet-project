// shelf-compile-profile: g64_opt_stack_vu0_ps2eeas_g64

#include "metropolis_quadword.h"

typedef struct {
    int pad;
    short x, y, z, dx, dy, dz;
} Rotation;

extern struct {
    char pad[32];
    Rotation *slots[1];
} *D_00248FA0;
extern float D_00248FC0[16];
extern void matrixFromEuler4x4Scalar_Metropolis(float *, float *);

void gfxUpdateDynamicModelRotation_Metropolis(int index, int ticks)
{
    Rotation *r = D_00248FA0->slots[index];
    float angles[4] __attribute__((aligned(16)));

    if (ticks > 0) {
        do {
            r->x += r->dx;
            r->y += r->dy;
            r->z += r->dz;
        } while (--ticks);
    }

    clearQuadword(angles);
    if (r->x)
        angles[0] = r->x * 0.00009587379924f;
    if (r->y)
        angles[1] = r->y * 0.00009587379924f;
    if (r->z)
        angles[2] = r->z * 0.00009587379924f;

    matrixFromEuler4x4Scalar_Metropolis(D_00248FC0, angles);
}
