/* Stream-scratch DMA start adapter (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void streamScratchPlatformStartDma_Metropolis(
    int handle, int alignedSize, int sourceOrOffset, int modeWord);            /* 0x194e58 */

#define SCRATCH_STATE       0x00
#define SCRATCH_MODE        0x04
#define SCRATCH_MODE_WORD   0x14
#define SCRATCH_HANDLE      0x48
#define SCRATCH_SIZE        0x4C
#define SCRATCH_OFFSET      0x5C

/* streamScratchStartDma  160 bytes / 40 instructions
 * contract : (scratch) -> void
 * confidence: high -- signed alignment, mode split, four arguments, and final state store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : +0x14 meaning is mode-three-specific and remains neutral
 *
 * ## SIZE IS TRUNCATED TO 0X400, NOT ROUNDED UP
 *
 * Nonnegative sizes are shifted right then left by ten directly. Negative sizes first add 0x3ff,
 * reproducing signed division's truncation toward zero before the arithmetic shift. Mode three
 * forwards `{handle,alignedSize,offset,word+0x14}`. Every other mode forwards
 * `{handle,alignedSize,handle+offset,0}`. The scratch state becomes two regardless of any platform
 * result; no success value is read.
 */
void streamScratchStartDma_Metropolis(unsigned char *scratch)
{
    int size = *(int *)(scratch + SCRATCH_SIZE);
    int alignedInput = size;
    int alignedSize;
    int handle = *(int *)(scratch + SCRATCH_HANDLE);

    if (alignedInput < 0)
        alignedInput += 0x3FF;
    alignedSize = (alignedInput >> 10) << 10;

    if (*(int *)(scratch + SCRATCH_MODE) == 3) {
        streamScratchPlatformStartDma_Metropolis(
            handle, alignedSize,
            *(int *)(scratch + SCRATCH_OFFSET),
            *(int *)(scratch + SCRATCH_MODE_WORD));
    } else {
        streamScratchPlatformStartDma_Metropolis(
            handle, alignedSize,
            handle + *(int *)(scratch + SCRATCH_OFFSET), 0);
    }
    *(int *)(scratch + SCRATCH_STATE) = 2;
}
