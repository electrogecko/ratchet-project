// shelf-compile-profile: g8_opt_stack_vu2_eeas_loop6_g0

#include "metropolis_vector.h"

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(unsigned char *part);

void vaPartType3bUpdateFollowedLifetime_Metropolis(unsigned char *part)
{
    unsigned char *data = part + 0x20;

    if (*(int *)(data + 0x10) == 1) {
        unsigned char *target = *(unsigned char **)(data + 0x14);
        if (target)
            addOffset((float *)(part + 0x10), (const float *)(target + 0x10), (const float *)data);
    }
    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA)))
        vaDeletePart_Metropolis(part);
}
