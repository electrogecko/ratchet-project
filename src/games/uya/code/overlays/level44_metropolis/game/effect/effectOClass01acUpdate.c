// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DB020

#include "metropolis_vector.h"

typedef unsigned char u8;
extern float D_001DB020;
extern float angleAddWrapPi_Metropolis(float, float);
extern int vaFastDecTimeInt_Metropolis(int *);
extern void vaMobyDeleteFunc_Metropolis(u8 *);
extern int vaFastDecTimeByte_Metropolis(u8 *);

void effectOClass01acUpdate_Metropolis(u8 *obj)
{
    float drag;
    float magnitude;
    register float limit __asm__("$f2");
    float *v = *(float **)(obj + 104);

    storeSumXYZ((float *)(obj + 16), (float *)(obj + 16), v);
    drag = D_001DB020;
    v[2] -= 1.0f / 360.0f;
    v[0] *= drag;
    v[1] *= drag;
    if (v[2] < v[8])
        v[2] = v[8];

    *(float *)(obj + 248) = angleAddWrapPi_Metropolis(*(float *)(obj + 248), v[10]);
    *(float *)(obj + 240) = angleAddWrapPi_Metropolis(*(float *)(obj + 240), v[11] * *(int *)(v + 9));
    /* Keep the threshold load before the absolute value in the EE schedule. */
    limit = 0.785398163f;
    __asm__ ("abs.s %0,%1" : "=f"(magnitude) : "f"(*(float *)(obj + 240)), "f"(limit));
    if (magnitude > limit)
        *(int *)(v + 9) = -*(int *)(v + 9);

    if (vaFastDecTimeInt_Metropolis((int *)(v + 7)) || !obj[49]) {
        vaMobyDeleteFunc_Metropolis(obj);
        return;
    }
    if (*(int *)(v + 7) < 30 && vaFastDecTimeByte_Metropolis(obj + 35))
        vaMobyDeleteFunc_Metropolis(obj);
}
