/* Family-two deferred packet production and dispatch (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Family2PacketNode {
    unsigned char payload[0x80];
    struct Family2PacketNode *previous;
    struct Family2PacketNode *next;
} Family2PacketNode;

typedef void (*Family2CreateCallback)(int uid, int oClass, Family2PacketNode *packet);

extern unsigned char g_family2DeferredCreateSlots_Metropolis[];                 /* 0x338150 */
extern unsigned char g_family2ObjectClassCallbackTable_Metropolis[];            /* 0x3380b0 */
extern Family2PacketNode *g_family2GlobalPendingPacketList_Metropolis;           /* 0x2495e4 */
extern int g_family2CurrentTick_Metropolis;                                     /* 0x1a5f78 */
extern Family2PacketNode *family2ObjectAllocOutgoingPacket_Metropolis(void);    /* 0x531000 */
extern Family2PacketNode *family2ObjectFreeQueuedPacket_Metropolis(
    Family2PacketNode *packet, Family2PacketNode **listHead);                    /* 0x531110 */
extern int family2ObjectBuildPacketHeader_Metropolis(
    int type, int uid, int tick, int value, unsigned char *packet);             /* 0x530fc8 */
extern int family2ObjectFindClassCallbackIndex_Metropolis(int oClass);          /* 0x5311a8 */
extern int family2ObjectFindDeferredCreateSlot_Metropolis(void);                /* 0x530d68 */
extern void *family2ObjectFindByUid_Metropolis(int uid);                        /* 0x530f20 */

#define PACKET_TYPE                 0x08
#define PACKET_UID                  0x0C
#define PACKET_TICK                 0x10
#define PACKET_VALUE                0x14
#define PACKET_DATA                 0x18

#define DEFERRED_SLOT_COUNT         40
#define DEFERRED_SLOT_STRIDE        0x30
#define DEFERRED_SLOT_UID           0x00
#define DEFERRED_SLOT_OBJECT_COUNT  0x04
#define DEFERRED_SLOT_OBJECT_UIDS   0x08

#define CALLBACK_STRIDE             0x10
#define CALLBACK_FUNCTION           0x0C

/* family2ObjectQueueDeferredPayloadPacket  176 bytes / 44 instructions
 * contract : (uid,wordCount,words) -> uid on success, minus one on rejection/allocation failure
 * confidence: high -- negative gate, header lanes, copy loop, computed length, and return are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : positive wordCount is unbounded and can overwrite packet links beyond 26 words
 *
 * ## THE PAYLOAD COUNT IS NOT CLAMPED TO THE PACKET
 *
 * Type three carries `wordCount` in header value +0x14 and copies that many words from +0x18.
 * Only negative counts are rejected. More than 26 words cross the 0x80-byte payload boundary,
 * overwriting the packet's list links at +0x80/+0x84 and then adjacent memory.
 */
int family2ObjectQueueDeferredPayloadPacket_Metropolis(
    int uid, int wordCount, const int *payloadWords)
{
    Family2PacketNode *packet;
    unsigned char *cursor;
    int headerSize;
    int i;

    if (wordCount < 0)
        return -1;
    packet = family2ObjectAllocOutgoingPacket_Metropolis();
    if (packet == 0)
        return -1;

    headerSize = family2ObjectBuildPacketHeader_Metropolis(
        3, uid, g_family2CurrentTick_Metropolis, wordCount,
        (unsigned char *)packet);
    cursor = (unsigned char *)packet + headerSize;
    for (i = 0; i < wordCount; ++i) {
        *(int *)cursor = payloadWords[i];
        cursor += 4;
    }
    *(int *)packet = (int)(cursor - (unsigned char *)packet);
    return uid;
}

/* family2ObjectRemovePendingCreatePacket  92 bytes / 23 instructions
 * contract : (uid) -> void; removes the first pending type-zero packet with that uid
 * confidence: high -- null gate, type/uid tests, next traversal, first-match free, and exit are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : type-three deferred packets for the same uid are deliberately retained
 */
void family2ObjectRemovePendingCreatePacket_Metropolis(int uid)
{
    Family2PacketNode *packet = g_family2GlobalPendingPacketList_Metropolis;
    while (packet != 0) {
        if (*(int *)((unsigned char *)packet + PACKET_TYPE) == 0 &&
            *(int *)((unsigned char *)packet + PACKET_UID) == uid) {
            (void)family2ObjectFreeQueuedPacket_Metropolis(
                packet, &g_family2GlobalPendingPacketList_Metropolis);
            return;
        }
        packet = packet->next;
    }
}

/* family2ObjectFindDeferredCreateSlot  212 bytes / 53 instructions
 * contract : () -> free/reclaimable deferred slot index, else minus one
 * confidence: high -- 40-slot scan, signed count gate, first-uid lookup, single clear, and exits are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : reclaim examines only payload UID zero and leaves all companion fields stale
 *
 * An empty UID returns immediately. An occupied slot is reclaimable only when its signed count is
 * positive and its first stored object UID no longer resolves. Reclaim clears only the slot UID;
 * count and all payload words survive. Later payload UIDs are never considered by this decision.
 */
int family2ObjectFindDeferredCreateSlot_Metropolis(void)
{
    int i;
    for (i = 0; i < DEFERRED_SLOT_COUNT; ++i) {
        unsigned char *slot =
            g_family2DeferredCreateSlots_Metropolis + i * DEFERRED_SLOT_STRIDE;
        if (*(int *)(slot + DEFERRED_SLOT_UID) == 0)
            return i;
        if (*(int *)(slot + DEFERRED_SLOT_OBJECT_COUNT) > 0 &&
            family2ObjectFindByUid_Metropolis(
                *(int *)(slot + DEFERRED_SLOT_OBJECT_UIDS)) == 0) {
            *(int *)(slot + DEFERRED_SLOT_UID) = 0;
            return i;
        }
    }
    return -1;
}

/* family2ObjectDispatchPendingPackets  452 bytes / 113 instructions
 * contract : () -> void; dispatches due type-zero creates and stores due type-three payloads
 * confidence: high -- type routing, signed due gate, callback ABI, slot scan/reclaim, copy, and free paths are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : missing callbacks can spin forever; full slots abort the entire pass; payload copies are unbounded
 *
 * ## A DUE CREATE WITH NO REGISTERED CALLBACK STALLS THE DISPATCHER
 *
 * Future packets and unrelated types advance to the next node. A due type-zero packet whose class
 * has a callback is invoked and freed, but a missing callback neither advances nor frees it, so the
 * loop repeats on the same packet forever. A due type-three packet uses the first empty slot or the
 * reclaim rule above; if none exists, dispatch returns immediately with that packet and all later
 * packets queued. Its signed word count is copied without a ten-word slot bound.
 */
void family2ObjectDispatchPendingPackets_Metropolis(void)
{
    Family2PacketNode *packet = g_family2GlobalPendingPacketList_Metropolis;

    while (packet != 0) {
        unsigned char *bytes = (unsigned char *)packet;
        int type = *(int *)(bytes + PACKET_TYPE);

        if (type == 0) {
            if (g_family2CurrentTick_Metropolis < *(int *)(bytes + PACKET_TICK)) {
                packet = packet->next;
            } else {
                int callbackIndex = family2ObjectFindClassCallbackIndex_Metropolis(
                    *(int *)(bytes + PACKET_VALUE));
                if (callbackIndex >= 0) {
                    Family2CreateCallback callback =
                        *(Family2CreateCallback *)(g_family2ObjectClassCallbackTable_Metropolis +
                                                  callbackIndex * CALLBACK_STRIDE +
                                                  CALLBACK_FUNCTION);
                    callback(*(int *)(bytes + PACKET_UID),
                             *(int *)(bytes + PACKET_VALUE), packet);
                    packet = family2ObjectFreeQueuedPacket_Metropolis(
                        packet, &g_family2GlobalPendingPacketList_Metropolis);
                }
                /* Missing callback intentionally leaves `packet` unchanged. */
            }
        } else if (type == 3) {
            if (g_family2CurrentTick_Metropolis < *(int *)(bytes + PACKET_TICK)) {
                packet = packet->next;
            } else {
                int slotIndex;
                int i;
                unsigned char *slot;

                for (slotIndex = 0; slotIndex < DEFERRED_SLOT_COUNT; ++slotIndex) {
                    if (*(int *)(g_family2DeferredCreateSlots_Metropolis +
                                slotIndex * DEFERRED_SLOT_STRIDE + DEFERRED_SLOT_UID) == 0)
                        break;
                }
                if (slotIndex == DEFERRED_SLOT_COUNT) {
                    slotIndex = family2ObjectFindDeferredCreateSlot_Metropolis();
                    if (slotIndex == -1)
                        return;
                }

                slot = g_family2DeferredCreateSlots_Metropolis +
                       slotIndex * DEFERRED_SLOT_STRIDE;
                *(int *)(slot + DEFERRED_SLOT_UID) = *(int *)(bytes + PACKET_UID);
                *(int *)(slot + DEFERRED_SLOT_OBJECT_COUNT) =
                    *(int *)(bytes + PACKET_VALUE);
                for (i = 0; i < *(int *)(bytes + PACKET_VALUE); ++i) {
                    *(int *)(slot + DEFERRED_SLOT_OBJECT_UIDS + i * 4) =
                        *(int *)(bytes + PACKET_DATA + i * 4);
                }
                packet = family2ObjectFreeQueuedPacket_Metropolis(
                    packet, &g_family2GlobalPendingPacketList_Metropolis);
            }
        } else {
            packet = packet->next;
        }
    }
}
