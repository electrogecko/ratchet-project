/* Synchronized stream DMA control writes (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void streamDmaControlCriticalEnter(void);                              /* 0x12cd60 */
extern void streamDmaControlCriticalLeave(void);                              /* 0x12cdb0 */

#define DMAC_ENABLE_READ  (*(volatile unsigned int *)0x1000F520)
#define DMAC_ENABLE_WRITE (*(volatile unsigned int *)0x1000F590)
#define DMA_CHANNEL0_CHCR (*(volatile unsigned int *)0x1000B000)
#define DMA_CHANNEL1_CHCR (*(volatile unsigned int *)0x1000B400)

/* streamWriteDmaChannel0Control  108 bytes / 27 instructions
 * contract : (control) -> void
 * confidence: high -- both helper calls and all five ordered volatile accesses are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : platform helpers are named for their bracketing role, not an independently typed ABI
 *
 * ## THE ENABLE BIT IS PULSED AROUND THE CHANNEL WRITE
 *
 * Inside the platform bracket, retail reads 0x1000f520, ORs bit 0x10000, and writes the result
 * to alias 0x1000f590. It then writes channel-zero CHCR, rereads 0x1000f520, clears the same bit,
 * and writes 0x1000f590 again. The two source reads are distinct volatile observations.
 */
void streamWriteDmaChannel0Control_Metropolis(unsigned int control)
{
    unsigned int enable;

    streamDmaControlCriticalEnter();
    enable = DMAC_ENABLE_READ;
    DMAC_ENABLE_WRITE = enable | 0x00010000u;
    DMA_CHANNEL0_CHCR = control;
    enable = DMAC_ENABLE_READ;
    DMAC_ENABLE_WRITE = enable & 0xFFFEFFFFu;
    streamDmaControlCriticalLeave();
}

/* streamWriteDmaChannel1Control  108 bytes / 27 instructions
 * contract : (control) -> void
 * confidence: high -- both helper calls and all five ordered volatile accesses are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : platform helpers are named for their bracketing role, not an independently typed ABI
 *
 * ## CHANNEL SELECTION IS THE ONLY DIFFERENCE
 *
 * Retail duplicates the entire synchronized enable-bit pulse instead of sharing a helper. This
 * version targets channel-one CHCR at 0x1000b400; every other instruction-level effect and order
 * matches the channel-zero wrapper.
 */
void streamWriteDmaChannel1Control_Metropolis(unsigned int control)
{
    unsigned int enable;

    streamDmaControlCriticalEnter();
    enable = DMAC_ENABLE_READ;
    DMAC_ENABLE_WRITE = enable | 0x00010000u;
    DMA_CHANNEL1_CHCR = control;
    enable = DMAC_ENABLE_READ;
    DMAC_ENABLE_WRITE = enable & 0xFFFEFFFFu;
    streamDmaControlCriticalLeave();
}
