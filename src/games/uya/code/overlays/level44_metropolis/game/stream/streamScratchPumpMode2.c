// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8

typedef struct {
    int state;
    int pad[12];
    int src, write, used, capacity;
    int reserved;
    int dst, size, copied, other, cursor;
} Scratch;

extern int func_194E90(void);
extern void streamScratchGetDmaWriteSpan_Metropolis(int *dst, int *size, int *wrapDst, int *wrapSize, Scratch *s, int read);
extern int streamScratchDmaCopyCircularSpan_Metropolis(int channel, int dst, int size, int wrapDst, int wrapSize,
              int src, int length, int wrapSrc, int wrapLength);

void streamScratchPumpMode2_Metropolis(Scratch *s)
{
    int dst, size, wrapDst, wrapSize;
    int read, available, src, length, wrapLength;
    int copied = 0;

    /* The dispatcher skips inactive buffers. State 1 primes the destination,
     * state 2 follows the DMA read position and state 3 stops the pump. */
    switch (s->state) {
    case 1:
        dst = s->dst + s->copied % s->size;
        size = s->size - s->copied;
        wrapSize = wrapDst = 0;
        break;
    case 2:
        read = (func_194E90() & 0xFFFFFF) - s->dst;
        streamScratchGetDmaWriteSpan_Metropolis(&dst, &size, &wrapDst, &wrapSize, s, read);
        break;
    case 3:
        return;
    }

    read = (s->write - s->used + s->capacity) % s->capacity;
    /* A partial 1 KiB block remains in the source ring. */
    available = s->used / 1024 * 1024;
    src = s->src + read;
    length = s->capacity - read;
    if (available < length)
        length = available;
    wrapLength = available - length;
    if (size + wrapSize >= 1024 && length + wrapLength >= 1024)
        copied = streamScratchDmaCopyCircularSpan_Metropolis((int)s, dst, size, wrapDst, wrapSize, src, length, s->src, wrapLength);
    s->cursor = (s->cursor + copied) % s->size;
    s->used -= copied;
    s->copied += copied;
}
