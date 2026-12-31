// shelf-compile-profile: g8_quadframe_eeas_loop6_g0

extern int streamDmaKickCopy_Metropolis(int channel, int dst, int src, int length);

int streamScratchDmaCopyCircularSpan_Metropolis(
    int channel, int dst, int capacity, int wrapDst, int wrapCapacity,
    int src, int length, int wrapSrc, int wrapLength)
{
    int total = capacity + wrapCapacity;
    int requested = length + wrapLength;
    int excess;
    int left;

    /* Clip the wrapped source first so neither destination span overflows. */
    if (total < requested) {
        excess = requested - total;
        if (excess >= wrapLength) {
            length -= excess - wrapLength;
            wrapLength = 0;
        } else {
            wrapLength -= excess;
        }
    }

    if (length >= capacity) {
        streamDmaKickCopy_Metropolis(channel, dst, src, capacity);
        streamDmaKickCopy_Metropolis(channel, wrapDst, src + capacity, length - capacity);
        streamDmaKickCopy_Metropolis(channel, wrapDst + length - capacity, wrapSrc, wrapLength);
    } else {
        left = capacity - length;
        if (wrapLength >= left) {
            streamDmaKickCopy_Metropolis(channel, dst, src, length);
            streamDmaKickCopy_Metropolis(channel, dst + length, wrapSrc, left);
            streamDmaKickCopy_Metropolis(channel, wrapDst, wrapSrc + capacity - length, wrapLength - left);
        } else {
            streamDmaKickCopy_Metropolis(channel, dst, src, length);
            streamDmaKickCopy_Metropolis(channel, dst + length, wrapSrc, wrapLength);
        }
    }
    return length + wrapLength;
}
