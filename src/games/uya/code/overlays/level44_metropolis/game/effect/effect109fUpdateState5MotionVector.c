// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas
// shelf-hoist-only: D_001DBB50

#include "metropolis_vector.h"

typedef unsigned char u8;
extern int g_family2CurrentTick_Metropolis[];
extern float D_001DBB50;
extern void vecScale_Metropolis(float *, float *, float);
extern float vecLength_Metropolis(float *);
extern void effect109fSyncPairAnimation_Metropolis(u8 *, int, int, int);
extern float vaFastArcTan_Metropolis(float, float);
extern void effect109fRefreshAttitudeGateForTarget_Metropolis(u8 *, float *, int, float);

void effect109fUpdateState5MotionVector_Metropolis(u8 *obj)
{
    float delta[4] __attribute__((aligned(16)));
    u8 *p = *(u8 **)(obj + 104);
    float *target = (float *)(p + 768);
    float *pos = (float *)(obj + 16);
    int ticks, steps;
    float length;

    storeLoadedDifferenceXYZ(delta, target, pos);
    ticks = *(int *)(p + 708) + (int)D_001DBB50 - g_family2CurrentTick_Metropolis[0];
    steps = (int)(ticks * 0.06f);
    if (steps < 0)
        steps = 0;

    vecScale_Metropolis((float *)(p + 272), delta, 1.0f / (steps + 1));
    length = vecLength_Metropolis((float *)(p + 272));
    if (length > 0.0f) {
        effect109fSyncPairAnimation_Metropolis(obj, 10, 0, 20);
        *(float *)(*(u8 **)(p + 624) + 248) = *(float *)(obj + 248);
    }

    if (length == 0.0f) {
        --*(int *)(p + 604);
        return;
    }

    effect109fRefreshAttitudeGateForTarget_Metropolis(obj, target, 0,
        vaFastArcTan_Metropolis(*(float *)(p + 768) - *(float *)(obj + 16),
                                *(float *)(p + 772) - *(float *)(obj + 20)));
    {
        register int remaining __asm__("$3") = *(int *)(p + 604);
        *(int *)(p + 604) = remaining - 1;
    }
}
