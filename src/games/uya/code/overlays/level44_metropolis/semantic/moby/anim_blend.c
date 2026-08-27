/* Moby animation blending into a sequence (Task 13, semantic reconstruction -- not
 * linked). */
#include "uya_overlay_types.h"

extern void mobyAnimSetSequenceImmediate_Metropolis(Moby *m, int sequence, int frame);
extern void mobyAnimPlaySequenceFrameSounds_Metropolis(Moby *m, int sequence,
                                                       unsigned short frame);
extern int mobyAnimBlendRegistryAcquireSlot_Metropolis(Moby *m);
extern void mobyAnimBuildTransitionScratchPose_Metropolis(Moby *m, int slot);
extern void mobyAnimRefreshFramePointers_Metropolis(Moby *m);

/* Transition pose staging, 16 bytes per registry slot. */
extern unsigned char g_mobyTransitionPoses[];   /* 0x26d7c0 */

/* 0x3CCCCCCD is 0.025. Compared against the live blend fraction, so it is a
 * "already blending" threshold rather than a physical quantity. */
#define BLEND_ACTIVE_EPSILON 0.025f

/* mobyAnimBlendToSequence  ~85 instructions
 * contract : (Moby *m, int sequence, int frame, int durationFrames) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Transitions into a sequence over `durationFrames`, or snaps immediately when that
 * is zero or negative.
 *
 * ## The immediate path is not an optimisation
 *
 * `durationFrames <= 0` calls mobyAnimSetSequenceImmediate and returns. That is a
 * different function with different clamping behaviour -- three clamps and a wrap,
 * versus the single clamp here -- so the two paths do not converge. Treating the
 * zero-duration case as "a blend of length zero" would take the wrong clamps.
 *
 * ## Frame sounds fire only for a narrow frame range
 *
 * `mobyAnimPlaySequenceFrameSounds` is called only when `frame - 1` is below 11
 * unsigned, i.e. frames 1..11. Outside that window the transition is silent. The
 * unsigned test also makes frame 0 skip, since 0 - 1 wraps high -- so the check is
 * three conditions in one comparison and none of them is obvious.
 *
 * ## A registry slot is taken only when a blend is already in flight
 *
 * The slot is acquired when the current blend fraction exceeds 0.025, OR either of
 * +0x50 / +0x54 is non-zero. Otherwise the code skips straight to setting the
 * frame. So the expensive transition-pose capture happens only when there is
 * something to capture -- blending from rest needs no snapshot.
 *
 * When a slot is taken, the previous sequence is preserved at +0xa9 before +0x42 is
 * overwritten with 0xFF, and only if it was not already 0xFF. That is the
 * "remember what we came from" step, and it is guarded so a second transition does
 * not overwrite the original source with the sentinel.
 */
void mobyAnimBlendToSequence_Metropolis(Moby *m, int sequence, int frame,
                                        int durationFrames)
{
    unsigned char *p = (unsigned char *)m;
    unsigned char *rec;
    int count;
    int clamped;

    rec = *(unsigned char **)((char *)m->pClass + sequence * 4 + 0x48);
    count = rec[0x10];
    clamped = (frame < count) ? frame : count - 1;

    if (durationFrames <= 0) {
        mobyAnimSetSequenceImmediate_Metropolis(m, sequence, clamped);
        return;
    }

    if ((unsigned int)(clamped - 1) < 0xB) {
        mobyAnimPlaySequenceFrameSounds_Metropolis(m, sequence,
                                                   (unsigned short)clamped);
    }

    if (*(float *)(p + 0x44) > BLEND_ACTIVE_EPSILON
        || *(int *)(p + 0x50) != 0
        || *(int *)(p + 0x54) != 0) {
        int slot = mobyAnimBlendRegistryAcquireSlot_Metropolis(m);

        if (slot >= 0) {
            int i;

            mobyAnimBuildTransitionScratchPose_Metropolis(m, slot | 0x300);

            for (i = 0; i < 4; i++) {
                *(int *)(g_mobyTransitionPoses + slot * 16 + i * 4) =
                    *(int *)(p + 0x80 + i * 4);
            }

            if (p[0x42] != 0xFF) {
                p[0xA9] = p[0x42];
            }
            p[0x42] = 0xFF;
            p[0x40] = (unsigned char)slot;
        }
    }

    p[0x41] = (unsigned char)clamped;
    p[0x43] = (unsigned char)sequence;
    mobyAnimRefreshFramePointers_Metropolis(m);

    p[0x60] &= (unsigned char)~0x02;
    *(float *)(p + 0x48) = 1.0f;
    *(int *)(p + 0x44) = 0;
    *(float *)(p + 0x4C) = 1.0f / (float)durationFrames;

    rec = *(unsigned char **)((char *)m->pClass + sequence * 4 + 0x48);
    p[0x6C] = rec[0x11];
}
