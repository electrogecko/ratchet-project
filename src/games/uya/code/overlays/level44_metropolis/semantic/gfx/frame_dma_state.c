/* Frame-DMA buffer sizing, bounds, waits, tags, and interrupt teardown (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int g_gfxFrameConfiguration_Metropolis;                  /* 0x24145c */
extern unsigned int g_gfxFrameBufferSizeTable_Metropolis[];              /* 0x3b7e80 */
extern unsigned int g_gfxFrameDmaBufferSize_Metropolis;                  /* 0x249158 */
extern unsigned int g_gfxFrameDmaReserveLow_Metropolis;                  /* 0x242aa0 */
extern unsigned int g_gfxFrameDmaReserveHigh_Metropolis;                 /* 0x242aa4 */
extern unsigned int *g_gfxFrameDmaBufferBases_Metropolis[2];             /* 0x249148 */
extern int g_gfxFrameDmaBufferIndex_Metropolis;                          /* 0x24915c */
extern unsigned int *g_renderGifPacketCursor_Metropolis;                 /* 0x249150 */
extern unsigned int g_gfxFrameDmaBoundLow_Metropolis;                    /* 0x2481f0 */
extern unsigned int g_gfxFrameDmaBoundHigh_Metropolis;                   /* 0x2481f4 */
extern unsigned int g_gfxFrameDmaGuardBound_Metropolis;                  /* 0x2481f8 */
extern unsigned int *g_gfxInitialFrameDmaBase0_Metropolis;               /* 0x25b94c */
extern unsigned int *g_gfxInitialFrameDmaBase1_Metropolis;               /* 0x25b950 */
extern volatile unsigned int g_gfxFrameDmaBusyMask_Metropolis;           /* 0x245028 */
extern int g_gfxDmaHandler1_Metropolis;                                  /* 0x249168 */
extern int g_gfxDmaHandler15_Metropolis;                                 /* 0x24916c */
extern void fastBusyWait_Metropolis(int cycles);                         /* 0x451c68 */
extern void func_0x00125f90(int channel, int handler);                   /* 0x125f90 */
extern void func_0x00126dd0(int channel);                                /* 0x126dd0 */

void gfxUpdateFrameDmaBufferBounds_Metropolis(void);

/* gfxConfigureFrameDmaBufferSize  28 instructions
 * contract : () -> void; selects a frame-DMA size from configuration and refreshes aligned bounds
 * confidence: high -- unsigned clamps, table index, override interval, reserve size, and tail call are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : table contents and the second reserve global are trusted
 *
 * Configurations above 36 use table slot zero. Independently, the unsigned interval 39..59 forces
 * size 0x120000 after the table read. The low reserve is always reset to 0x1e000.
 */
void gfxConfigureFrameDmaBufferSize_Metropolis(void)
{
    unsigned int tableIndex = g_gfxFrameConfiguration_Metropolis;
    if (tableIndex > 36) tableIndex = 0;
    g_gfxFrameDmaBufferSize_Metropolis = g_gfxFrameBufferSizeTable_Metropolis[tableIndex];
    g_gfxFrameDmaReserveLow_Metropolis = 0x1E000;
    if ((unsigned int)(g_gfxFrameConfiguration_Metropolis - 39) < 21)
        g_gfxFrameDmaBufferSize_Metropolis = 0x120000;
    gfxUpdateFrameDmaBufferBounds_Metropolis();
}

/* gfxUpdateFrameDmaBufferBounds  26 instructions
 * contract : () -> void; aligns the active buffer end down to 8 KiB and derives three guard bounds
 * confidence: high -- active-base indexing, mask, subtraction order, and return delay-slot store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : buffer index is unchecked and all unsigned subtraction wraps
 */
void gfxUpdateFrameDmaBufferBounds_Metropolis(void)
{
    unsigned int alignedEnd =
        ((unsigned int)g_gfxFrameDmaBufferBases_Metropolis[g_gfxFrameDmaBufferIndex_Metropolis] +
         g_gfxFrameDmaBufferSize_Metropolis) & 0xFFFFE000;
    g_gfxFrameDmaBoundLow_Metropolis = alignedEnd - g_gfxFrameDmaReserveLow_Metropolis;
    g_gfxFrameDmaBoundHigh_Metropolis = alignedEnd - g_gfxFrameDmaReserveHigh_Metropolis;
    g_gfxFrameDmaGuardBound_Metropolis = g_gfxFrameDmaBoundLow_Metropolis - 0x2000;
}

/* gfxResetFrameDmaDoubleBuffer  17 instructions
 * contract : () -> void; restores both DMA bases, selects buffer zero, and refreshes bounds
 * confidence: high -- source globals, cursor alias, index reset, and call order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : initial bases are trusted
 */
void gfxResetFrameDmaDoubleBuffer_Metropolis(void)
{
    g_gfxFrameDmaBufferBases_Metropolis[1] = g_gfxInitialFrameDmaBase1_Metropolis;
    g_gfxFrameDmaBufferBases_Metropolis[0] = g_gfxInitialFrameDmaBase0_Metropolis;
    g_renderGifPacketCursor_Metropolis = g_gfxInitialFrameDmaBase0_Metropolis;
    g_gfxFrameDmaBufferIndex_Metropolis = 0;
    gfxUpdateFrameDmaBufferBounds_Metropolis();
}

/* gfxWaitFrameDmaMask  18 instructions
 * contract : (mask) -> void; busy-waits in 0x400-cycle chunks while any requested DMA bit remains set
 * confidence: high -- pretest, volatile live reload, mask behavior, and wait quantum are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : zero mask returns immediately; stuck bits spin forever
 */
void gfxWaitFrameDmaMask_Metropolis(unsigned int mask)
{
    while ((g_gfxFrameDmaBusyMask_Metropolis & mask) != 0)
        fastBusyWait_Metropolis(0x400);
}

/* gfxEmitFrameDmaRefTag  19 instructions
 * contract : (address,qwcAndTag) -> void; emits a four-word REF tag and advances the live cursor
 * confidence: high -- raw OR packing, word order, unmasked address, and delay-slot cursor publication are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : cursor is unguarded; caller bits already overlapping 0x30000000 remain set
 */
void gfxEmitFrameDmaRefTag_Metropolis(unsigned int address, unsigned int qwcAndTag)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    packet[0] = qwcAndTag | 0x30000000;
    packet[1] = address;
    packet[2] = 0;
    packet[3] = 0;
    g_renderGifPacketCursor_Metropolis = packet + 4;
}

/* gfxRemoveDmaInterruptHandlers  28 instructions
 * contract : () -> void; acknowledges pending DMA status, removes channel 1/15 handlers, disables channel 1, and clears IDs
 * confidence: high -- MMIO bit test/write, unconditional removals, call arguments, and clear order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : handler removal is attempted even for zero IDs; hardware register access is volatile
 */
void gfxRemoveDmaInterruptHandlers_Metropolis(void)
{
    volatile unsigned int *dmaStatus = (volatile unsigned int *)0x1000E010;
    if ((*dmaStatus & 0x20000) != 0)
        *dmaStatus = 0x20000;
    func_0x00125f90(1, g_gfxDmaHandler1_Metropolis);
    func_0x00125f90(15, g_gfxDmaHandler15_Metropolis);
    func_0x00126dd0(1);
    g_gfxDmaHandler1_Metropolis = 0;
    g_gfxDmaHandler15_Metropolis = 0;
}
