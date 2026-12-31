extern int *D_002412E4;
extern int D_002405E8;
extern volatile int D_002492A4;
extern void *D_00249290, *D_0024928C, *D_00249260;
extern void padUpdateAllControllers_Metropolis(void);
extern void streamScratchStartDma_Metropolis(void *);
extern void streamReaderRequestAbort_Metropolis(void *);
extern int streamRingGetFreeSpan_Metropolis(void *, void **);
extern int streamDiscReadPumpAsync_Metropolis(int *, void *, int);
extern void streamRingProduce_Metropolis(void *, int);
extern void streamCopyYieldThread_Metropolis(void);
extern int streamRingGetUsedSpan_Metropolis(void *, void **);
extern int func_1470F0(void *, void *, int, void *, int);
extern void streamRingConsume_Metropolis(void *, int);
extern void streamScratchPump_Metropolis(void);
extern int streamDecodeWorkQueueIsFull_Metropolis(void *);
extern int streamScratchReadyWrapper_Metropolis(void);
extern void streamCopyEnableCallbacks_Metropolis(int);
extern int streamReaderGetState_Metropolis(void *);
extern int streamReaderFlushAvailable_Metropolis(void *);
extern int streamReaderIsFinished_Metropolis(void *);
extern void streamCopyDisableCallbacks_Metropolis(void);
extern void streamScratchReset_Metropolis(void *);

int streamCopyPumpLoop_Metropolis(void *reader, unsigned char *ring, int *source)
{
    void *dst;
    void *src;
    int dmaStarted = 0;
    int abortAllowed = 0;
    int callbacksEnabled = 0;
    int remaining = *source;
    int pending = remaining;
    int aborted = 0;
    int *tail = (int *)(ring + 0x50000);

    /* The vertical blank callback advances the counter between polls. */
    D_002492A4 = 0;
    while (remaining >= 5 && streamReaderGetState_Metropolis(reader) != 3) {
        int stop = 0;
        int free, used, bytes;

        padUpdateAllControllers_Metropolis();
        if (!D_002412E4[104] && dmaStarted && callbacksEnabled)
            abortAllowed = 1;
        if (abortAllowed && !(D_002405E8 & 0x80) && (D_002405E8 & ~0xc0) != 2) {
            if (!(D_002405E8 & ~0xc0) && D_002412E4[104] && !D_002412E4[105])
                stop = 1;
            else if (D_002412E4[105] & 0x800)
                stop = 1;
        }
        if (!dmaStarted && D_002492A4 >= 10) {
            dmaStarted = 1;
            streamScratchStartDma_Metropolis(D_00249290);
        }
        if (stop && !aborted) {
            aborted = 1;
            streamReaderRequestAbort_Metropolis(D_0024928C);
        }
        if (!dmaStarted && D_002492A4 >= 10) {
            dmaStarted = 1;
            streamScratchStartDma_Metropolis(D_00249290);
        }

        /* Issue only full 64 KiB disc requests into contiguous free space. */
        free = streamRingGetFreeSpan_Metropolis(ring, &dst);
        if (pending > 0 && free >= 65536) {
            bytes = streamDiscReadPumpAsync_Metropolis(source, dst, 65536);
            pending -= bytes;
            streamRingProduce_Metropolis(ring, bytes);
        }
        streamCopyYieldThread_Metropolis();
        if (!dmaStarted && D_002492A4 >= 10) {
            dmaStarted = 1;
            streamScratchStartDma_Metropolis(D_00249290);
        }
        used = streamRingGetUsedSpan_Metropolis(ring, &src);
        if (used > 0) {
            bytes = func_1470F0(reader, src, used, ring, tail[2]);
            remaining -= bytes;
            streamRingConsume_Metropolis(ring, bytes);
        }
        streamScratchPump_Metropolis();
        if (!dmaStarted && D_002492A4 >= 10) {
            dmaStarted = 1;
            streamScratchStartDma_Metropolis(D_00249290);
        }
        if (!callbacksEnabled && streamDecodeWorkQueueIsFull_Metropolis(D_00249260) && streamScratchReadyWrapper_Metropolis()) {
            streamCopyEnableCallbacks_Metropolis(1);
            callbacksEnabled = 1;
        }
    }

    /* Keep pumping scratch transfers while the reader drains. */
    while (!streamReaderFlushAvailable_Metropolis(reader)) {
        streamScratchPump_Metropolis();
        streamCopyYieldThread_Metropolis();
    }
    while (!streamReaderIsFinished_Metropolis(reader) && streamReaderGetState_Metropolis(reader) != 3) {
        streamScratchPump_Metropolis();
        streamCopyYieldThread_Metropolis();
    }
    streamCopyDisableCallbacks_Metropolis();
    streamScratchReset_Metropolis(D_00249290);
    return aborted;
}
