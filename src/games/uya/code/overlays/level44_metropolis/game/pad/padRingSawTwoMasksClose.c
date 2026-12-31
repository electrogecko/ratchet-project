// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_magnitude.h"

struct PadData;
extern unsigned int vaPadRingBitsOn_Metropolis(unsigned int mask, int frames, int *outIdx, struct PadData *pad);

int padRingSawTwoMasksClose_Metropolis(unsigned int first, unsigned int second, int frames, int distance, struct PadData *pad)
{
    int indices[2];
    int found = 0;

    if (vaPadRingBitsOn_Metropolis(first, frames, &indices[0], pad) &&
        vaPadRingBitsOn_Metropolis(second, frames, &indices[1], pad))
        found = signedMagnitude(indices[0] - indices[1]) < distance;
    return found;
}
