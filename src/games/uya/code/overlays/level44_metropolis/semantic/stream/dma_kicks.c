/* Stream DMA request kick helpers (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct StreamDmaRequestWords {
    unsigned int word0;
    unsigned int word1;
    unsigned int word2;
    unsigned int word3;
} StreamDmaRequestWords;

extern void streamDmaPrepare_Metropolis(int selector);                       /* 0x1264e0 */
extern int streamDmaSubmit_Metropolis(StreamDmaRequestWords *request, int mode); /* 0x126620 */
extern int streamDmaPoll_Metropolis(int handle);                             /* 0x126600 */
extern void streamPlatformCommitTransfer_Metropolis(
    int byteCount, unsigned int destinationOffset);                          /* 0x194eb8 */

#define STREAM_SCRATCH_DMA_HANDLE 0x48

/* streamDmaKickCopy  124 bytes / 31 instructions
 * contract : (ignored, source, requestWord0, byteCount) -> byteCount if positive, else zero
 * confidence: high -- argument liveness, descriptor stores, retry loop, and return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the four request words stay neutral until the platform DMA ABI is typed globally
 *
 * ## THE FIRST ARGUMENT IS DEAD; THE FOURTH IS BOTH LENGTH AND RETURN
 *
 * `$a0` is never read. Positive `$a3` requests call prepare(0), build four stack words
 * `{a2,a1,a3,0}`, and retry submission mode one until it returns nonzero. There is no yield or
 * failure bound. Nonpositive `$a3` skips every side effect and returns zero; positive requests
 * return the original `$a3`, not the submission handle.
 */
int streamDmaKickCopy_Metropolis(
    void *ignored, void *source, unsigned int requestWord0, int byteCount)
{
    StreamDmaRequestWords request;

    (void)ignored;
    if (byteCount <= 0)
        return 0;

    streamDmaPrepare_Metropolis(0);
    request.word0 = requestWord0;
    request.word1 = (unsigned int)source;
    request.word2 = (unsigned int)byteCount;
    request.word3 = 0;
    while (streamDmaSubmit_Metropolis(&request, 1) == 0) {
        /* Retail spins until the platform accepts the request. */
    }
    return byteCount;
}

/* streamDmaKickAndFlush  156 bytes / 39 instructions
 * contract : (scratch, requestWord0, byteCount, destinationOffset) -> void
 * confidence: high -- descriptor, both retry loops, signed poll gate, and final range call are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : scratch +0x48 is only known as the request's second word in this path
 *
 * ## COMPLETION IS THE FIRST NEGATIVE POLL RESULT
 *
 * Retail builds `{requestWord0, scratch[+0x48], byteCount, 0}`, retries submission until it receives
 * a nonzero handle, then polls that handle while results are nonnegative. The first negative result
 * ends the wait and commits `{byteCount,destinationOffset}` through the platform helper. Mode-three
 * pumping proves those final lanes by passing literal byte count 0x100 and a channel-relative
 * destination offset; an earlier cache-range interpretation was wrong. Zero byte count is not
 * rejected here.
 */
void streamDmaKickAndFlush_Metropolis(
    unsigned char *scratch, void *requestWord0,
    int byteCount, unsigned int destinationOffset)
{
    StreamDmaRequestWords request;
    int handle;

    streamDmaPrepare_Metropolis(0);
    request.word0 = (unsigned int)requestWord0;
    request.word1 = *(unsigned int *)(scratch + STREAM_SCRATCH_DMA_HANDLE);
    request.word2 = (unsigned int)byteCount;
    request.word3 = 0;
    do {
        handle = streamDmaSubmit_Metropolis(&request, 1);
    } while (handle == 0);
    while (streamDmaPoll_Metropolis(handle) >= 0) {
        /* Retail spins until the platform reports a negative completion status. */
    }
    streamPlatformCommitTransfer_Metropolis(byteCount, destinationOffset);
}
