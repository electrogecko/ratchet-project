/* Stream-scratch mode-three deinterleave pump (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int streamScratchPlatformMode3Cursor_Metropolis(void);                /* 0x194ee8 */
extern void streamDmaKickAndFlush_Metropolis(
    unsigned char *scratch, void *requestWord0,
    int byteCount, unsigned int destinationOffset);                          /* 0x4ccd20 */
extern unsigned char g_streamMode3Staging_Metropolis[];                     /* 0x2e1ba0 */

#define SCRATCH_STATE              0x00
#define SCRATCH_CHANNEL_COUNT      0x18
#define SCRATCH_SAMPLE_SIZE        0x1C
#define SCRATCH_BUFFER             0x34
#define SCRATCH_READ_POSITION      0x38
#define SCRATCH_OCCUPIED_BYTES     0x3C
#define SCRATCH_READ_CAPACITY      0x40
#define SCRATCH_TOTAL_WRITTEN      0x50
#define SCRATCH_MODE3_DMA_OFFSET   0x60

/* streamScratchPumpMode3  608 bytes / 152 instructions
 * contract : (scratch) -> void; emits available 0x100-byte blocks for every channel
 * confidence: high -- state availability, strided deinterleave, marker mutations, DMA lanes, and loop accounting are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : channel/sample fields are named from access shape; invalid values retain retail hangs/odd accounting
 *
 * ## EACH CHANNEL IS DEINTERLEAVED INTO THE SAME 0X100-BYTE STAGING BUFFER
 *
 * State one requires at least 0x1000 occupied bytes and derives availability from
 * `0x1000-totalWritten`. State two uses `(platformCursor-dmaOffset)&0xfff`. State three and all
 * other states return. Each iteration additionally requires `channelCount*0x100` occupied bytes.
 *
 * For every channel retail starts at the circular read origin plus `channel*sampleSize`, copies
 * `sampleSize` bytes, then skips the other channels' samples until the copied count reaches 0x100.
 * There is no per-copy ring wrap. A sample size that does not divide 0x100 overshoots staging;
 * nonpositive sample size with positive channel count never advances and hangs.
 *
 * DMA offset zero patches staging bytes +1/+0x11 to 6/2; the final 0x100 block before wrap patches
 * +0xf1 to 3. Each channel submits `{staging,0x100,channel*0x1000+offset}`. One iteration advances
 * offset and lifetime total by 0x100 but consumes `channelCount*0x100` occupied bytes.
 */
void streamScratchPumpMode3_Metropolis(unsigned char *scratch)
{
    int state = *(int *)(scratch + SCRATCH_STATE);
    int available;

    if (state == 1) {
        if (*(int *)(scratch + SCRATCH_OCCUPIED_BYTES) < 0x1000)
            return;
        available = 0x1000 - *(int *)(scratch + SCRATCH_TOTAL_WRITTEN);
    } else if (state == 2) {
        available =
            (streamScratchPlatformMode3Cursor_Metropolis() -
             *(int *)(scratch + SCRATCH_MODE3_DMA_OFFSET)) & 0xFFF;
    } else {
        return;
    }

    while (available >= 0x100) {
        int gateChannelCount = *(int *)(scratch + SCRATCH_CHANNEL_COUNT);
        int gateRequired = gateChannelCount * 0x100;
        int channel;

        if (*(int *)(scratch + SCRATCH_OCCUPIED_BYTES) < gateRequired)
            return;
        available -= 0x100;

        for (channel = 0;
             channel < *(int *)(scratch + SCRATCH_CHANNEL_COUNT);
             ++channel) {
            int capacity = *(int *)(scratch + SCRATCH_READ_CAPACITY);
            int sampleSize = *(int *)(scratch + SCRATCH_SAMPLE_SIZE);
            int occupied = *(int *)(scratch + SCRATCH_OCCUPIED_BYTES);
            int origin =
                (*(int *)(scratch + SCRATCH_READ_POSITION) - occupied + capacity) %
                capacity;
            unsigned char *source =
                *(unsigned char **)(scratch + SCRATCH_BUFFER) + origin +
                channel * sampleSize;
            unsigned char *destination = g_streamMode3Staging_Metropolis;
            int copied = 0;

            do {
                int j = 0;
                while (j < *(int *)(scratch + SCRATCH_SAMPLE_SIZE)) {
                    *destination++ = *source++;
                    ++copied;
                    ++j;
                }
                source += *(int *)(scratch + SCRATCH_SAMPLE_SIZE) *
                          (*(int *)(scratch + SCRATCH_CHANNEL_COUNT) - 1);
            } while (copied < 0x100);

            if (*(int *)(scratch + SCRATCH_MODE3_DMA_OFFSET) + 0x100 == 0x1000)
                g_streamMode3Staging_Metropolis[0xF1] = 3;
            if (*(int *)(scratch + SCRATCH_MODE3_DMA_OFFSET) == 0) {
                g_streamMode3Staging_Metropolis[1] = 6;
                g_streamMode3Staging_Metropolis[0x11] = 2;
            }
            streamDmaKickAndFlush_Metropolis(
                scratch, g_streamMode3Staging_Metropolis, 0x100,
                channel * 0x1000 +
                    *(int *)(scratch + SCRATCH_MODE3_DMA_OFFSET));
        }

        {
            int oldOffset = *(int *)(scratch + SCRATCH_MODE3_DMA_OFFSET);
            int advanced = oldOffset + 0x100;
            int moduloInput = advanced;
            if (moduloInput < 0)
                moduloInput += 0xFFF;
            *(int *)(scratch + SCRATCH_MODE3_DMA_OFFSET) =
                advanced - ((moduloInput >> 12) << 12);
        }
        *(int *)(scratch + SCRATCH_TOTAL_WRITTEN) += 0x100;
        *(int *)(scratch + SCRATCH_OCCUPIED_BYTES) -=
            *(int *)(scratch + SCRATCH_CHANNEL_COUNT) * 0x100;
    }
}
