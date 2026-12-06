/* Family-two object release and release-packet paths (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Family2PacketNode {
    unsigned char payload[0x80];
    struct Family2PacketNode *previous;
    struct Family2PacketNode *next;
} Family2PacketNode;

extern unsigned char g_family2ObjectTable_Metropolis[];                     /* 0x337360 */
extern int g_family2CurrentTick_Metropolis;                                  /* 0x1a5f78 */
extern Family2PacketNode *family2ObjectAllocOutgoingPacket_Metropolis(void); /* 0x531000 */
extern Family2PacketNode *family2ObjectFreeQueuedPacket_Metropolis(
    Family2PacketNode *packet, Family2PacketNode **listHead);                 /* 0x531110 */
extern int family2ObjectBuildPacketHeader_Metropolis(
    int type, int uid, int tick, int value, unsigned char *packet);          /* 0x530fc8 */
extern int family2MobyGetLocalStateLatch_Metropolis(unsigned char *moby);    /* 0x530cf0 */
extern int family2ObjectUnregisterActiveActorTarget_Metropolis(int uid);     /* 0x52f8f0 */
extern void family2ObjectNoopMaintenance_Metropolis(void);                   /* 0x531168 */
extern void family2ObjectQueueReleasePacket_Metropolis(int uid);             /* 0x531470 */

#define FAMILY2_OBJECT_COUNT      50
#define FAMILY2_OBJECT_STRIDE     0x44
#define FAMILY2_OBJECT_UID        0x00
#define FAMILY2_OBJECT_MOBY       0x1C
#define FAMILY2_OBJECT_ACTIVE     0x31
#define MOBY_GUBER                0x90
#define GUBER_UID                 0x00
#define GUBER_QUEUED_FLAG         0x31
#define GUBER_QUEUED_PACKET_HEAD 0x38

/* family2ObjectReleaseForMoby  104 bytes / 26 instructions
 * contract : (moby) -> released uid, or minus one when no active record matches
 * confidence: high -- 50-entry scan, active gate, clear-before-queue order, call, and return reload are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : record's moby pointer and remaining fields are deliberately left stale
 *
 * ## ACTIVE IS CLEARED BEFORE RELEASE-PACKET ALLOCATION
 *
 * The first active record with matching moby has only byte +0x31 cleared. Retail then queues a
 * type-two release packet and returns the record UID. Allocation failure does not restore active,
 * so the object can disappear locally without a corresponding outgoing packet.
 */
int family2ObjectReleaseForMoby_Metropolis(void *moby)
{
    int i;
    for (i = 0; i < FAMILY2_OBJECT_COUNT; ++i) {
        unsigned char *record =
            g_family2ObjectTable_Metropolis + i * FAMILY2_OBJECT_STRIDE;
        if (*(unsigned char *)(record + FAMILY2_OBJECT_ACTIVE) == 1 &&
            *(void **)(record + FAMILY2_OBJECT_MOBY) == moby) {
            int uid = *(int *)(record + FAMILY2_OBJECT_UID);
            *(unsigned char *)(record + FAMILY2_OBJECT_ACTIVE) = 0;
            family2ObjectQueueReleasePacket_Metropolis(uid);
            return *(int *)(record + FAMILY2_OBJECT_UID);
        }
    }
    return -1;
}

/* family2ObjectReleaseForMobyAndQueuePacket  180 bytes / 45 instructions
 * contract : (moby) -> void; optionally emits release, drains guber queue, unregisters target
 * confidence: high -- early null dereference, local-latch allocation gate, drain loop, byte clear, and calls are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : allocation failure abandons all later cleanup; null guber is dereferenced before its guard
 *
 * ## FAILURE TO ALLOCATE A LOCAL RELEASE PACKET ABORTS CLEANUP
 *
 * Retail reads UID through `moby->guber` before checking that pointer. For a locally latched moby,
 * outgoing allocation failure returns immediately: queued packets remain attached, the queued
 * flag stays set, and active-target unregister is skipped. Otherwise every packet from guber +0x38
 * is returned to the queued pool, byte +0x31 is cleared, UID is unregistered, and the no-op hook runs.
 */
void family2ObjectReleaseForMobyAndQueuePacket_Metropolis(unsigned char *moby)
{
    unsigned char *guber = *(unsigned char **)(moby + MOBY_GUBER);
    int uid = *(int *)(guber + GUBER_UID); /* Retail dereferences before the null guard. */

    if (family2MobyGetLocalStateLatch_Metropolis(moby)) {
        Family2PacketNode *packet = family2ObjectAllocOutgoingPacket_Metropolis();
        if (packet == 0)
            return;
        *(int *)packet = family2ObjectBuildPacketHeader_Metropolis(
            2, uid, g_family2CurrentTick_Metropolis, uid,
            (unsigned char *)packet);
    }

    if (guber != 0) {
        Family2PacketNode **head =
            (Family2PacketNode **)(guber + GUBER_QUEUED_PACKET_HEAD);
        Family2PacketNode *packet = *head;
        while (packet != 0)
            packet = family2ObjectFreeQueuedPacket_Metropolis(packet, head);
        *(unsigned char *)(guber + GUBER_QUEUED_FLAG) = 0;
    }
    family2ObjectUnregisterActiveActorTarget_Metropolis(uid);
    family2ObjectNoopMaintenance_Metropolis();
}

/* family2ObjectQueueReleasePacket  84 bytes / 21 instructions
 * contract : (uid) -> void; queues type-two packet when an outgoing node is available
 * confidence: high -- allocation gate, five packet-header lanes, word-zero store, and exits are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : allocation failure is silent and has no retry path here
 */
void family2ObjectQueueReleasePacket_Metropolis(int uid)
{
    Family2PacketNode *packet = family2ObjectAllocOutgoingPacket_Metropolis();
    if (packet != 0) {
        *(int *)packet = family2ObjectBuildPacketHeader_Metropolis(
            2, uid, g_family2CurrentTick_Metropolis, uid,
            (unsigned char *)packet);
    }
}
