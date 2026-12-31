// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_magnitude.h"

float func_00477D88(int *value, int target, int rate)
{
    int delta = target - *value;
    int remaining;

    if (delta > rate)
        delta = rate;
    else if (delta < -rate)
        delta = -rate;
    *value += delta;
    remaining = target - *value;
    return signedMagnitude(remaining);
}
