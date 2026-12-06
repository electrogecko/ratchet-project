/* Scratchpad-to-memory DMA kickoff
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

/* func_00469840  8 instructions
 * contract : (memoryAddress,qwordCount,scratchAddress) -> void; program and start the from-scratchpad DMA channel
 * confidence: exact -- MMIO base, SADR/QWC/MADR order, CHCR value, and return-delay store are proven
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 */
void func_00469840(unsigned int memoryAddress, unsigned int qwordCount,
    unsigned int scratchAddress)
{
    volatile unsigned int *channel = (volatile unsigned int *)0x1000D000;

    channel[0x80 / 4] = scratchAddress;
    channel[0x20 / 4] = qwordCount;
    channel[0x10 / 4] = memoryAddress;
    channel[0x00 / 4] = 0x100;
}
