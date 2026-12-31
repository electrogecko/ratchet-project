/* shelf-compile-profile: g8_ps2eeas */

/* Frame-DMA buffer sizing, bounds, waits, tags, and interrupt teardown (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int g_gfxFrameConfiguration_Metropolis;
                  /* 0x24145c */
extern unsigned int g_gfxFrameBufferSizeTable_Metropolis[];
              /* 0x3b7e80 */
extern unsigned int D_001DD8C8;
                  /* 0x249158 */
extern unsigned int g_gfxFrameDmaReserveLow_Metropolis;
                  /* 0x242aa0 */
extern unsigned int g_gfxFrameDmaReserveHigh_Metropolis;
                 /* 0x242aa4 */
extern unsigned int *g_gfxFrameDmaBufferBases_Metropolis[2];
             /* 0x249148 */
extern int g_gfxFrameDmaBufferIndex_Metropolis;
                          /* 0x24915c */
extern unsigned int *g_renderGifPacketCursor_Metropolis;
                 /* 0x249150 */
extern unsigned int g_gfxFrameDmaBoundLow_Metropolis;
                    /* 0x2481f0 */
extern unsigned int g_gfxFrameDmaBoundHigh_Metropolis;
                   /* 0x2481f4 */
extern unsigned int g_gfxFrameDmaGuardBound_Metropolis;
                  /* 0x2481f8 */
extern unsigned int *g_gfxInitialFrameDmaBase0_Metropolis;
               /* 0x25b94c */
extern unsigned int *g_gfxInitialFrameDmaBase1_Metropolis;
               /* 0x25b950 */
extern volatile unsigned int g_gfxFrameDmaBusyMask_Metropolis;
           /* 0x245028 */
extern int g_gfxDmaHandler1_Metropolis;
                                  /* 0x249168 */
extern int g_gfxDmaHandler15_Metropolis;
                                 /* 0x24916c */
extern void fastBusyWait_Metropolis(int cycles);
                         /* 0x451c68 */
extern void func_0x00125f90(int channel, int handler);
                   /* 0x125f90 */
extern void func_0x00126dd0(int channel);
                                /* 0x126dd0 */

extern unsigned int g_gfxFrameDmaBufferSize_Metropolis;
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
    D_001DD8C8 = g_gfxFrameBufferSizeTable_Metropolis[tableIndex];
    g_gfxFrameDmaReserveLow_Metropolis = 0x1E000;
    if ((unsigned int)(g_gfxFrameConfiguration_Metropolis - 39) < 21)
        g_gfxFrameDmaBufferSize_Metropolis = 0x120000;
    gfxUpdateFrameDmaBufferBounds_Metropolis();
}