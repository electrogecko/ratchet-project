// shelf-compile-profile: g8_opt_stack_vu0_fpu2_ps2eeas
// shelf-hoist-only: D_001DB674

#include "metropolis_vector.h"

typedef unsigned char u8;
extern int g_family2CurrentTick_Metropolis[];
extern float D_001DB674;
extern void vecScale_Metropolis(float *, float *, float);
extern float vecLength_Metropolis(float *);
extern float vaFastArcTan_Metropolis(float, float);
extern void effect109dAttitudeAdvanceTowardTarget_Metropolis(u8 *, float *, float);

void effect109dAdvanceAlongTimedTarget_Metropolis(u8 *obj)
{
    float delta[4] __attribute__((aligned(16)));
    u8 *p = *(u8 **)(obj + 104);
    float *target = (float *)(p + 720);
    int steps;
    float yaw;

    storeLoadedDifferenceXYZ(delta, target, (float *)(obj + 16));
    steps = *(int *)(p + 692) + (int)D_001DB674 - g_family2CurrentTick_Metropolis[0];
    steps = (int)(steps * 0.06f);
    if (steps <= 0)
        steps = 0;
    ++steps;
    delta[2] = 0.0f;

    vecScale_Metropolis((float *)(p + 272), delta, 1.0f / steps);
    if (vecLength_Metropolis((float *)(p + 272)) != 0.0f) {
        yaw = vaFastArcTan_Metropolis(*(float *)(p + 720) - *(float *)(obj + 16),
                                      *(float *)(p + 724) - *(float *)(obj + 20));
        /* Retail keeps separate steering calls for the final step and the approach. */
        if (steps != 1) {
            effect109dAttitudeAdvanceTowardTarget_Metropolis(obj, target, yaw);
            --*(int *)(p + 592);
            return;
        } else {
            effect109dAttitudeAdvanceTowardTarget_Metropolis(obj, target, yaw);
        }
    }
    --*(int *)(p + 592);
}
