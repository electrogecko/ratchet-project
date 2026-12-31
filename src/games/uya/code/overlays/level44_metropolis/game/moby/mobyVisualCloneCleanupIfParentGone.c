// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas

#include "metropolis_visual_clone.h"
#include "metropolis_vector.h"

extern void mobyVisualCloneDeleteSlots_Metropolis(void *);
extern void mobyAnimRefreshFramePointers_Metropolis(u8 *);
extern void vecScale_Metropolis(float *, const float *, float);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(u8 *);

void mobyVisualCloneCleanupIfParentGone_Metropolis(CloneState *state, int fade)
{
    int i;
    Vec delta;

    if (!state->active)
        return;
    if (!state->source || state->source[32] == 254 || state->source[32] == 253) {
        mobyVisualCloneDeleteSlots_Metropolis(state);
        return;
    }
    /* The next write index also anchors the delayed clone samples. */
    *(UyaQuadword *)state->positions[state->next] = *(UyaQuadword *)(state->source + 16);
    *(UyaQuadword *)state->rotations[state->next] = *(UyaQuadword *)(state->source + 240);
    state->next = (state->next + 1) % 8;
    if (++state->history > 8)
        state->history = 8;
    for (i = 0; i < state->count; ++i) {
        u8 *obj;
        int frame;
        u8 *source;
        if (state->history < state->delays[i])
            continue;
        obj = state->objects[i];
        frame = (state->next - state->delays[i] + 8) % 8;
        obj[66] = state->source[66];
        obj[67] = state->source[67];
        obj[64] = state->source[64];
        obj[65] = state->source[65];
        *(float *)(obj + 68) = *(float *)(state->source + 68);
        if (!*(short *)(obj + 170)) {
            *(int *)(obj + 88) = *(int *)(state->source + 88);
            *(int *)(obj + 92) = *(int *)(state->source + 92);
        } else {
            mobyAnimRefreshFramePointers_Metropolis(obj);
        }
        *(UyaQuadword *)(obj + 16) = *(UyaQuadword *)state->positions[frame];
        *(UyaQuadword *)(obj + 240) = *(UyaQuadword *)state->rotations[frame];
        if (state->scale[i] != 0) {
            storeLoadedDifferenceXYZ(delta, (float *)(obj + 16), (float *)(state->source + 16));
            vecScale_Metropolis(delta, delta, state->scale[i]);
            storeLoadedSumXYZ((float *)(obj + 16), (float *)(obj + 16), delta);
        }
        mobyRefreshTransformBoundsAndGrid_Metropolis(obj);
        source = state->source;
        if (*(u16 *)(source + 124) & 0x8000) {
            *(UyaQuadword *)(obj + 192) = *(UyaQuadword *)(source + 192);
            *(UyaQuadword *)(obj + 208) = *(UyaQuadword *)(source + 208);
            *(UyaQuadword *)(obj + 224) = *(UyaQuadword *)(source + 224);
        }
    }

    /* Release all slots together once the last clone has faded out. */
    if (fade) {
        int done = 1;
        for (i = 0; i < state->count; ++i) {
            u8 *obj = state->objects[i];
            if (obj) {
                obj[35] -= fade < obj[35] ? fade : obj[35];
                if (obj[35])
                    done = 0;
            }
        }
        if (done)
            mobyVisualCloneDeleteSlots_Metropolis(state);
    }
}
