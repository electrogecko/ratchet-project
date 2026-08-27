/* Paired wrapped-span copy implementations (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void streamCopyBytes_Metropolis(void *destination, const void *source, int bytes); /* 0x11d380 */

/* streamCopyWrappedSpans  304 bytes / 76 instructions
 * contract : (dst0,dst0Size,dst1,dst1Size,src0,src0Size,src1,src1Size) -> copied source bytes or zero
 * confidence: high -- all eight lanes, signed gates, copy partitions, strict comparisons, and return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : caller invariants are expected to keep sizes nonnegative; retail performs no such checks
 *
 * ## EQUALITY TAKES THE THREE-COPY PATH AND ISSUES A ZERO-LENGTH COPY
 *
 * Source total exceeding destination total returns zero without copying. Otherwise the function
 * partitions at the destination-zero boundary. The tests are strict: `src0Size == dst0Size`
 * selects the branch that copies dst0 fully, then calls the copy helper for zero bytes into dst1,
 * then copies src1. Likewise `src1Size == dst0Size-src0Size` selects the wrapped three-copy path
 * with a zero-length final call. These redundant calls are retail artifacts.
 */
int streamCopyWrappedSpans_Metropolis(
    void *dst0, int dst0Size, void *dst1, int dst1Size,
    const void *src0, int src0Size, const void *src1, int src1Size)
{
    int dst0Remainder;

    if (src0Size + src1Size > dst0Size + dst1Size)
        return 0;

    dst0Remainder = dst0Size - src0Size;
    if (src0Size < dst0Size) {
        if (src1Size < dst0Remainder) {
            streamCopyBytes_Metropolis(dst0, src0, src0Size);
            streamCopyBytes_Metropolis(
                (unsigned char *)dst0 + src0Size, src1, src1Size);
        } else {
            streamCopyBytes_Metropolis(dst0, src0, src0Size);
            streamCopyBytes_Metropolis(
                (unsigned char *)dst0 + src0Size, src1, dst0Remainder);
            streamCopyBytes_Metropolis(
                dst1, (const unsigned char *)src1 + dst0Remainder,
                src1Size - dst0Remainder);
        }
    } else {
        streamCopyBytes_Metropolis(dst0, src0, dst0Size);
        streamCopyBytes_Metropolis(
            dst1, (const unsigned char *)src0 + dst0Size,
            src0Size - dst0Size);
        streamCopyBytes_Metropolis(
            (unsigned char *)dst1 + (src0Size - dst0Size),
            src1, src1Size);
    }
    return src0Size + src1Size;
}

/* streamCopyWrappedSpansAlt  304 bytes / 76 instructions
 * contract : (dst0,dst0Size,dst1,dst1Size,src0,src0Size,src1,src1Size) -> copied source bytes or zero
 * confidence: high -- instruction-for-instruction structure matches the first implementation
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : semantic purpose of the duplicate entry point is not visible in either body
 *
 * ## RETAIL DUPLICATES THE COMPLETE IMPLEMENTATION
 *
 * This is not a wrapper or alias: retail emits the same 76-instruction decision tree and copy-call
 * sequence again at 0x4cf0c0. It is written out separately so later byte matching preserves that
 * duplication rather than merging the functions.
 */
int streamCopyWrappedSpansAlt_Metropolis(
    void *dst0, int dst0Size, void *dst1, int dst1Size,
    const void *src0, int src0Size, const void *src1, int src1Size)
{
    int dst0Remainder;

    if (src0Size + src1Size > dst0Size + dst1Size)
        return 0;

    dst0Remainder = dst0Size - src0Size;
    if (src0Size < dst0Size) {
        if (src1Size < dst0Remainder) {
            streamCopyBytes_Metropolis(dst0, src0, src0Size);
            streamCopyBytes_Metropolis(
                (unsigned char *)dst0 + src0Size, src1, src1Size);
        } else {
            streamCopyBytes_Metropolis(dst0, src0, src0Size);
            streamCopyBytes_Metropolis(
                (unsigned char *)dst0 + src0Size, src1, dst0Remainder);
            streamCopyBytes_Metropolis(
                dst1, (const unsigned char *)src1 + dst0Remainder,
                src1Size - dst0Remainder);
        }
    } else {
        streamCopyBytes_Metropolis(dst0, src0, dst0Size);
        streamCopyBytes_Metropolis(
            dst1, (const unsigned char *)src0 + dst0Size,
            src0Size - dst0Size);
        streamCopyBytes_Metropolis(
            (unsigned char *)dst1 + (src0Size - dst0Size),
            src1, src1Size);
    }
    return src0Size + src1Size;
}
