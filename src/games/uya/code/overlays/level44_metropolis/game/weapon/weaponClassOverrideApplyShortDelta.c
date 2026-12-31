// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_magnitude.h"

typedef struct {
    short pad[2];
    short base;
    short rest[61];
} WeaponClassRecord;

extern WeaponClassRecord D_003BA090[];

void weaponClassOverrideApplyShortDelta_Metropolis(int index, short *value, short current)
{
    register WeaponClassRecord *record __asm__("$4") = &D_003BA090[index];
    int base = record->base;
    register int diff __asm__("$3") = current - base;
    int delta = (short)diff;
    int previous = *value;
    register int remaining __asm__("$3") = previous - delta;
    register int accept __asm__("$2");
    int half = previous / 2;

    remaining = signedMagnitude(remaining);
    if (delta <= 0)
        return;
    if (delta < previous)
        *value = delta;
    else {
        accept = remaining < half;
        if (accept)
            *value = delta;
    }
}
