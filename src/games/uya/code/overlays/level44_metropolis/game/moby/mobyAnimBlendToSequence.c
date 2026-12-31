// shelf-compile-profile: g8_opt_stack_fpu2_ps2eeas_g8

#include "metropolis_quadword.h"

typedef unsigned char u8;

typedef struct {
    u8 pad[72];
    u8 *sequences[0];
} Model;
extern UyaQuadword D_0026D7C0[];
extern void mobyAnimSetSequenceImmediate_Metropolis(u8 *, int, int);
extern void mobyAnimPlaySequenceFrameSounds_Metropolis(u8 *, int, unsigned short);
extern int mobyAnimBlendRegistryAcquireSlot_Metropolis(u8 *);
extern void mobyAnimBuildTransitionScratchPose_Metropolis(u8 *, int);
extern void mobyAnimRefreshFramePointers_Metropolis(u8 *);

void mobyAnimBlendToSequence_Metropolis(u8 *obj, int seq, int frame, int duration)
{
    int slot;
    int count = (*(Model **)(obj + 36))->sequences[seq][16];
    if (frame >= count)
        frame = count - 1;

    if (duration <= 0) {
        mobyAnimSetSequenceImmediate_Metropolis(obj, seq, frame);
        return;
    }
    if (frame > 0 && frame < 12)
        mobyAnimPlaySequenceFrameSounds_Metropolis(obj, seq, frame);

    if (*(float *)(obj + 68) > 0.025f || *(int *)(obj + 80) || *(int *)(obj + 84)) {
        slot = mobyAnimBlendRegistryAcquireSlot_Metropolis(obj);
        if (slot >= 0) {
            mobyAnimBuildTransitionScratchPose_Metropolis(obj, slot | 0x300);
            D_0026D7C0[slot] = *(UyaQuadword *)(obj + 128);
            /* Preserve the old sequence before selecting the scratch pose. */
            if (obj[66] != 255)
                obj[169] = obj[66];
            obj[66] = 255;
            obj[64] = slot;
        }
    }

    obj[65] = frame;
    obj[67] = seq;
    mobyAnimRefreshFramePointers_Metropolis(obj);
    obj[96] &= ~2;
    *(float *)(obj + 72) = 1;
    *(float *)(obj + 68) = 0;
    *(float *)(obj + 76) = 1.0f / duration;
    obj[108] = (*(Model **)(obj + 36))->sequences[seq][17];
}
