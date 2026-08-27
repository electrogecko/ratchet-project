/* Main stream-copy producer/drain loop (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int streamReaderGetState_Metropolis(void *reader);                    /* 0x4cec28 */
extern int streamReaderFlushAvailable_Metropolis(void *reader);              /* 0x4ceca8 */
extern int streamReaderIsFinished_Metropolis(void *reader);                  /* 0x4ced78 */
extern void streamReaderRequestAbort_Metropolis(void *reader);               /* 0x4cec18 */
extern int streamReaderFeedSpan_Metropolis(
    void *reader, void *source, int size, void *ring, int ringWord);          /* 0x1470f0 */
extern int streamRingGetFreeSpan_Metropolis(void *ring, void **outPointer);   /* 0x4cd920 */
extern void streamRingProduce_Metropolis(void *ring, int bytes);             /* 0x4cd950 */
extern int streamRingGetUsedSpan_Metropolis(void *ring, void **outPointer);  /* 0x4cd990 */
extern void streamRingConsume_Metropolis(void *ring, int bytes);             /* 0x4cd9d0 */
extern int streamDiscReadPumpAsync_Metropolis(
    void *state, void *destination, int maximumBytes);                       /* 0x4cda38 */
extern int streamDecodeWorkQueueIsFull_Metropolis(void *queue);              /* 0x4cf260 */
extern int streamScratchReadyWrapper_Metropolis(void);                       /* 0x4cc3a0 */
extern void streamCopyEnableCallbacks_Metropolis(int waitMode);              /* 0x4cd588 */
extern void streamCopyDisableCallbacks_Metropolis(void);                     /* 0x4cd5d8 */
extern void streamScratchStartDma_Metropolis(void *scratch);                 /* 0x4cc728 */
extern void streamScratchReset_Metropolis(void *scratch);                    /* 0x4cc7c8 */
extern int streamScratchPump_Metropolis(void);                               /* 0x4cc640 */
extern void streamCopyYieldThread_Metropolis(void);                          /* 0x4cc380 */
extern void padUpdateAllControllers_Metropolis(void);                        /* 0x488d38 */

extern void *g_streamDecodeWorkQueue_Metropolis;                             /* 0x249260 */
extern unsigned char *g_streamReader_Metropolis;                             /* 0x24928c */
extern void *g_streamScratch_Metropolis;                                     /* 0x249290 */
extern volatile int g_streamCompletedUploadCount_Metropolis;                /* 0x2492a4 */
extern volatile unsigned int g_streamCopyInputMode_Metropolis;              /* 0x2405e8 */
extern volatile unsigned char *g_streamControllerState_Metropolis;          /* 0x2412e4 */

#define CONTROLLER_STATUS  0x1A0
#define CONTROLLER_BUTTONS 0x1A4
#define STREAM_RING_READER_WORD 0x50008

/* streamCopyPumpLoop  808 bytes / 202 instructions
 * contract : (reader,ring,discState) -> one if user abort was requested, else zero
 * confidence: high -- controller latch, four DMA-start gates, both producer stages, callback gate, and drain loops are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : input-mode/controller field meanings are inferred; helper return counts are trusted exactly as retail trusts them
 *
 * ## DMA START IS CHECKED FOUR TIMES PER ITERATION
 *
 * Retail starts scratch DMA once completed-upload count exceeds nine. The identical gate appears
 * after controller processing, after an optional abort request, after yielding between producer
 * stages, and after scratch pumping. The started flag is set before the call each time. These are
 * observable reload points and are not collapsed here.
 *
 * Two remaining-byte counters begin from disc state +0. The disc side reads only when the free ring
 * span exceeds 0xffff and requests exactly 0x10000; the reader side forwards any positive used span
 * through a five-argument helper whose hidden `$t0` is ring +0x50008. Returned counts are subtracted
 * and applied to ring bookkeeping without validation, including negative or oversized values.
 *
 * Callback enabling requires the decode queue to be full and scratch to report ready. Contrary to
 * Ghidra's conflated temporary, it does not require remaining bytes below five; that comparison
 * selects the drain path on the next loop test. Drain first pumps until flush succeeds, then pumps
 * until reader finished or state three, disables callbacks, resets scratch, and returns abort state.
 */
int streamCopyPumpLoop_Metropolis(
    unsigned char *streamReader, unsigned char *ring, unsigned char *discReadState)
{
    int dmaStarted = 0;
    int controllerLatch = 0;
    int callbacksEnabled = 0;
    int abortRequested = 0;
    int discRemaining = *(int *)(discReadState + 0);
    int readerRemaining = discRemaining;

    g_streamCompletedUploadCount_Metropolis = 0;
    for (;;) {
        int readerState;

        if (readerRemaining < 5 ||
            (readerState = streamReaderGetState_Metropolis(streamReader)) == 3) {
            while (!streamReaderFlushAvailable_Metropolis(streamReader)) {
                streamScratchPump_Metropolis();
                streamCopyYieldThread_Metropolis();
            }
            while (!streamReaderIsFinished_Metropolis(streamReader) &&
                   streamReaderGetState_Metropolis(streamReader) != 3) {
                streamScratchPump_Metropolis();
                streamCopyYieldThread_Metropolis();
            }
            streamCopyDisableCallbacks_Metropolis();
            streamScratchReset_Metropolis(g_streamScratch_Metropolis);
            return abortRequested;
        }

        {
            int abortPressed = 0;
            int controllerStatus;
            unsigned int buttons;
            unsigned int inputMode;

            padUpdateAllControllers_Metropolis();
            controllerStatus =
                *(volatile int *)(g_streamControllerState_Metropolis +
                                  CONTROLLER_STATUS);
            if (controllerStatus == 0 && dmaStarted && callbacksEnabled)
                controllerLatch = 1;

            inputMode = g_streamCopyInputMode_Metropolis;
            if (controllerLatch && (inputMode & 0x80u) == 0 &&
                (inputMode & 0xFFFFFF3Fu) != 2u) {
                buttons =
                    *(volatile unsigned int *)(g_streamControllerState_Metropolis +
                                               CONTROLLER_BUTTONS);
                if ((inputMode & 0xFFFFFF3Fu) == 0 &&
                    controllerStatus != 0 && buttons == 0) {
                    abortPressed = 1;
                } else if ((buttons & 0x800u) != 0) {
                    abortPressed = 1;
                }
            }

            if (!dmaStarted && g_streamCompletedUploadCount_Metropolis >= 10) {
                dmaStarted = 1;
                streamScratchStartDma_Metropolis(g_streamScratch_Metropolis);
            }

            if (abortPressed && !abortRequested) {
                abortRequested = 1;
                streamReaderRequestAbort_Metropolis(g_streamReader_Metropolis);
            }

            if (!dmaStarted && g_streamCompletedUploadCount_Metropolis >= 10) {
                dmaStarted = 1;
                streamScratchStartDma_Metropolis(g_streamScratch_Metropolis);
            }
        }

        {
            void *freePointer;
            int freeBytes = streamRingGetFreeSpan_Metropolis(ring, &freePointer);

            if (discRemaining > 0 && freeBytes > 0xFFFF) {
                int bytes = streamDiscReadPumpAsync_Metropolis(
                    discReadState, freePointer, 0x10000);
                discRemaining -= bytes;
                streamRingProduce_Metropolis(ring, bytes);
            }
        }

        streamCopyYieldThread_Metropolis();
        if (!dmaStarted && g_streamCompletedUploadCount_Metropolis >= 10) {
            dmaStarted = 1;
            streamScratchStartDma_Metropolis(g_streamScratch_Metropolis);
        }

        {
            void *usedPointer;
            int usedBytes = streamRingGetUsedSpan_Metropolis(ring, &usedPointer);

            if (usedBytes > 0) {
                int consumed = streamReaderFeedSpan_Metropolis(
                    streamReader, usedPointer, usedBytes, ring,
                    *(int *)(ring + STREAM_RING_READER_WORD));
                readerRemaining -= consumed;
                streamRingConsume_Metropolis(ring, consumed);
            }
        }

        streamScratchPump_Metropolis();
        if (!dmaStarted && g_streamCompletedUploadCount_Metropolis >= 10) {
            dmaStarted = 1;
            streamScratchStartDma_Metropolis(g_streamScratch_Metropolis);
        }

        if (!callbacksEnabled &&
            streamDecodeWorkQueueIsFull_Metropolis(
                g_streamDecodeWorkQueue_Metropolis) &&
            streamScratchReadyWrapper_Metropolis()) {
            callbacksEnabled = 1;
            streamCopyEnableCallbacks_Metropolis(1);
        }
    }
}
