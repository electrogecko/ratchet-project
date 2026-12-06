/* Family-two packet headers and intrusive pools (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Family2PacketNode {
    unsigned char payload[0x80];
    struct Family2PacketNode *previous;
    struct Family2PacketNode *next;
} Family2PacketNode;

extern int g_family2LocalOwnerHost_Metropolis;                               /* 0x1a5e58 */
extern Family2PacketNode *g_family2OutgoingPacketFreeList_Metropolis;        /* 0x2495e8 */
extern Family2PacketNode *g_family2OutgoingPacketList_Metropolis;            /* 0x2495ec */
extern Family2PacketNode *g_family2QueuedPacketFreeList_Metropolis;          /* 0x2495e0 */

/* family2ObjectBuildPacketHeader  56 bytes / 14 instructions
 * contract : (type,uid,tick,value,packet) -> header size 0x18, or minus one for null packet
 * confidence: high -- hidden fifth lane, null branch, five stores, return, and delay slot are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : field roles are inferred from callers and remain protocol-neutral
 *
 * ## THE PACKET POINTER IS HIDDEN IN `$t0`
 *
 * Ghidra exposed four scalar arguments but missed the live fifth pointer. Retail leaves packet
 * word zero untouched and writes local owner +4, type +8, uid +0xc, tick +0x10, and value +0x14.
 */
int family2ObjectBuildPacketHeader_Metropolis(
    int type, int uid, int tick, int value, unsigned char *packet)
{
    if (packet == 0)
        return -1;
    *(int *)(packet + 8) = type;
    *(int *)(packet + 4) = g_family2LocalOwnerHost_Metropolis;
    *(int *)(packet + 0x10) = tick;
    *(int *)(packet + 0x0C) = uid;
    *(int *)(packet + 0x14) = value;
    return 0x18;
}

/* family2ObjectAllocOutgoingPacket  84 bytes / 21 instructions
 * contract : () -> packet moved from outgoing free head to active head, or null
 * confidence: high -- two-part availability gate and every intrusive-list mutation are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the final free-list node is intentionally reserved and cannot be allocated
 *
 * ## ALLOCATION REFUSES TO POP THE LAST FREE NODE
 *
 * Both free head and `freeHead->next` must be nonnull. The old head is detached, prepended to the
 * active list, and returned; the last free node therefore behaves as a permanent sentinel.
 */
Family2PacketNode *family2ObjectAllocOutgoingPacket_Metropolis(void)
{
    Family2PacketNode *packet = g_family2OutgoingPacketFreeList_Metropolis;
    Family2PacketNode *next;

    if (packet == 0 || packet->next == 0)
        return 0;
    next = packet->next;
    g_family2OutgoingPacketFreeList_Metropolis = next;
    next->previous = 0;
    packet->previous = 0;
    packet->next = g_family2OutgoingPacketList_Metropolis;
    if (g_family2OutgoingPacketList_Metropolis != 0)
        g_family2OutgoingPacketList_Metropolis->previous = packet;
    g_family2OutgoingPacketList_Metropolis = packet;
    return packet;
}

/* family2ObjectFreeOutgoingPacket  96 bytes / 24 instructions
 * contract : (packet) -> packet's former active-list successor; moves packet to free head
 * confidence: high -- unlink, head repair, free prepend, return residue, and delay-slot store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : free-list head is dereferenced unconditionally; violated sentinel invariant stores through address 0x80
 */
Family2PacketNode *family2ObjectFreeOutgoingPacket_Metropolis(
    Family2PacketNode *packet)
{
    Family2PacketNode *next = packet->next;

    if (packet->previous != 0)
        packet->previous->next = next;
    if (packet->next != 0)
        packet->next->previous = packet->previous;
    if (g_family2OutgoingPacketList_Metropolis == packet)
        g_family2OutgoingPacketList_Metropolis = packet->next;

    g_family2OutgoingPacketFreeList_Metropolis->previous = packet;
    packet->next = g_family2OutgoingPacketFreeList_Metropolis;
    packet->previous = 0;
    g_family2OutgoingPacketFreeList_Metropolis = packet;
    return next;
}

/* family2ObjectAllocQueuedPacket  84 bytes / 21 instructions
 * contract : (listHead) -> packet moved from queued free head to caller list, or null
 * confidence: high -- sentinel gate, detach, caller-head prepend, and return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : listHead itself is not null-checked
 */
Family2PacketNode *family2ObjectAllocQueuedPacket_Metropolis(
    Family2PacketNode **listHead)
{
    Family2PacketNode *packet = g_family2QueuedPacketFreeList_Metropolis;
    Family2PacketNode *next;

    if (packet == 0 || packet->next == 0)
        return 0;
    next = packet->next;
    g_family2QueuedPacketFreeList_Metropolis = next;
    next->previous = 0;
    packet->previous = 0;
    packet->next = *listHead;
    if (*listHead != 0)
        (*listHead)->previous = packet;
    *listHead = packet;
    return packet;
}

/* family2ObjectFreeQueuedPacket  88 bytes / 22 instructions
 * contract : (packet,listHead) -> packet's former successor; moves packet to queued free head
 * confidence: high -- both unlink arms, caller-head repair, prepend, and returned successor are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : queued free head is unconditionally dereferenced under the same sentinel invariant
 */
Family2PacketNode *family2ObjectFreeQueuedPacket_Metropolis(
    Family2PacketNode *packet, Family2PacketNode **listHead)
{
    Family2PacketNode *next = packet->next;

    if (packet->previous != 0)
        packet->previous->next = next;
    if (packet->next != 0)
        packet->next->previous = packet->previous;
    if (*listHead == packet)
        *listHead = packet->next;

    g_family2QueuedPacketFreeList_Metropolis->previous = packet;
    packet->next = g_family2QueuedPacketFreeList_Metropolis;
    packet->previous = 0;
    g_family2QueuedPacketFreeList_Metropolis = packet;
    return next;
}

/* family2ObjectNoopMaintenance  8 bytes / 2 instructions
 * contract : () -> void
 * confidence: high -- the complete body is `jr $ra; nop`
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : scanner does not enumerate this minimal symbol, so it is documented but not counted
 */
void family2ObjectNoopMaintenance_Metropolis(void)
{
}
