// shelf-compile-profile: g8_opt_stack_vu0_fpu2_divmove_ps2eeas

#include "metropolis_vector.h"

extern float D_0024130C;
extern float vecDistanceSquared_Metropolis(float *, float *);
extern void vecScale_Metropolis(float *, float *, float);

void transformHistoryComputeVelocityAndAcceleration_Metropolis(float *velocity, float *accel, float *a, float *b, float *c,
    int *ta, int *tb, int *tc)
{
    float next = (*tc - *tb) / (D_0024130C * 1000.0f);
    float prev = (*tb - *ta) / (D_0024130C * 1000.0f);
    float span = prev + next;
    float va, vb, vc, aa, ab, ac;

    if (next == 0.0f || vecDistanceSquared_Metropolis(b, c) < 0.02f) {
        clearQuadword(velocity);
        clearQuadword(accel);
        return;
    }
    if (prev == 0.0f || vecDistanceSquared_Metropolis(a, b) < 0.02f) {
        storeLoadedDifferenceXYZ(velocity, c, b);
        vecScale_Metropolis(velocity, velocity, 1.0f / next);
        clearQuadword(accel);
        return;
    }

    va = next / (prev * span);
    vb = 1.0f / prev - 1.0f / next;
    vc = prev / (span * next);
    aa = 2.0f / (prev * span);
    ab = 2.0f / (prev * next);
    ac = 2.0f / (span * next);

    velocity[0] = va * -a[0] + vb * b[0] + vc * c[0];
    velocity[1] = va * -a[1] + vb * b[1] + vc * c[1];
    velocity[2] = va * -a[2] + vb * b[2] + vc * c[2];
    accel[0] = aa * a[0] - ab * b[0] + ac * c[0];
    accel[1] = aa * a[1] - ab * b[1] + ac * c[1];
    accel[2] = aa * a[2] - ab * b[2] + ac * c[2];
}
