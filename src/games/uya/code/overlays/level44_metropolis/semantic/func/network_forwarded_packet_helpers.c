/* Small network packet-handler table and forwarding wrappers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *g_networkPacketHandlers_Metropolis[16];         /* 0x240768 */
extern void memCopy_Metropolis(void *destination, const void *source, int size);
extern void matchStateApplyForwardedScoreEvent_Metropolis(const void *packet);
extern void matchStateReceiveForwardedSummaryPacket_Metropolis(const void *packet);

/* networkClearPacketHandlers_Metropolis  12 instructions
 * contract : clear all 16 packet-handler slots from high to low
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## RESETS THE COMPLETE NETWORK PACKET DISPATCH TABLE
 */
void networkClearPacketHandlers_Metropolis(void)
{
    int index;
    for (index = 15; index >= 0; --index)
        g_networkPacketHandlers_Metropolis[index] = 0;
}

/* networkReceiveForwarded0cPacket_Metropolis  12 instructions
 * contract : snapshot 12 bytes from the fourth ABI argument, apply them, return 12
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet pointer is trusted; first three dispatch arguments are ignored
 *
 * ## FORWARDS A COPIED 0x0C-BYTE SCORE EVENT
 */
int networkReceiveForwarded0cPacket_Metropolis(
    void *dispatch0, void *dispatch1, void *dispatch2, const void *packet)
{
    unsigned char local[12];
    (void)dispatch0;
    (void)dispatch1;
    (void)dispatch2;
    memCopy_Metropolis(local, packet, 12);
    matchStateApplyForwardedScoreEvent_Metropolis(local);
    return 12;
}

/* networkReceiveForwarded68Packet_Metropolis  12 instructions
 * contract : snapshot 0x68 bytes from the fourth ABI argument, apply them, return 0x68
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet pointer is trusted; first three dispatch arguments are ignored
 *
 * ## FORWARDS A COPIED 0x68-BYTE MATCH SUMMARY
 */
int networkReceiveForwarded68Packet_Metropolis(
    void *dispatch0, void *dispatch1, void *dispatch2, const void *packet)
{
    unsigned char local[0x68];
    (void)dispatch0;
    (void)dispatch1;
    (void)dispatch2;
    memCopy_Metropolis(local, packet, 0x68);
    matchStateReceiveForwardedSummaryPacket_Metropolis(local);
    return 0x68;
}
