/* Page-carousel DMA header/template emission
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_renderGifPacketCursor_Metropolis;  /* 0x249150 */
extern unsigned int g_funcCarouselDmaTemplate[12];        /* 0x241330 */
extern void memCopy_Metropolis(void *destination, const void *source, int size);

/* func_004C1848  56 instructions
 * contract : append two DMA tags and a 0x30-byte carousel template
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet capacity and cursor alignment are unchecked
 *
 * ## EMITS TWO FOUR-WORD DMA TAGS THEN COPIES THE CAROUSEL TEMPLATE
 *
 * The first tag references address 0x1a4250. The second is an inline three-QWC
 * tag, followed immediately by the fixed twelve-word template. The shared GIF
 * cursor advances by 0x50 bytes in total.
 */
void func_004C1848(void)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;

    packet[0] = 0x30000009u;
    packet[1] = 0x001A4250u;
    packet[2] = 0;
    packet[3] = 0x50000009u;
    packet += 4;

    packet[0] = 0x10000003u;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = 0x50000003u;
    packet += 4;

    memCopy_Metropolis(packet, g_funcCarouselDmaTemplate, 0x30);
    g_renderGifPacketCursor_Metropolis = packet + 12;
}
