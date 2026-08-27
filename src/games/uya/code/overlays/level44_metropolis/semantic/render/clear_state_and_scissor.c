/* Render clear/default state references and scissor application (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_renderGifPacketCursor_Metropolis;                 /* 0x249150 */
extern unsigned char g_renderClearPacketPrimary_Metropolis[];            /* 0x244290 */
extern unsigned char g_renderClearPacketAlternate_Metropolis[];          /* 0x244270 */
extern unsigned char g_renderLoadingClearPacket_Metropolis[];            /* 0x228e10 */
extern unsigned char g_renderDefaultGifStatePacket_Metropolis[];         /* 0x244200 */
extern int g_renderDynamicModelGsBase_Metropolis;                        /* 0x1fc5d8 */
extern int g_renderScreenPitchPacked_Metropolis;                         /* 0x240480 */
extern void func_0x0013a088(
    void *work, int gsBaseLane, int screenPitchLane, int stride,
    int left, int top, int right, int bottom);                            /* 0x13a088 */
extern void func_0x001264e0(int mode);                                   /* 0x1264e0 */
extern void func_0x0013a348(void *work, int frameBuffer);                /* 0x13a348 */

/* renderQueueClearAndDefaultGifState  284 bytes / 71 instructions
 * contract : (alternateClearPacket) -> void; queues clear, loading-clear, and default-state references
 * confidence: high -- zero/nonzero selection, all three fixed refs/tags, cursor publications, and delay slots are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet cursor is unchecked; fixed packet roles are inferred from neighboring initialization/use
 *
 * Three consecutive 16-byte references are emitted. The first uses tag count two and selects
 * 0x244290 for zero or 0x244270 for any nonzero argument. The second always references 0x228e10
 * with count 0x29, and the third references 0x244200 with count three. The retail routine reloads
 * the absolute cursor before nearly every word, publishes after the first two refs through the
 * absolute address, and publishes the final +16 through `4112($gp)` in the return delay slot.
 */
void renderQueueClearAndDefaultGifState_Metropolis(int alternateClearPacket)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;

    packet[0] = 0x30000002;
    packet[1] = (unsigned int)(alternateClearPacket == 0
        ? g_renderClearPacketPrimary_Metropolis
        : g_renderClearPacketAlternate_Metropolis);
    packet[2] = 0;
    packet[3] = 0x50000002;
    packet += 4;
    g_renderGifPacketCursor_Metropolis = packet;

    packet[0] = 0x30000029;
    packet[1] = (unsigned int)g_renderLoadingClearPacket_Metropolis;
    packet[2] = 0;
    packet[3] = 0x50000029;
    packet += 4;
    g_renderGifPacketCursor_Metropolis = packet;

    packet[0] = 0x30000003;
    packet[1] = (unsigned int)g_renderDefaultGifStatePacket_Metropolis;
    packet[2] = 0;
    packet[3] = 0x50000003;
    g_renderGifPacketCursor_Metropolis = packet + 4;
}

/* renderApplyScissorRect  128 bytes / 32 instructions
 * contract : (left,top,right,bottom,frameBuffer) -> void; builds, synchronizes, and applies a scissor work block
 * confidence: high -- five-register ABI, four low-halfword casts, two packed-source extracts, hidden helper lanes, and call order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : helper internals and the exact semantic names of 0x1fc5d8/0x240480 remain unresolved
 *
 * ## GHIDRA OMITTED FIVE ARGUMENT LANES ACROSS TWO CALLS
 *
 * The public fifth argument arrives in `$t0` and is saved as the framebuffer passed to the final
 * helper. The builder receives eight integer arguments: a 112-byte stack block, signed bits 8..23
 * of 0x1fc5d8, signed bits 6..21 of 0x240480, 0x30, then the signed low halfwords of left, top,
 * right, and bottom in `$t0..$t3`. Ghidra displayed only the builder's first four and the public
 * function's first four.
 */
void renderApplyScissorRect_Metropolis(
    int left, int top, int right, int bottom, int frameBuffer)
{
    unsigned char work[112];
    int gsBaseLane = (short)(g_renderDynamicModelGsBase_Metropolis >> 8);
    int screenPitchLane = (short)(g_renderScreenPitchPacked_Metropolis >> 6);

    func_0x0013a088(
        work, gsBaseLane, screenPitchLane, 0x30,
        (short)left, (short)top, (short)right, (short)bottom);
    func_0x001264e0(0);
    func_0x0013a348(work, frameBuffer);
}
