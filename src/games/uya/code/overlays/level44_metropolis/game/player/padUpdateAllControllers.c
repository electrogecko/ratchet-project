/* shelf-compile-profile: opt_stack */

#include "uya_overlay_types.h"

typedef struct PadState_Metropolis {
    unsigned char data[1472];
} PadState_Metropolis;

extern PadState_Metropolis g_padStates_Metropolis[8];
extern void padPollControllerAndUpdate_Metropolis(PadState_Metropolis *pad);

void padUpdateAllControllers_Metropolis(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        padPollControllerAndUpdate_Metropolis(&g_padStates_Metropolis[i]);
    }
}
