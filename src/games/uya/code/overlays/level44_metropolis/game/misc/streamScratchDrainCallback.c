/* shelf-compile-profile: g8_opt_stack_ps2eeas */

/* Stream reader flush and scratch drain callbacks (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void streamReaderGetWriteSpans_Metropolis(
    void *reader, void **outPtr0, int *outSize0, void **outPtr1, int *outSize1);

extern int streamCopyWrappedSpansAlt_Metropolis(
    void *span0, int size0, void *span1, int size1,
    void *span2, int size2, void *span3, int size3);
                           /* 0x4cf0c0 */
extern int streamCopyWrappedSpans_Metropolis(
    void *span0, int size0, void *span1, int size1,
    void *span2, int size2, void *span3, int size3);
                           /* 0x4cd7d0 */
extern void streamReaderProduceBytes_Metropolis(void *reader, int bytes);
      /* 0x4cebb8 */
extern void streamDmaRingAlignProducedToSector_Metropolis(void *ring);
         /* 0x4ce648 */
extern void streamScratchGetReadableSpan_Metropolis(
    void *scratch, void **outPtr0, int *outSize0, void **outPtr1, int *outSize1);

extern void streamScratchConsumeReadableSpan_Metropolis(void *scratch, int bytes);


extern unsigned int g_streamFlushMarker_Metropolis;
                           /* 0x245938 */
extern unsigned char *g_streamReader_Metropolis;
                              /* 0x24928c */
extern unsigned char *g_streamScratch_Metropolis;


/* streamScratchDrainCallback  208 bytes / 52 instructions
 * contract : (ignored, callbackState, spanBase) -> int, whether wrapped copy moved positive bytes
 * confidence: high -- all three input lanes, four derived hidden lanes, singleton reloads, and return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callback-state +8/+12 and span-base +0x50008 meanings remain intentionally neutral
 *
 * ## FOUR COPY ARGUMENTS ARE DERIVED BEFORE THE SCRATCH SINGLETON IS LOADED
 *
 * Retail derives a pair from callback words +8/+12, the third argument, and its word +0x50008,
 * then loads the scratch singleton and obtains four more span values. All eight feed the wrapped
 * copy. It reloads the singleton afterward before consuming the returned byte count, so a global
 * replacement across the copy affects the consumer. The return is strictly `bytes > 0`.
 */
int streamScratchDrainCallback_Metropolis(
    void *ignored, unsigned char *callbackState, unsigned char *spanBase)
{
    void *span0;
    void *span1;
    int size0;
    int size1;
    int word8 = *(int *)(callbackState + 8) + 4;
    int limit = *(int *)(callbackState + 12) - 4;
    int marker = *(int *)(spanBase + 0x50008);
    int splitPoint = (int)spanBase + marker;
    int derivedSize0;
    int derivedSize1;
    int bytes;

    (void)ignored;
    if ((unsigned int)word8 >= (unsigned int)splitPoint)
        word8 -= marker;
    derivedSize0 = splitPoint - word8;
    if (limit < derivedSize0)
        derivedSize0 = limit;
    derivedSize1 = limit - derivedSize0;

    streamScratchGetReadableSpan_Metropolis(
        g_streamScratch_Metropolis, &span0, &size0, &span1, &size1);
    bytes = streamCopyWrappedSpans_Metropolis(
        span0, size0, span1, size1,
        (void *)word8, derivedSize0, spanBase, derivedSize1);
    streamScratchConsumeReadableSpan_Metropolis(
        g_streamScratch_Metropolis, bytes);
    return bytes > 0;
}