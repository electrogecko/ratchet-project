/* Moby animation layer advance and pose build (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern void mobyAnimBuildRetargetedPoseBuffer_Metropolis(void *layer, int sequence,
                                                         int frame, void *dest);
extern void mobyAnimDecodeFramePoseBuffer_Metropolis(const void *decodeTable,
                                                     const void *frameData,
                                                     void *dest, int jointCount);
extern void mobyAnimBuildLayerScratchPose_Metropolis(void *layer);
extern void mobyAnimBlendScratchPosePair_Metropolis(void *dest, const void *src,
                                                    short jointCount, float t);
extern void func_1264E0(int arg);

/* The animation layer. Its 0x20..0x2c block is laid out exactly like the Moby's own
 * animation block at 0x40..0x4c -- frame/sequence pair, progress, weight, rate -- but
 * the struct is not a Moby: +0x14 is a class record where a Moby keeps other data.
 * Two frames are held at once, the one being left and the one being entered:
 *
 *   +0x02  h  joint count for the scratch-pose stage
 *   +0x04  b  phase, set to 2 on every exit
 *   +0x05  b  result flags, cleared on entry (see below)
 *   +0x06  b  retarget flag for the PREVIOUS frame's buffer
 *   +0x07  b  retarget flag for the CURRENT frame's buffer
 *   +0x0c  w  joint byte list consumed by the scratch-pose builder
 *   +0x10  w  main-memory destination of the finished pose, or NULL
 *   +0x14  w  class record (sequence table at +0x48, joint count at +0x08)
 *   +0x20  b  previous frame       +0x21  b  current frame
 *   +0x22  b  previous sequence    +0x23  b  current sequence
 *   +0x24  f  progress             +0x28  f  weight        +0x2c  f  rate
 *   +0x38  w  previous frame's pose buffer
 *   +0x3c  w  current frame's pose buffer
 */
#define LAYER_ADVANCED  0x01   /* +0x05 bit 0 -- at least one frame boundary crossed */
#define LAYER_WRAPPED   0x02   /* +0x05 bit 1 -- the sequence restarted */

#define SEQ_TABLE       0x48   /* class + sequence*4 */
#define SEQ_FRAMECOUNT  0x10   /* seqRec[0x10] */
#define SEQ_DECODESEL   0x13   /* seqRec[0x13], 0xFF = frames are ready-made poses */
#define SEQ_FRAMES      0x1C   /* seqRec + 0x1c + frame*4 */

#define NO_PREVIOUS     0xFF   /* in +0x22: blend from whatever the output already holds */

#define SPR_POSE        0x70000000u   /* the scratch pose the blend reads back */

#define FRAME_PTR_MASK  0x0FFFFFFFu   /* compressed frame pointers carry tag bits */

/* mobyAnimLayerAdvanceAndBuildPose  246 instructions
 * contract : (void *owner, void *layer) -> void
 * confidence: high
 *            add in the function is the non-trapping form.
 * matchable : yes -- ordinary compiler output. No MMI, no COP2, and every integer
 *            add in the function is the non-trapping form.
 * risks    : none
 *
 * Steps one animation layer forward by `weight * rate`, crossing as many frame
 * boundaries as that step spans, then rebuilds the two pose buffers the scratch-pose
 * stage interpolates between.
 *
 * ## The first argument is never read
 *
 * `$a0` is dead: the function moves `$a1` into `$s2` in the prologue and touches
 * `$a0` only to overwrite it with the layer before the first call. It is still part
 * of the contract -- all six call sites load it from `+0x2524` of their context
 * block, and both layer-start functions pass it through untouched. Declared, and
 * unused, deliberately.
 *
 * ## Two frames, and which one owns the rate
 *
 * `+0x20`/`+0x22` name the frame being left, `+0x21`/`+0x23` the frame being
 * entered, and progress runs from 0 to 1 across the interval between them. When a
 * boundary is crossed the rate for the *next* interval is read from the record of
 * the frame just left -- `+0x20`, not `+0x21`. That reads like an off-by-one and is
 * not one: the duration belongs to the interval, and the interval is named by its
 * starting frame.
 *
 * ## Leftover progress is converted through the old rate and back through the new
 *
 * `progress = (progress - 1) / oldRate`, then after the new rate is installed,
 * `progress *= newRate`. Progress is normalised per interval, so the division
 * recovers the overshoot in absolute step units and the multiplication re-normalises
 * it into the next interval's timebase. Carrying `progress - 1` across unchanged
 * would make the layer run at the wrong speed for exactly one frame after every
 * sequence whose frames differ in length -- a drift too small to see and impossible
 * to attribute.
 *
 * ## The snap band is asymmetric on purpose
 *
 * A progress landing in (0.99, 1.01) is forced to exactly 1.0 before the loop test.
 * 1.01 and above is left alone, so a step that overshoots badly still carries its
 * remainder. Only the near-misses are absorbed, which is what keeps the division
 * above from amplifying float error at the boundary.
 *
 * ## `0xFF` in the previous sequence means "blend from what is already there"
 *
 * `mobyAnimLayerStartDirect` plants 0xFF in `+0x20` and `+0x22`, and the Moby's own
 * `mobyAnimBlendToSequence*` plants it in `+0x42` -- the same field one struct over.
 * On that path there is no previous frame to interpolate from, so instead:
 *
 *   - progress is temporarily forced to 0 and `+0x10` to NULL, which makes
 *     `mobyAnimBuildLayerScratchPose` stop before its scratchpad-to-memory DMA and
 *     leave the pure target pose sitting in scratchpad
 *   - all three clobbered fields are restored
 *   - the existing output pose is blended toward that target by
 *     `step / (1 - (progress - step))`
 *
 * That divisor is the distance still to cover as of the previous step, so the ratio
 * is the fraction of the *remaining* gap this step closes. Applying it repeatedly
 * reproduces an absolute lerp without ever storing the start pose -- which is the
 * only reason this branch can work with one buffer instead of two.
 *
 * The loop and this branch are mutually exclusive, which is what makes the
 * arithmetic sound: `+0x22` is assigned from `+0x23` inside the loop body, so if any
 * boundary was crossed `+0x22` is a real sequence and cannot be 0xFF. Reaching here
 * therefore guarantees progress advanced by exactly one `step`, and
 * `progress - step` really is the previous progress.
 *
 * ## `seqRec[0x13] == 0xFF` means the frames need no decoding
 *
 * Both build sites branch on it. When set, the frame pointer *is* a finished pose
 * buffer and is simply installed; the rate for such a frame is a float at its start.
 * Otherwise the frame is compressed: the pointer is masked with 0x0fffffff to drop
 * its tag bits, the rate comes from a signed halfword frame count at offset 0, and
 * the decoder is handed a table sitting past the frame pointer array at
 * `seqRec + 0x1c + (frameCount + seqRec[0x13]) * 4`. A zero halfword sets the rate
 * to zero rather than dividing, which parks the layer instead of producing infinity.
 *
 * This pins `mobyAnimDecodeFramePoseBuffer`'s contract, which was the open question
 * blocking it: `(decodeTable, frameData, destBuffer, jointCount)`, joint count taken
 * from the class at `+0x08` -- the same byte `mobyAnimBuildRetargetedPoseBuffer`
 * reads.
 */
void mobyAnimLayerAdvanceAndBuildPose_Metropolis(void *owner, void *layer)
{
    unsigned char *l = (unsigned char *)layer;
    float step = *(float *)(l + 0x28) * *(float *)(l + 0x2C);
    unsigned char *cls;
    unsigned char *seqRec;

    (void)owner;

    l[0x05] = 0;

    if (step != 0.0f) {
        float progress = *(float *)(l + 0x24) + step;

        *(float *)(l + 0x24) = progress;
        if (progress > 0.99f && progress < 1.01f) {
            *(float *)(l + 0x24) = 1.0f;
        }

        while (*(float *)(l + 0x24) >= 1.0f) {
            unsigned char *prevRec;
            int nextFrame;
            float oldRate;

            l[0x05] |= LAYER_ADVANCED;
            l[0x20] = l[0x21];

            if (l[0x07] != 0 && l[0x06] == 0) {
                *(int *)(l + 0x38) = *(int *)(l + 0x3C);
            }

            cls = *(unsigned char **)(l + 0x14);
            l[0x06] = l[0x07];
            l[0x22] = l[0x23];

            nextFrame = l[0x21] + 1;
            l[0x21] = (unsigned char)nextFrame;

            seqRec = *(unsigned char **)(cls + l[0x22] * 4 + SEQ_TABLE);
            if ((unsigned char)nextFrame >= seqRec[SEQ_FRAMECOUNT]) {
                l[0x21] = 0;
                l[0x05] |= LAYER_WRAPPED;
            }

            oldRate = *(float *)(l + 0x2C);
            *(float *)(l + 0x24) = (*(float *)(l + 0x24) - 1.0f) / oldRate;

            prevRec = *(unsigned char **)(cls + l[0x22] * 4 + SEQ_TABLE);
            if (prevRec[SEQ_DECODESEL] == 0xFF) {
                *(float *)(l + 0x2C) =
                    **(float **)(prevRec + l[0x20] * 4 + SEQ_FRAMES);
            } else {
                const short *hdr = (const short *)
                    (*(unsigned int *)(prevRec + l[0x20] * 4 + SEQ_FRAMES)
                     & FRAME_PTR_MASK);

                if (*hdr == 0) {
                    *(int *)(l + 0x2C) = 0;
                } else {
                    *(float *)(l + 0x2C) = 1.0f / (float)*hdr;
                }
            }

            *(float *)(l + 0x24) = *(float *)(l + 0x24) * *(float *)(l + 0x2C);
        }
    }

    /* Build the pose for the frame being entered. */
    if (l[0x07] != 0) {
        mobyAnimBuildRetargetedPoseBuffer_Metropolis(l, l[0x23], l[0x21],
                                                     *(void **)(l + 0x3C));
    } else {
        cls = *(unsigned char **)(l + 0x14);
        seqRec = *(unsigned char **)(cls + l[0x23] * 4 + SEQ_TABLE);

        if (seqRec[SEQ_DECODESEL] == 0xFF) {
            *(int *)(l + 0x3C) = *(int *)(seqRec + l[0x21] * 4 + SEQ_FRAMES);
        } else {
            mobyAnimDecodeFramePoseBuffer_Metropolis(
                seqRec + SEQ_FRAMES
                    + (seqRec[SEQ_FRAMECOUNT] + seqRec[SEQ_DECODESEL]) * 4,
                *(void **)(seqRec + l[0x21] * 4 + SEQ_FRAMES),
                *(void **)(l + 0x3C),
                cls[0x08]);
            func_1264E0(0);
        }
    }

    if (l[0x22] == NO_PREVIOUS) {
        float progress = *(float *)(l + 0x24);
        void *dest = *(void **)(l + 0x10);
        int savedPrev = *(int *)(l + 0x38);
        float t = step / (1.0f - (progress - step));

        *(int *)(l + 0x24) = 0;
        *(void **)(l + 0x10) = 0;
        *(int *)(l + 0x38) = *(int *)(l + 0x3C);
        mobyAnimBuildLayerScratchPose_Metropolis(l);

        *(float *)(l + 0x24) = progress;
        *(int *)(l + 0x38) = savedPrev;
        *(void **)(l + 0x10) = dest;
        mobyAnimBlendScratchPosePair_Metropolis(dest, (const void *)SPR_POSE,
                                                *(short *)(l + 0x02), t);
        l[0x04] = 2;
        return;
    }

    /* Build the pose for the frame being left, then interpolate the pair. */
    if (l[0x06] != 0) {
        mobyAnimBuildRetargetedPoseBuffer_Metropolis(l, l[0x22], l[0x20],
                                                     *(void **)(l + 0x38));
    } else {
        cls = *(unsigned char **)(l + 0x14);
        seqRec = *(unsigned char **)(cls + l[0x22] * 4 + SEQ_TABLE);

        if (seqRec[SEQ_DECODESEL] == 0xFF) {
            *(int *)(l + 0x38) = *(int *)(seqRec + l[0x20] * 4 + SEQ_FRAMES);
        } else {
            mobyAnimDecodeFramePoseBuffer_Metropolis(
                seqRec + SEQ_FRAMES
                    + (seqRec[SEQ_FRAMECOUNT] + seqRec[SEQ_DECODESEL]) * 4,
                *(void **)(seqRec + l[0x20] * 4 + SEQ_FRAMES),
                *(void **)(l + 0x38),
                cls[0x08]);
            func_1264E0(0);
        }
    }

    mobyAnimBuildLayerScratchPose_Metropolis(l);
    l[0x04] = 2;
}
