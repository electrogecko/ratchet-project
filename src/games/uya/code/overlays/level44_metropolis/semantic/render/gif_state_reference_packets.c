/* Render GIF state reference-packet emitters (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_renderGifPacketCursor_Metropolis;                 /* 0x249150 */
extern unsigned char *g_renderGsDisplayContext_Metropolis;               /* 0x240588 */
extern unsigned char g_renderBlendStatePreset0_Metropolis[];             /* 0x2292f0 */
extern unsigned char g_renderBlendStatePreset1_Metropolis[];             /* 0x229440 */
extern unsigned char g_renderLoadingFadeState_Metropolis[];              /* 0x228bb0 */
extern void func_0x00139d20(void *drawEnvironment);                       /* 0x139d20 */

#define GIF_REF_ADDRESS_MASK 0x0FFFFFFF

/* renderQueueMainDrawEnvPacket  148 bytes / 37 instructions
 * contract : () -> void; references the main draw environment or applies it directly without a packet cursor
 * confidence: high -- null split, context offset, 28-bit address mask, four words, and cursor publication are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the fallback helper's lower-level name is unresolved
 *
 * ## A NULL CURSOR CHANGES EXECUTION MODE
 *
 * With no packet cursor, this calls `func_0x00139d20(context + 0x30)` directly. Otherwise it emits
 * the four words `0x30000009`, the low 28 bits of that address, zero, and `0x50000009`, then advances
 * by 16 bytes. The final cursor store uses the gp-relative alias at `4112($gp)`, while every cursor
 * load is absolute `0x249150`; that addressing asymmetry is a byte-match requirement.
 */
void renderQueueMainDrawEnvPacket_Metropolis(void)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    void *environment = g_renderGsDisplayContext_Metropolis + 0x30;

    if (packet == 0) {
        func_0x00139d20(environment);
    } else {
        packet[0] = 0x30000009;
        packet[1] = (unsigned int)environment & GIF_REF_ADDRESS_MASK;
        packet[2] = 0;
        packet[3] = 0x50000009;
        g_renderGifPacketCursor_Metropolis = packet + 4;
    }
}

/* renderQueueBlendStatePreset  128 bytes / 32 instructions
 * contract : (preset) -> void; conditionally emits a reference to one of two blend-state packets
 * confidence: high -- null guard, zero/nonzero selection, exact addresses, words, and advancement are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : preset values are intentionally collapsed to zero versus nonzero
 *
 * A null cursor makes this function a no-op, unlike the main draw-environment path. Preset zero
 * selects 0x2292f0 and every nonzero value selects 0x229440. The first packet word is stored in the
 * preset branch delay slot, before either source address is selected.
 */
void renderQueueBlendStatePreset_Metropolis(int preset)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;

    if (packet != 0) {
        packet[0] = 0x30000015;
        packet[1] = (unsigned int)(preset == 0
            ? g_renderBlendStatePreset0_Metropolis
            : g_renderBlendStatePreset1_Metropolis);
        packet[2] = 0;
        packet[3] = 0x50000015;
        g_renderGifPacketCursor_Metropolis = packet + 4;
    }
}

/* renderQueueOverlayDrawEnvPacket  108 bytes / 27 instructions
 * contract : () -> void; emits a reference to the overlay draw environment at context +0xc0
 * confidence: high -- unguarded cursor use, context offset, mask, exact words, and delay-slot publication are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : caller must establish a packet cursor; null is intentionally unchecked
 *
 * This is not the main-environment function parameterized by an offset: it has no null fallback.
 * It masks the referenced address to 28 bits and publishes the advanced cursor in the `jr $ra`
 * delay slot through the gp-relative alias.
 */
void renderQueueOverlayDrawEnvPacket_Metropolis(void)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;

    packet[0] = 0x30000009;
    packet[1] = (unsigned int)(g_renderGsDisplayContext_Metropolis + 0xC0) &
                GIF_REF_ADDRESS_MASK;
    packet[2] = 0;
    packet[3] = 0x50000009;
    g_renderGifPacketCursor_Metropolis = packet + 4;
}

/* renderQueueLoadingFadeStatePacket  92 bytes / 23 instructions
 * contract : () -> void; emits a reference to the fixed loading-fade state packet
 * confidence: high -- unguarded cursor, fixed address, exact words, and delay-slot publication are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : caller must establish a packet cursor; the fixed pointer is stored without a 28-bit mask
 *
 * Unlike the draw-environment references, the address 0x228bb0 is written directly rather than
 * ANDed with 0x0fffffff. Cursor publication again occurs in the return delay slot via `4112($gp)`.
 */
void renderQueueLoadingFadeStatePacket_Metropolis(void)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;

    packet[0] = 0x30000026;
    packet[1] = (unsigned int)g_renderLoadingFadeState_Metropolis;
    packet[2] = 0;
    packet[3] = 0x50000026;
    g_renderGifPacketCursor_Metropolis = packet + 4;
}
