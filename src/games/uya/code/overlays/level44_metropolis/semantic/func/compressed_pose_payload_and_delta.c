/* Compressed-pose payload copying and four-block delta expansion
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char D_246548[0x14];
extern void memCopy_Metropolis(void *destination, const void *source, int size);
extern float func_0x001369d0(float value); /* external ceilf-like helper */
extern int bitstreamReadBits_Metropolis(
    const void *bitsPointer, int *bitOffset, int count);

/* compressedPoseCopyPayload_Metropolis  44 instructions
 * contract : copy the eight-byte pose header and ceil(bitCount/8) payload bytes,
 *            returning their combined byte count
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : bit count -1 returns zero without touching dst; the payload source
 *            begins at the intentionally unaligned packet offset +0x19
 *
 * ## COPIES ONE VARIABLE-LENGTH COMPRESSED POSE PAYLOAD
 */
int compressedPoseCopyPayload_Metropolis(
    const void *posePacketMemory, void *destinationMemory)
{
    const unsigned char *posePacket =
        (const unsigned char *)posePacketMemory;
    unsigned char *destination = (unsigned char *)destinationMemory;
    int bitCount = *(const int *)(posePacket + 0x1dc);
    int payloadBytes;

    if (bitCount == -1)
        return 0;

    memCopy_Metropolis(destination, posePacket + 8, 8);
    payloadBytes = (int)func_0x001369d0((float)bitCount * 0.125f);
    memCopy_Metropolis(destination + 8, posePacket + 0x19, payloadBytes);
    payloadBytes = (int)func_0x001369d0((float)bitCount * 0.125f);
    return payloadBytes + 8;
}

/* compressedPoseExpandDelta_Metropolis  190 instructions
 * contract : expand four delta-coded masks into default 0x14-byte pose blocks,
 *            preserve their four input headers, and relocate the trailing
 *            seventeen-byte payload behind the consumed bitstream
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a three-toggle sequence ending in zero rewinds to the sequence
 *            start and reinterprets it as four literal nibbles with three
 *            discarded separator bits
 *
 * ## EXPANDS FOUR MASK-DELTA POSE BLOCKS IN PLACE
 */
int compressedPoseExpandDelta_Metropolis(
    int changedBlockMask, void *posePacketMemory)
{
    unsigned char *posePacket = (unsigned char *)posePacketMemory;
    unsigned char saved[0x30];
    const unsigned char *bitstream;
    unsigned int previousMask = 0xffffu;
    int bitOffset = 0;
    int block;

    changedBlockMask &= 0xff;
    memCopy_Metropolis(saved, posePacket, 0x30);
    for (block = 0; block < 4; ++block) {
        memCopy_Metropolis(posePacket + block * 0x14, D_246548, 0x14);
        memCopy_Metropolis(
            posePacket + block * 0x14 + 6,
            saved + block * 2,
            2);
    }

    bitstream = saved + 8;
    for (block = 0; block < 4; ++block) {
        unsigned short currentMask;

        if (block != 0)
            previousMask = *(unsigned short *)(
                posePacket + (block - 1) * 0x14 + 2);
        currentMask = (unsigned short)previousMask;

        if (((unsigned int)changedBlockMask >> block & 1u) != 0) {
            int sequenceStart = bitOffset;
            int toggleCount;
            int continuation = 0;

            for (toggleCount = 0; toggleCount < 3; ++toggleCount) {
                int bitIndex = bitstreamReadBits_Metropolis(
                    bitstream, &bitOffset, 4);
                currentMask ^= (unsigned short)(1u << (bitIndex & 31));
                continuation = bitstreamReadBits_Metropolis(
                    bitstream, &bitOffset, 1);
                if (continuation != 0)
                    break;
            }

            if (toggleCount == 3 && continuation == 0) {
                currentMask = 0;
                bitOffset = sequenceStart;
                currentMask |= (unsigned short)(bitstreamReadBits_Metropolis(
                    bitstream, &bitOffset, 4) << 12);
                bitstreamReadBits_Metropolis(bitstream, &bitOffset, 1);
                currentMask |= (unsigned short)(bitstreamReadBits_Metropolis(
                    bitstream, &bitOffset, 4) << 8);
                bitstreamReadBits_Metropolis(bitstream, &bitOffset, 1);
                currentMask |= (unsigned short)(bitstreamReadBits_Metropolis(
                    bitstream, &bitOffset, 4) << 4);
                bitstreamReadBits_Metropolis(bitstream, &bitOffset, 1);
                currentMask |= (unsigned short)bitstreamReadBits_Metropolis(
                    bitstream, &bitOffset, 4);
            }
        }

        memCopy_Metropolis(
            posePacket + block * 0x14 + 2,
            &currentMask,
            2);
    }

    {
        int consumedBytes =
            (int)func_0x001369d0((float)bitOffset * 0.125f);
        memCopy_Metropolis(
            posePacket + 0x50,
            bitstream + consumedBytes,
            0x11);
        return consumedBytes + 8;
    }
}
