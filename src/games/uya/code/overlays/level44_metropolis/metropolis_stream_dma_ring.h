#ifndef UYA_METROPOLIS_STREAM_DMA_RING_H
#define UYA_METROPOLIS_STREAM_DMA_RING_H

typedef unsigned int u32;
typedef struct {
    long a, b;
    int off, len;
} Span;

typedef struct {
    u32 buf, tags;
    int numTags, start, used, write, ringSize;
    u32 dma1Addr, dma1Tag, dma1Count, dma1Control;
    u32 dma0Addr, dma0Count, dma0Control, ipuBits, ipuControl;
    int semaphore, active, reserved[2];
    Span *spans;
    int numSpans, activeSpans, headSpan;
} Ring;

extern int func_1262A0(int semaphore);
extern int func_126280(int semaphore);

#endif
