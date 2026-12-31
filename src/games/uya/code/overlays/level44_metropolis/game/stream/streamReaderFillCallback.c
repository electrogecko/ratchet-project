typedef unsigned char u8;
typedef struct {
    int pad[2];
    u8 *data;
    int length;
    long pts, dts;
} Packet;

extern void *D_0024928C;
extern char D_002458D0[];
extern void streamReaderGetWriteSpans_Metropolis(void *reader, int *dst, int *size, int *wrapDst, int *wrapSize);
extern int streamCopyWrappedSpans_Metropolis(u8 *dst, int size, u8 *wrapDst, int wrapSize, u8 *src, int len, u8 *wrapSrc, int wrapLen);
extern int streamReaderQueueSpan_Metropolis(void *reader, long pts, long dts, int dst, int len);
extern void streamCopyAssertMessageNoop_Metropolis(void *message);
extern void streamReaderProduceBytes_Metropolis(void *reader, int len);

int streamReaderFillCallback_Metropolis(void *context, Packet *packet, u8 *ring)
{
    int dst, size, wrapDst, wrapSize;
    u8 *src = packet->data;
    int length = packet->length;
    int first = ring + *(int *)(ring + 0x50008) - src;
    int copied;
    int remaining;

    if (length < first)
        first = length;
    /* The source packet may straddle the end of the input ring. */
    remaining = length - first;
    streamReaderGetWriteSpans_Metropolis(D_0024928C, &dst, &size, &wrapDst, &wrapSize);
    copied = streamCopyWrappedSpans_Metropolis((u8 *)((dst & 0x0FFFFFFF) | 0x20000000), size,
                (u8 *)((wrapDst & 0x0FFFFFFF) | 0x20000000), wrapSize,
                src, first, ring, remaining);
    if (copied > 0) {
        if (!streamReaderQueueSpan_Metropolis(D_0024928C, packet->pts, packet->dts, dst, copied))
            streamCopyAssertMessageNoop_Metropolis(D_002458D0);
    }
    streamReaderProduceBytes_Metropolis(D_0024928C, copied);
    return copied > 0;
}
