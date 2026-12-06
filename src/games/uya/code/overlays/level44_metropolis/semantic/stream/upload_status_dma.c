/* Upload/status DMA packet emission (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void renderDrawNetworkWaitPulseText_Metropolis(void);                 /* 0x44be78 */
extern void renderDrawTimedLevelMessage_Metropolis(void);                    /* 0x44bfd8 */

extern unsigned int *g_streamDmaPacketCursor_Metropolis;                     /* 0x249150 */
extern unsigned int g_streamUploadAddressBase_Metropolis;                    /* 0x240588 */
extern unsigned char g_streamStatusTextPacketData_Metropolis[];              /* 0x2290a0 */
extern int g_streamStatusPacketCount_Metropolis;                             /* 0x2591b4 */
extern int g_streamShowNetworkWaitText_Metropolis;                           /* 0x25b7c0 */

/* streamCopyEmitUploadAndStatusTextDma  304 bytes / 76 instructions
 * contract : (packet, ignoredMode) -> void
 * confidence: high -- dead second lane, all packet words, cursor reloads, draw split, counter, and terminator are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet constants are preserved numerically pending typed GIF/DMA tag definitions
 *
 * ## THE SECOND ARGUMENT IS LIVE AT CALLERS BUT DEAD IN THE CALLEE
 *
 * Callers pass both zero and one in `$a1`; retail never reads it. The function publishes `packet`
 * as the global cursor and writes eight words, reloading that global before every store. It then
 * advances by 0x20 and increments the fixed counter at 0x2591b4.
 *
 * Network-wait flag nonzero draws pulse text; zero draws the timed level message. Either draw may
 * replace or advance the global cursor, so retail reloads it afterward before writing only two
 * terminator words `{0x70000000,0}`. The cursor advances by 0x10, leaving the other eight bytes
 * untouched rather than zeroing a four-word terminator.
 */
void streamCopyEmitUploadAndStatusTextDma_Metropolis(
    unsigned int *packet, int ignoredMode)
{
    (void)ignoredMode;
    g_streamDmaPacketCursor_Metropolis = packet;
    g_streamDmaPacketCursor_Metropolis[0] = 0x30000009u;
    g_streamDmaPacketCursor_Metropolis[1] =
        (g_streamUploadAddressBase_Metropolis + 0xC0u) & 0x0FFFFFFFu;
    g_streamDmaPacketCursor_Metropolis[2] = 0;
    g_streamDmaPacketCursor_Metropolis[3] = 0x50000009u;
    g_streamDmaPacketCursor_Metropolis[4] = 0x30000025u;
    g_streamDmaPacketCursor_Metropolis[5] =
        (unsigned int)g_streamStatusTextPacketData_Metropolis;
    g_streamDmaPacketCursor_Metropolis[6] = 0;
    g_streamDmaPacketCursor_Metropolis[7] = 0x50000025u;
    g_streamDmaPacketCursor_Metropolis += 8;
    g_streamStatusPacketCount_Metropolis += 1;

    if (g_streamShowNetworkWaitText_Metropolis != 0)
        renderDrawNetworkWaitPulseText_Metropolis();
    else
        renderDrawTimedLevelMessage_Metropolis();

    g_streamDmaPacketCursor_Metropolis[0] = 0x70000000u;
    g_streamDmaPacketCursor_Metropolis[1] = 0;
    g_streamDmaPacketCursor_Metropolis += 4;
}
