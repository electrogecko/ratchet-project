// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

#include "metropolis_quadword.h"

/* Seed the dead reckoning history with the initial position. */
void drInitVars_Metropolis(
    void *historyMemory,
    const UyaQuadword *position,
    int timestamp)
{
    unsigned char *history = (unsigned char *)historyMemory;
    int baseTick = timestamp - 30;

    *(int *)(history + 0x138) = 0;
    *(int *)(history + 0x144) = 30;
    *(int *)(history + 0x130) = 0;
    *(int *)(history + 0x134) = 0;

    *(UyaQuadword *)(history + 0x00) = *position;
    *(UyaQuadword *)(history + 0x10) = *position;
    *(int *)(history + 0x20) = timestamp - 32;
    clearQuadword(history + 0x30);
    clearQuadword(history + 0x40);
    *(int *)(history + 0x24) = timestamp - 31;
    clearQuadword(history + 0x50);
    *(int *)(history + 0x28) = 0;
    clearQuadword(history + 0x60);
    clearQuadword(history + 0xA0);
    clearQuadword(history + 0xB0);

    *(UyaQuadword *)(history + 0x70) = *position;
    *(UyaQuadword *)(history + 0x80) = *position;
    *(UyaQuadword *)(history + 0x90) = *position;
    *(int *)(history + 0xF4) = baseTick;
    *(int *)(history + 0xF8) = baseTick;
    *(int *)(history + 0x15C) = -1;
    *(int *)(history + 0xFC) = baseTick;
    *(int *)(history + 0x158) = -1;
    *(int *)(history + 0x148) = 1;
}
