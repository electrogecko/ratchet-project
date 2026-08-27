/* Moby animation blending, flag-driven variant (Task 13, semantic reconstruction
 * -- not linked). */
#include "uya_overlay_types.h"

extern void mobyAnimSetSequenceImmediate_Metropolis(Moby *m, int sequence, int frame);
extern void mobyAnimPlaySequenceFrameSounds_Metropolis(Moby *m, int sequence,
                                                       unsigned short frame);
extern int mobyAnimBlendRegistryAcquireSlot_Metropolis(Moby *m);
extern void mobyAnimBuildTransitionScratchPose_Metropolis(Moby *m, int slot);
extern void mobyAnimRefreshFramePointers_Metropolis(Moby *m);

extern unsigned char g_mobyTransitionPoses[];   /* 0x26d7c0, 16 bytes per slot */

#define BLEND_ACTIVE_EPSILON 0.025f   /* 0x3CCCCCCD */

/* Caller flags, all in the fifth argument. */
#define BLENDEX_POSE_MODE_A  0x01   /* clears bit 8 of the scratch-pose selector */
#define BLENDEX_POSE_MODE_B  0x02   /* sets bit 9 instead */
#define BLENDEX_FORCE_SLOT   0x04   /* take a slot even when nothing is in flight */
#define BLENDEX_NO_SOUNDS    0x08   /* suppress frame sounds */
#define BLENDEX_SET_FLAG_7E  0x10   /* set bit 2 of +0x7e rather than clearing it */

/* mobyAnimBlendToSequenceEx  ~110 instructions
 * contract : (Moby *m, int sequence, int frame, int durationFrames, int flags)
 *            -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The flag-driven form of mobyAnimBlendToSequence. Reconstructed after its sibling
 * so the differences are the interesting part -- structurally they are the same
 * function with five caller-supplied overrides.
 *
 * ## What the flags change, and one thing they do not
 *
 * | flag | effect |
 * |---|---|
 * | 0x08 | suppress the frame sounds this sibling always plays |
 * | 0x04 | acquire a registry slot even when no blend is in flight |
 * | 0x01 / 0x02 | select which scratch-pose the transition builds |
 * | 0x10 | set bit 2 of +0x7e instead of clearing it |
 *
 * The frame is **not** clamped here. The plain variant clamps it against the
 * sequence's frame count before doing anything; this one writes the caller's value
 * to +0x41 directly. So `Ex` trusts its caller where the other does not, and a
 * caller migrating between the two loses that clamp silently.
 *
 * ## The pose selector is built by two conditional moves, not a switch
 *
 * `slot | 0x100` by default, `slot` alone when 0x01 is set, and `slot | 0x200` when
 * 0x02 is set -- the second applied after the first via `movn`, so 0x02 wins when
 * both are given. That precedence is invisible in the flag names and is the kind of
 * thing an `if/else if` reconstruction would reverse.
 *
 * ## Frame sounds keep the same narrow window
 *
 * Still `frame - 1 < 10` unsigned, so frames 1..10 -- one narrower than the plain
 * variant's 1..11. Two nearly-identical functions with different sound windows;
 * both reproduced as written rather than reconciled.
 */
void mobyAnimBlendToSequenceEx_Metropolis(Moby *m, int sequence, int frame,
                                          int durationFrames, int flags)
{
    unsigned char *p = (unsigned char *)m;
    unsigned char *rec;

    if (durationFrames <= 0) {
        mobyAnimSetSequenceImmediate_Metropolis(m, sequence, frame);
        return;
    }

    if ((unsigned int)(frame - 1) < 0xA && !(flags & BLENDEX_NO_SOUNDS)) {
        mobyAnimPlaySequenceFrameSounds_Metropolis(m, sequence,
                                                   (unsigned short)frame);
    }

    if (*(float *)(p + 0x44) > BLEND_ACTIVE_EPSILON
        || *(int *)(p + 0x50) != 0
        || *(int *)(p + 0x54) != 0
        || (flags & BLENDEX_FORCE_SLOT)) {
        int slot = mobyAnimBlendRegistryAcquireSlot_Metropolis(m);

        if (slot >= 0) {
            int selector = slot | 0x100;
            int i;

            if (flags & BLENDEX_POSE_MODE_A) {
                selector = slot;
            }
            if (flags & BLENDEX_POSE_MODE_B) {
                selector |= 0x200;
            }
            mobyAnimBuildTransitionScratchPose_Metropolis(m, selector);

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

    p[0x41] = (unsigned char)frame;   /* no clamp -- see note */
    p[0x43] = (unsigned char)sequence;
    mobyAnimRefreshFramePointers_Metropolis(m);

    p[0x60] &= (unsigned char)~0x02;
    *(float *)(p + 0x48) = 1.0f;
    *(int *)(p + 0x44) = 0;
    *(float *)(p + 0x4C) = 1.0f / (float)durationFrames;

    rec = *(unsigned char **)((char *)m->pClass + sequence * 4 + 0x48);
    p[0x6C] = rec[0x11];

    if (flags & BLENDEX_SET_FLAG_7E) {
        p[0x7E] |= 0x04;
    } else {
        p[0x7E] &= (unsigned char)~0x04;
    }
}
