/* Hand-written moby render-chain dispatcher and DMA wait
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int func_0046DE18(int *chainNode, unsigned int renderState);
extern int *func_004406B8(unsigned int dispatchResult, unsigned int renderState);

/* func_00472860  56 instructions
 * contract : (non-null-terminated chain, render state) -> dispatch all nodes and wait for DMA
 * confidence: high
 * risks    : chain links are trusted; DMA polling has no timeout
 * matchable : no -- hand-written retail saves every callee-saved register in the
 *             fixed 0x272980 area, uses trapping `addi`, and restores the register
 *             file manually; portable C expresses the call contract but not that frame
 *
 * ## DISPATCHES A RENDER CHAIN THEN WAITS FOR DMA CHANNEL 0x1000D000
 *
 * Each nonzero-headed node is processed by `func_0046DE18`; its result and the
 * unchanged render state are passed to `func_004406B8`, which returns the next
 * node. Retail wraps this in a fixed-address register-save frame. In C, ordinary
 * callee preservation represents that frame's contract. After the chain ends,
 * status bit 0x100 is polled until clear.
 */
void func_00472860(int *chainNode, unsigned int renderState)
{
    volatile unsigned int *dmaStatus = (volatile unsigned int *)0x1000D000;

    while (*chainNode != 0) {
        unsigned int dispatchResult = func_0046DE18(chainNode, renderState);
        chainNode = func_004406B8(dispatchResult, renderState);
    }

    while ((*dmaStatus & 0x100u) != 0) {
        /* Retail deliberately busy-waits here. */
    }
}
