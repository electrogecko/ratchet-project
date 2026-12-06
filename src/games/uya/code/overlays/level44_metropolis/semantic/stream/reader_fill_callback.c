/* Reader fill callback and queued-span publication (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void streamReaderGetWriteSpans_Metropolis(
    void *reader, void **outPtr0, int *outSize0, void **outPtr1, int *outSize1);
extern int streamCopyWrappedSpans_Metropolis(
    void *span0, int size0, void *span1, int size1,
    void *span2, int size2, void *span3, int size3);                           /* 0x4cd7d0 */
extern int streamReaderQueueSpan_Metropolis(
    void *reader, long long word0, long long word1,
    int sourceAddress, int byteCount);                                        /* 0x4cec40 */
extern void streamCopyAssertMessageNoop_Metropolis(const char *message);      /* 0x4cc638 */
extern void streamReaderProduceBytes_Metropolis(void *reader, int bytes);     /* 0x4cebb8 */

extern unsigned char *g_streamReader_Metropolis;                              /* 0x24928c */
extern const char g_streamReaderQueueError_Metropolis[];                      /* 0x2458d0 */

/* streamReaderFillCallback  276 bytes / 69 instructions
 * contract : (ignored, callbackState, sourceBase) -> int, whether positive bytes copied
 * confidence: high -- three input lanes, hidden copy lanes, fifth queue argument, reloads, and return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callback-state fields remain protocol-neutral pending the callback framework ABI
 *
 * ## THE QUEUE BYTE COUNT IS A HIDDEN FIFTH ARGUMENT
 *
 * Before touching the reader singleton, retail derives source spans from callback words +8/+12,
 * `sourceBase`, and `sourceBase+0x50008`. It then obtains two global-reader write spans, converts
 * both pointers to uncached physical aliases, and passes all eight lanes to wrapped copy.
 *
 * Positive copy results queue callback 64-bit words +0x10/+0x18, the raw first write pointer, and
 * hidden `$t0=bytes`. Queue failure calls the assertion no-op with literal 0x2458d0. The global
 * reader is loaded again for production, so singleton replacement across copy/queue is observable.
 */
int streamReaderFillCallback_Metropolis(
    void *ignored, unsigned char *callbackState, unsigned char *sourceBase)
{
    void *write0;
    void *write1;
    int writeSize0;
    int writeSize1;
    int sourceOffset0 = *(int *)(callbackState + 8);
    int sourceTotal = *(int *)(callbackState + 12);
    int sourceSize0 = (int)sourceBase + *(int *)(sourceBase + 0x50008)
        - sourceOffset0;
    int sourceSize1;
    int bytes;
    int rawWrite0;

    (void)ignored;
    if (sourceTotal < sourceSize0)
        sourceSize0 = sourceTotal;
    sourceSize1 = sourceTotal - sourceSize0;

    streamReaderGetWriteSpans_Metropolis(
        g_streamReader_Metropolis,
        &write0, &writeSize0, &write1, &writeSize1);
    rawWrite0 = (int)write0;
    bytes = streamCopyWrappedSpans_Metropolis(
        (void *)(((unsigned int)write0 & 0x0FFFFFFFu) | 0x20000000u), writeSize0,
        (void *)(((unsigned int)write1 & 0x0FFFFFFFu) | 0x20000000u), writeSize1,
        (void *)sourceOffset0, sourceSize0, sourceBase, sourceSize1);

    if (bytes > 0 && !streamReaderQueueSpan_Metropolis(
            g_streamReader_Metropolis,
            *(long long *)(callbackState + 0x10),
            *(long long *)(callbackState + 0x18),
            rawWrite0, bytes)) {
        streamCopyAssertMessageNoop_Metropolis(
            g_streamReaderQueueError_Metropolis);
    }
    streamReaderProduceBytes_Metropolis(g_streamReader_Metropolis, bytes);
    return bytes > 0;
}
