// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_vector.h"

extern void vecTransformByMatrix3_Metropolis(float *out, const float *src, const void *matrix);
extern void chunkRemoveUnusedPivots_Metropolis(unsigned char *chunk, int lastIndex);
extern void chunkRemoveRotationAroundAxis_Metropolis(void *chunk, float *rotation, const float *axis);

int chunkAttachPivot_Metropolis(unsigned char *chunk, int pivot)
{
    unsigned char *state = *(unsigned char **)(chunk + 0x68);
    float axis[4] __attribute__((aligned(16)));

    (state + state[0x5C])[0x59] = pivot;
    ++state[0x5C];
    chunkRemoveUnusedPivots_Metropolis(chunk, state[0x5C] - 1);
    if (state[0x5C] != 1) {
        const float (*points)[4] = *(const float (**)[4])(state + 0x30);
        storeDifferenceXYZ(axis, points[state[0x59]], points[state[0x5A]]);
        vecTransformByMatrix3_Metropolis(axis, axis, chunk + 0xC0);
        chunkRemoveRotationAroundAxis_Metropolis(chunk, (float *)(state + 0x10), axis);
    }
    return state[0x5C];
}
