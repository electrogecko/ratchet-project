/* Paired MSB-first bitstream writer/reader
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <stdint.h>

static int bitstreamByteIndex(int bitOffset)
{
    int adjusted = (int)((unsigned int)bitOffset + 7u);
    return (bitOffset >= 0 ? bitOffset : adjusted) >> 3;
}

static unsigned int bitstreamLowMask(unsigned int bitCount)
{
    return (0xFFu >> ((8u - bitCount) & 31u)) & 0xFFu;
}

static unsigned int bitstreamArithmeticRight(int value, unsigned int shift)
{
    return (unsigned int)(value >> (shift & 31u));
}

/* bitstreamWriteBits_Metropolis  75 instructions
 * contract : write count&0xff low-order value bits MSB-first at *bitOffset,
 *            preserving unrelated destination bits and advancing the cursor by
 *            each consumed fragment
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : buffer capacity and cursor are trusted; signed right shift must be
 *            arithmetic as on EE; counts >32 reuse value bits via shift&31
 *
 * ## BYTE INDEX USES TRUNCATION TOWARD ZERO FOR NEGATIVE BIT OFFSETS
 *
 * Retail computes `(offset<0 ? offset+7 : offset)>>3`, then derives the in-byte
 * remainder from the original offset. This is not floor division for negatives.
 *
 * ## ZERO WIDTH STILL READS AND REWRITES ONE BYTE
 *
 * count is first masked to eight bits. A zero fragment builds mask zero, advances
 * by zero, and stores the original byte back before returning.
 */
void bitstreamWriteBits_Metropolis(
    void *bitsPointer, int value, int *bitOffset, int count)
{
    unsigned char *bits = (unsigned char *)bitsPointer;
    int originalOffset = *bitOffset;
    int byteIndex = bitstreamByteIndex(originalOffset);
    int bitInByte = originalOffset - byteIndex * 8;
    unsigned char *cursor = bits + byteIndex;
    unsigned int remaining = (unsigned int)count & 0xFFu;
    int available = 8 - bitInByte;
    unsigned int take;
    unsigned int destinationShift;

    if (available < (int)remaining) {
        take = (unsigned int)available & 0xFFu;
        destinationShift = 0;
    } else {
        take = remaining;
        destinationShift =
            (8u - (remaining + (unsigned int)bitInByte)) & 0xFFu;
    }

    *bitOffset = (int)((unsigned int)*bitOffset + take);
    remaining -= take;
    {
        unsigned int mask = bitstreamLowMask(take);
        unsigned int shift = destinationShift & 31u;
        unsigned int positionedMask = mask << shift;
        unsigned int selected =
            mask & bitstreamArithmeticRight(value, remaining);

        *cursor = (unsigned char)(
            ((unsigned int)*cursor & ~positionedMask) |
            (selected << shift));
    }

    remaining &= 0xFFu;
    while (remaining != 0) {
        unsigned int mask;
        unsigned int shift;
        unsigned int positionedMask;
        unsigned int selected;

        ++cursor;
        if (remaining < 9u) {
            destinationShift = (8u - remaining) & 0xFFu;
            take = remaining;
        } else {
            destinationShift = 0;
            take = 8;
        }
        remaining -= take;
        *bitOffset = (int)((unsigned int)*bitOffset + take);
        mask = bitstreamLowMask(take);
        shift = destinationShift & 31u;
        positionedMask = mask << shift;
        selected = mask & bitstreamArithmeticRight(value, remaining);
        *cursor = (unsigned char)(
            ((unsigned int)*cursor & ~positionedMask) |
            (selected << shift));
        remaining &= 0xFFu;
    }
}

/* bitstreamReadBits_Metropolis  66 instructions
 * contract : read count&0xff bits MSB-first from *bitOffset, concatenate each
 *            fragment into the low return word, and advance the cursor identically
 *            to the writer
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : same trusted capacity/cursor and shift&31 behavior as writer; requests
 *            wider than 32 bits overlap previously assembled result positions
 *
 * ## ZERO WIDTH READS THE CURRENT BYTE THROUGH A ZERO MASK AND RETURNS ZERO
 */
int bitstreamReadBits_Metropolis(
    const void *bitsPointer, int *bitOffset, int count)
{
    const unsigned char *bits = (const unsigned char *)bitsPointer;
    int originalOffset = *bitOffset;
    int byteIndex = bitstreamByteIndex(originalOffset);
    int bitInByte = originalOffset - byteIndex * 8;
    const unsigned char *cursor = bits + byteIndex;
    unsigned int remaining = (unsigned int)count & 0xFFu;
    int available = 8 - bitInByte;
    unsigned int take;
    unsigned int sourceShift;
    unsigned int result;

    if (available < (int)remaining) {
        take = (unsigned int)available & 0xFFu;
        sourceShift = 0;
    } else {
        take = remaining;
        sourceShift =
            (8u - (remaining + (unsigned int)bitInByte)) & 0xFFu;
    }

    *bitOffset = (int)((unsigned int)*bitOffset + take);
    remaining -= take;
    {
        unsigned int shift = sourceShift & 31u;
        unsigned int mask = bitstreamLowMask(take) << shift;
        unsigned int fragment =
            ((unsigned int)*cursor & mask) >> shift;

        result = fragment << (remaining & 31u);
    }

    remaining &= 0xFFu;
    while (remaining != 0) {
        unsigned int shift;
        unsigned int mask;
        unsigned int fragment;

        ++cursor;
        if (remaining < 9u) {
            sourceShift = (8u - remaining) & 0xFFu;
            take = remaining;
        } else {
            sourceShift = 0;
            take = 8;
        }
        remaining -= take;
        *bitOffset = (int)((unsigned int)*bitOffset + take);
        shift = sourceShift & 31u;
        mask = bitstreamLowMask(take) << shift;
        fragment = ((unsigned int)*cursor & mask) >> shift;
        result |= fragment << (remaining & 31u);
        remaining &= 0xFFu;
    }
    return (int)result;
}
