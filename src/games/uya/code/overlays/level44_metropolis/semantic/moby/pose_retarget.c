/* Moby retargeted pose buffer construction (Task 13, semantic reconstruction --
 * not linked). */
#include "uya_overlay_types.h"

extern void memClearBlock16_Metropolis(void *dst, int bytes);
extern void memCopy_Metropolis(void *dst, const void *src, int bytes);
extern void func_1264E0(int arg);

/* Pose buffer header, all halfwords:
 *   +0x06 total entry count      +0x08 source joint count, x8
 *   +0x0a source header field    +0x0c combined count, x8
 *   +0x0e second header field
 * Joint payloads are 8 bytes each starting at +0x10.
 */
#define POSE_TOTAL   0x06
#define POSE_SRCLEN  0x08
#define POSE_FIELD_A 0x0A
#define POSE_COMBINED 0x0C
#define POSE_FIELD_B 0x0E
#define POSE_PAYLOAD 0x10

/* mobyAnimBuildRetargetedPoseBuffer  ~84 instructions
 * contract : (void *layer, int sequence, int frame, void *dest) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Builds a pose buffer for one skeleton from another's animation frame, scattering
 * joints through a remap table. Two class records are involved -- `layer->+0x14`
 * supplies the source joint count and `layer->+0x18` the destination's count and
 * remap -- so this is retargeting between two skeletons named by one layer.
 *
 * CORRECTION: the first parameter was originally typed `Moby *`. It is not a Moby --
 * `mobyAnimLayerAdvanceAndBuildPose` calls this with an animation layer, whose +0x14
 * is a class record where a Moby holds unrelated data. The offsets were read
 * correctly; only the type name was wrong. See semantic/moby/anim_layer_advance.c
 * for the layer's layout.
 *
 * ## The clear size is rounded, and the rounding is the allocation
 *
 * `((sourceCount + 3) << 3) & 0xff0` -- multiply by 8, add three joints of slack,
 * then mask to a 16-byte boundary. The mask both aligns the size and **caps it at
 * 0xff0**, so a skeleton with more than about 508 joints would silently clear less
 * than it uses. Reproduced as written; the cap is in the constant, not in a check.
 *
 * ## The remap is a scatter, not a gather
 *
 * The destination class's byte table at `+0x1c + 1` is walked once per destination
 * joint, and each byte selects where that joint's 8 bytes **land** in the output.
 * So the table maps destination index to output slot, and unmapped slots keep the
 * zeros from the clear. Reading it as a gather -- indexing the source by the byte --
 * would produce a plausible pose with the joints permuted.
 *
 * ## A zero final entry is forced to 1
 *
 * The last payload slot is read as a doubleword and written as 1 if it came out
 * zero. That is a terminator the consumer relies on: an all-zero final joint would
 * read as end-of-list one entry early. It is checked rather than always written, so
 * a genuine value there survives.
 *
 * The trailing `func_1264E0(0)` is the same call `mobyRenderUploadVuConstants` and
 * `mobyRenderDrawRange` make; its role is not established here.
 */
void mobyAnimBuildRetargetedPoseBuffer_Metropolis(void *layer, int sequence, int frame,
                                                  void *dest)
{
    unsigned char *out = (unsigned char *)dest;
    unsigned char *srcClass = *(unsigned char **)((char *)layer + 0x14);
    unsigned char *dstClass = *(unsigned char **)((char *)layer + 0x18);
    int srcCount = srcClass[0x08];
    int dstCount = dstClass[0x08];
    unsigned char *frameData;
    unsigned char *remap;
    int tailBytes;
    int i;

    frameData = *(unsigned char **)(
        *(unsigned char **)(dstClass + sequence * 4 + 0x48) + frame * 4 + 0x1C);

    memClearBlock16_Metropolis(out, (((srcCount + 3) << 3) & 0xFF0));

    *(short *)(out + POSE_SRCLEN) = (short)(srcCount << 3);
    *(short *)(out + POSE_TOTAL) =
        (short)((srcCount + *(short *)(frameData + 0x0A)
                 + *(short *)(frameData + 0x0E) + 1) >> 1);
    *(short *)(out + POSE_FIELD_A) = *(short *)(frameData + 0x0A);
    *(short *)(out + POSE_COMBINED) =
        (short)((*(unsigned short *)(frameData + 0x0A) + srcCount) << 3);
    *(short *)(out + POSE_FIELD_B) = *(short *)(frameData + 0x0E);

    tailBytes = (*(short *)(frameData + 0x06) << 4) - (dstCount << 3);
    if (tailBytes != 0) {
        memCopy_Metropolis(out + (srcCount << 3) + POSE_PAYLOAD,
                           frameData + (dstCount << 3) + POSE_PAYLOAD,
                           tailBytes);
    }

    remap = *(unsigned char **)(dstClass + 0x1C) + 1;
    for (i = 0; i < dstCount; i++) {
        unsigned char slot = remap[i];

        *(unsigned long long *)(out + ((unsigned int)slot << 3) + POSE_PAYLOAD) =
            *(unsigned long long *)(frameData + POSE_PAYLOAD + i * 8);
    }

    {
        unsigned long long *last = (unsigned long long *)
            (out + ((unsigned int)*(short *)(out + POSE_TOTAL) << 4));

        if (*last == 0) {
            *last = 1;   /* terminator -- an all-zero joint would end the list early */
        }
    }

    func_1264E0(0);
}
