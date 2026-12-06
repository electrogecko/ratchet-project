/* Scratch circular-span DMA copy partitioning (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int streamDmaKickCopy_Metropolis(
    void *ignored, void *source, unsigned int requestWord, int byteCount);     /* 0x4ccca0 */

/* streamScratchDmaCopyCircularSpan  372 bytes / 93 instructions
 * contract : (kickArg,src0,src0Size,src1,src1Size,word0,dst0Size,word1,dst1Size)
 *            -> adjusted destination total
 * confidence: high -- all nine lanes, capacity trimming, three partition cases, request offsets, and return are proven
 * matchable: NO -- mechanical retail classes: sq-lq-callee-saved-frame; evidence: `lq` and `sq` — YES for data movement, NO for the register frame
 * risks    : request words remain protocol-neutral; caller naming is inferred from pointer arithmetic
 *
 * ## NINE ARGUMENTS FORM TWO SOURCE SPANS AND TWO DESTINATION WINDOWS
 *
 * Ghidra's wide-register artifacts hide `$t0..$t3` and the first stack word. Retail first trims
 * destination capacity to source total, removing overflow from destination one before destination
 * zero. It then partitions the adjusted destination bytes across the source-zero boundary.
 *
 * Crossing either boundary produces three kick calls. Request word zero advances when destination
 * zero crosses into source one; request word one advances when destination one begins before that
 * source boundary. Equality follows the three-call paths and can issue a zero-length kick. The
 * returned value is adjusted `dst0Size+dst1Size`, not the sum of individual kick returns.
 */
int streamScratchDmaCopyCircularSpan_Metropolis(
    void *kickArg,
    unsigned char *src0, int src0Size,
    unsigned char *src1, int src1Size,
    unsigned int word0, int dst0Size,
    unsigned int word1, int dst1Size)
{
    int overflow;
    int src0Remainder;

    if (src0Size + src1Size < dst0Size + dst1Size) {
        overflow = dst0Size + dst1Size - (src0Size + src1Size);
        if (overflow < dst1Size) {
            dst1Size -= overflow;
        } else {
            dst0Size -= overflow - dst1Size;
            dst1Size = 0;
        }
    }

    src0Remainder = src0Size - dst0Size;
    if (dst0Size < src0Size) {
        if (dst1Size < src0Remainder) {
            streamDmaKickCopy_Metropolis(kickArg, src0, word0, dst0Size);
            streamDmaKickCopy_Metropolis(
                kickArg, src0 + dst0Size, word1, dst1Size);
        } else {
            streamDmaKickCopy_Metropolis(kickArg, src0, word0, dst0Size);
            streamDmaKickCopy_Metropolis(
                kickArg, src0 + dst0Size, word1, src0Remainder);
            streamDmaKickCopy_Metropolis(
                kickArg, src1, word1 + src0Size - dst0Size,
                dst1Size - src0Remainder);
        }
    } else {
        streamDmaKickCopy_Metropolis(kickArg, src0, word0, src0Size);
        streamDmaKickCopy_Metropolis(
            kickArg, src1, word0 + src0Size, dst0Size - src0Size);
        streamDmaKickCopy_Metropolis(
            kickArg, src1 + (dst0Size - src0Size), word1, dst1Size);
    }
    return dst0Size + dst1Size;
}
