/* shelf-compile-profile: shared */

#include "uya_overlay_types.h"

#define DMA_RING_BUFFER_ADDRESS 0x00
#define DMA_RING_TAG_ADDRESS 0x04
#define DMA_RING_SECTOR_COUNT 0x08

unsigned int streamDmaRingPhysToSectorIndex_Metropolis(
    const unsigned char *ring, unsigned int physicalAddress)
{
    unsigned int mask = 0x0FFFFFFFu;
    unsigned int cnt = *(const unsigned int *)(ring + DMA_RING_SECTOR_COUNT) * 0x10u + 0x10u;
    unsigned int endTagAddress = (*(const unsigned int *)(ring + DMA_RING_TAG_ADDRESS) + cnt) & mask;

    if (physicalAddress == endTagAddress)
        return 0;
    return (physicalAddress
        - *(const unsigned int *)(ring + DMA_RING_BUFFER_ADDRESS)) >> 11;
}
