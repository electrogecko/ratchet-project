/* Family-two owner migration packet paths (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Family2PacketNode {
    unsigned char payload[0x80];
    struct Family2PacketNode *previous;
    struct Family2PacketNode *next;
} Family2PacketNode;

extern unsigned char g_family2ObjectTable_Metropolis[];                         /* 0x337360 */
extern int g_family2LocalOwnerHost_Metropolis;                                  /* 0x1a5e58 */
extern int g_family2CurrentTick_Metropolis;                                     /* 0x1a5f78 */
extern Family2PacketNode *family2ObjectAllocOutgoingPacket_Metropolis(void);    /* 0x531000 */
extern int family2ObjectBuildPacketHeader_Metropolis(
    int type, int uid, int tick, int value, unsigned char *packet);             /* 0x530fc8 */
extern unsigned char *family2ObjectFindByUid_Metropolis(int uid);               /* 0x530f20 */
extern int family2HostShouldMigrateToLocal_Metropolis(int host);                /* 0x531a80 */

#define FAMILY2_OBJECT_COUNT       50
#define FAMILY2_OBJECT_STRIDE      0x44
#define FAMILY2_OBJECT_UID         0x00
#define FAMILY2_OBJECT_LOCAL_LATCH 0x30
#define FAMILY2_OBJECT_ACTIVE      0x31
#define FAMILY2_OBJECT_OWNER       0x3C
#define FAMILY2_OBJECT_OWNER_TICK  0x40

#define PACKET_TYPE                0x08
#define PACKET_UID                 0x0C
#define PACKET_TICK                0x10
#define PACKET_VALUE               0x14

/* family2ObjectQueueOwnerMigrationPacket  88 bytes / 22 instructions
 * contract : (uid) -> void; queues a type-six owner packet when allocation succeeds
 * confidence: high -- allocation gate, header arguments, hidden packet lane, and result store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : allocation failure is silent and leaves the already-migrated local record unchanged
 */
void family2ObjectQueueOwnerMigrationPacket_Metropolis(int uid)
{
    Family2PacketNode *packet = family2ObjectAllocOutgoingPacket_Metropolis();
    if (packet != 0) {
        *(int *)packet = family2ObjectBuildPacketHeader_Metropolis(
            6, uid, g_family2CurrentTick_Metropolis,
            g_family2LocalOwnerHost_Metropolis, (unsigned char *)packet);
    }
}

/* family2ObjectMigrateAbandonedOwners  156 bytes / 39 instructions
 * contract : () -> void; claims every active object whose absent owner resolves to local
 * confidence: high -- 50-record bound, exact active gate, predicate, store order, and queue call are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : state changes precede allocation and the owner tick is not advanced here
 *
 * ## LOCAL CLAIM PRECEDES PACKET ALLOCATION
 *
 * Every active record whose successor election chooses local has latch +0x30 set to one and owner
 * +0x3c replaced before its type-six packet is queued. Allocation failure leaves that local claim
 * in place without notifying peers. The record's existing owner tick at +0x40 is deliberately kept.
 */
void family2ObjectMigrateAbandonedOwners_Metropolis(void)
{
    int i;
    for (i = 0; i < FAMILY2_OBJECT_COUNT; ++i) {
        unsigned char *record =
            g_family2ObjectTable_Metropolis + i * FAMILY2_OBJECT_STRIDE;
        if (*(unsigned char *)(record + FAMILY2_OBJECT_ACTIVE) == 1 &&
            family2HostShouldMigrateToLocal_Metropolis(
                *(int *)(record + FAMILY2_OBJECT_OWNER))) {
            *(unsigned char *)(record + FAMILY2_OBJECT_LOCAL_LATCH) = 1;
            *(int *)(record + FAMILY2_OBJECT_OWNER) =
                g_family2LocalOwnerHost_Metropolis;
            family2ObjectQueueOwnerMigrationPacket_Metropolis(
                *(int *)(record + FAMILY2_OBJECT_UID));
        }
    }
}

/* family2ObjectApplyOwnerMigrationPacket  160 bytes / 40 instructions
 * contract : (packet) -> void; applies a type-six owner claim under signed tick/host arbitration
 * confidence: high -- type gate, lookup, signed comparisons, tie break, latch, and tick stores are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : accepting a remote owner never clears a previously set local latch
 *
 * ## EQUAL-TICK OWNER CLAIMS ARE WON BY THE LOWER SIGNED HOST ID
 *
 * A newer signed tick always replaces the owner. An older tick is ignored; at an equal tick only a
 * numerically lower signed owner replaces the current one. Accepted local ownership sets latch
 * +0x30, but accepted remote ownership leaves that byte untouched. Every accepted claim stores its
 * packet tick at +0x40, including the equal-tick tie-break case.
 */
void family2ObjectApplyOwnerMigrationPacket_Metropolis(unsigned char *packet)
{
    unsigned char *record;
    int newOwner;
    int packetTick;
    int currentTick;

    if (*(int *)(packet + PACKET_TYPE) != 6)
        return;

    newOwner = *(int *)(packet + PACKET_VALUE);
    packetTick = *(int *)(packet + PACKET_TICK);
    record = family2ObjectFindByUid_Metropolis(*(int *)(packet + PACKET_UID));
    if (record == 0)
        return;

    currentTick = *(int *)(record + FAMILY2_OBJECT_OWNER_TICK);
    if (currentTick < packetTick) {
        *(int *)(record + FAMILY2_OBJECT_OWNER) = newOwner;
    } else {
        int currentOwner;
        if (currentTick != packetTick)
            return;
        currentOwner = *(int *)(record + FAMILY2_OBJECT_OWNER);
        if (currentOwner == newOwner || currentOwner < newOwner)
            return;
        *(int *)(record + FAMILY2_OBJECT_OWNER) = newOwner;
    }

    if (newOwner == g_family2LocalOwnerHost_Metropolis)
        *(unsigned char *)(record + FAMILY2_OBJECT_LOCAL_LATCH) = 1;
    *(int *)(record + FAMILY2_OBJECT_OWNER_TICK) = packetTick;
}
