/* Frame-DMA submission policy (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_renderGifPacketCursor_Metropolis;                /* 0x249150 */
extern unsigned int *g_gfxFrameDmaBufferBases_Metropolis[2];            /* 0x249148 */
extern unsigned int g_gfxFrameDmaBufferSize_Metropolis;                 /* 0x249158 */
extern int g_gfxFrameDmaBufferIndex_Metropolis;                         /* 0x24915c */
extern int g_gfxFrameDmaPeakBytes_Metropolis;                           /* 0x249160 */
extern volatile unsigned int g_gfxFrameDmaBusyMask_Metropolis;          /* 0x245028 */
extern unsigned int *func_0x0013ab50(int channel);
extern void func_0x001264e0(int mode);
extern void func_0x0013ae38(unsigned int *channel, unsigned int *source);
extern void gfxWaitFrameDmaMask_Metropolis(unsigned int mask);
extern void gfxSwapFrameDmaBuffer_Metropolis(void);
extern void gfxClearTerrainRenderBuckets_Metropolis(void);

/* gfxFlushFrameDmaBuffer  72 instructions
 * contract : () -> void; terminates/submits the active frame DMA buffer or abandons an overflowing secondary buffer
 * confidence: high -- used-byte arithmetic, peak rule, primary overflow exception, channel setup, submit, wait/swap, and abandon path are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : cursor/base/index are unchecked; primary-buffer overflow is submitted deliberately
 */
void gfxFlushFrameDmaBuffer_Metropolis(void)
{
    int index = g_gfxFrameDmaBufferIndex_Metropolis;
    int usedBytes = (int)((unsigned int)g_renderGifPacketCursor_Metropolis -
                          (unsigned int)g_gfxFrameDmaBufferBases_Metropolis[index]);
    int overflow;

    g_gfxFrameDmaBusyMask_Metropolis |= 0x1F;
    if (usedBytes >= g_gfxFrameDmaPeakBytes_Metropolis)
        g_gfxFrameDmaPeakBytes_Metropolis = usedBytes;
    overflow = (int)g_gfxFrameDmaBufferSize_Metropolis < usedBytes;

    if (!overflow || index == 0) {
        unsigned int *channel;
        g_renderGifPacketCursor_Metropolis[0] = 0x70000000;
        g_renderGifPacketCursor_Metropolis[1] = 0;
        g_renderGifPacketCursor_Metropolis[2] = 0;
        g_renderGifPacketCursor_Metropolis[3] = 0;
        channel = func_0x0013ab50(1);
        channel[0] |= 0xC0;
        func_0x001264e0(0);
        func_0x0013ae38(channel, g_gfxFrameDmaBufferBases_Metropolis[index]);
        if (overflow) {
            gfxWaitFrameDmaMask_Metropolis(1);
            gfxSwapFrameDmaBuffer_Metropolis();
        }
    } else {
        g_gfxFrameDmaBusyMask_Metropolis = 0;
        gfxClearTerrainRenderBuckets_Metropolis();
    }
}
