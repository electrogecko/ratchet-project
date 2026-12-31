// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

#include "metropolis_visual_clone.h"

extern u8 *vaMobyCreateFunc_Metropolis(int, int);

void mobyVisualCloneSpawnSlot_Metropolis(CloneState *state, int opacity, int slot, float value)
{
    u8 *obj;

    if (state->count == 4 || slot >= 9)
        return;
    obj = vaMobyCreateFunc_Metropolis(*(short *)(state->source + 170), 128);
    if (!obj)
        return;
    *(u16 *)(obj + 124) = *(u16 *)(state->source + 124);
    *(u16 *)(obj + 50) = *(u16 *)(state->source + 50);
    *(long *)(obj + 56) = *(long *)(state->source + 56);
    *(float *)(obj + 44) = *(float *)(state->source + 44);
    *(int *)(obj + 120) = *(int *)(state->source + 120);
    obj[49] = 1;
    *(u16 *)(obj + 52) = 0x80a;
    obj[48] = 0;
    *(u16 *)(obj + 52) |= *(u16 *)(state->source + 52) & 0x8000;
    *(int *)(obj + 152) = 0;
    obj[35] = opacity;

    /* Publish the clone after copying the source appearance. */
    state->delays[state->count] = slot;
    state->opacities[state->count] = opacity;
    state->scale[state->count] = value;
    state->objects[state->count] = obj;
    ++state->count;
}
