/* Small family/player/vehicle/moby network packet receivers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <stdint.h>

typedef struct NetworkFamily2PacketNode {
    unsigned char payload[0x80];
    struct NetworkFamily2PacketNode *previous;
    struct NetworkFamily2PacketNode *next;
} NetworkFamily2PacketNode;

typedef struct VehicleWeaponReceivePacket {
    float vector[3];
    int createdTick;
    int sourceHandle;
    int targetHandle;
    int netEventId;
    unsigned char eventType;
    unsigned char padding[3];
} VehicleWeaponReceivePacket;

extern unsigned int g_family2ReceivedPacketCount_Metropolis; /* 0x2495f0 */
extern NetworkFamily2PacketNode *g_family2GlobalPendingPacketList_Metropolis; /* 0x2495e4 */
extern unsigned char g_obfStoreA[];                         /* 0x3b6fe0 */
extern Moby *vaBEGIN_MOBY_PTR_Metropolis;                   /* 0x2485dc */

extern void *family2ObjectFindByUid_Metropolis(int uid);
extern void family2ObjectApplyOwnerMigrationPacket_Metropolis(
    unsigned char *packet);
extern NetworkFamily2PacketNode *family2ObjectAllocQueuedPacket_Metropolis(
    NetworkFamily2PacketNode **listHead);
extern void family2ObjectRemovePendingCreatePacket_Metropolis(int uid);
extern void func_0x0011d380(
    void *destination, const void *source, int bytes);
extern void *vaGetPlayerBySlot_Metropolis(unsigned int playerSlot);
extern void memCopy_Metropolis(
    void *destination, const void *source, int bytes);
extern void mineShotHandleVehicleWeaponEvent0d_Metropolis(void *packet);
extern int vehicleWeaponNetEventCreate_Metropolis(
    int sourceHandle, int targetHandle, int eventType, int sendNow,
    int receivedNetId, int receivedTickOrLocalId,
    void *spawnedMoby, const float *eventVector);

/* networkReceiveFamily2ObjectPacket_Metropolis  56 instructions
 * contract : count and route one family-two packet to migration, object/global
 *            queues, or pending-create cancellation; return its live length word
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet length is trusted by the queue copy; object/list pointers and
 *            type/uid fields are unchecked; returned length is reread after calls
 *
 * ## TYPE SIX MIGRATES DIRECTLY; ONLY MISSING TYPE ZERO/THREE USE THE GLOBAL QUEUE
 */
int networkReceiveFamily2ObjectPacket_Metropolis(
    void *unused0, void *unused1, int unusedSourceClient,
    unsigned char *packet)
{
    void *object;
    NetworkFamily2PacketNode **listHead = 0;
    NetworkFamily2PacketNode *queued = 0;
    int type;

    (void)unused0;
    (void)unused1;
    (void)unusedSourceClient;
    ++g_family2ReceivedPacketCount_Metropolis;
    object = family2ObjectFindByUid_Metropolis(*(int *)(packet + 0x0C));
    type = *(int *)(packet + 0x08);
    if (type == 6) {
        family2ObjectApplyOwnerMigrationPacket_Metropolis(packet);
        return *(int *)(packet + 0);
    }

    if (object != 0) {
        listHead = (NetworkFamily2PacketNode **)(
            (unsigned char *)object + 0x38);
    } else if (type == 0 || type == 3) {
        listHead = &g_family2GlobalPendingPacketList_Metropolis;
    }
    if (listHead != 0)
        queued = family2ObjectAllocQueuedPacket_Metropolis(listHead);

    if (queued != 0) {
        func_0x0011d380(queued, packet, *(int *)(packet + 0));
    } else if (type == 2 && object == 0) {
        family2ObjectRemovePendingCreatePacket_Metropolis(
            *(int *)(packet + 0x0C));
    }
    return *(int *)(packet + 0);
}

/* networkReceivePlayerState1cPacket_Metropolis  60 instructions
 * contract : accept a 0x1c-byte player-state packet only for a resolved online
 *            player whose guarded state is not 0x92; always return 0x1c
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : packet/player storage are trusted; guarded gather uses the live field
 *            address and marker with no integrity check beyond decoding
 *
 * ## PACKET IS A3; SLOT IS BYTE ZERO; DESTINATION IS PLAYER +0X255C
 */
int networkReceivePlayerState1cPacket_Metropolis(
    void *unused0, void *unused1, int unusedSourceClient,
    const unsigned char *packet)
{
    unsigned char *player;
    unsigned int guardedState = 0;
    int accept = 0;

    (void)unused0;
    (void)unused1;
    (void)unusedSourceClient;
    player = (unsigned char *)vaGetPlayerBySlot_Metropolis(packet[0]);
    if (player != 0) {
        unsigned char *field = player + 0x19E4;
        unsigned int marker = *field;

        if (marker != 0) {
            union {
                unsigned char bytes[8];
                unsigned int words[2];
            } gathered;
            unsigned int address = (unsigned int)(uintptr_t)field;
            unsigned int row = (address - marker) & 7u;
            unsigned int key;
            int index;

            for (index = 0; index < 8; ++index) {
                gathered.bytes[index] = g_obfStoreA[
                    (((row + index * 5u) & 7u) * 255u) + marker + 1u];
            }
            key = gathered.words[0] ^ address;
            guardedState = gathered.words[1] ^ key;
        }
    }
    if (player != 0 && guardedState != 0x92u) {
        unsigned char *netPlayer = *(unsigned char **)(player + 0x2558);

        if (netPlayer != 0 && *(void **)(netPlayer + 4) != 0)
            accept = 1;
    }
    if (accept)
        memCopy_Metropolis(player + 0x255C, packet, 0x1C);
    return 0x1C;
}

/* networkReceiveVehicleWeaponNetEventPacket_Metropolis  26 instructions
 * contract : snapshot a 32-byte event; dispatch type 0x0d to mine handling and
 *            rebuild every other event as a received eight-lane vehicle event
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : all packet fields are trusted after the fixed-size snapshot
 *
 * ## GHIDRA DROPPED RECEIVED ID/TICK, NULL MOBY, AND VECTOR FROM THE EIGHT-ARG CALL
 */
int networkReceiveVehicleWeaponNetEventPacket_Metropolis(
    void *unused0, void *unused1, int unusedSourceClient,
    const void *packet)
{
    VehicleWeaponReceivePacket copy;

    (void)unused0;
    (void)unused1;
    (void)unusedSourceClient;
    memCopy_Metropolis(&copy, packet, 0x20);
    if (copy.eventType == 0x0D) {
        mineShotHandleVehicleWeaponEvent0d_Metropolis(&copy);
    } else {
        (void)vehicleWeaponNetEventCreate_Metropolis(
            copy.sourceHandle, copy.targetHandle, copy.eventType, 0,
            copy.netEventId, copy.createdTick, 0, copy.vector);
    }
    return 0x20;
}

/* networkReceiveMobyPVarWordPacket_Metropolis  30 instructions
 * contract : snapshot slot/value words and install value only into a live moby's
 *            nonnull pvar whose first word is still -1; always return eight
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : nonnegative slot has no upper bound; pvar first word is protocol-owned
 *
 * ## NEGATIVE SLOT, NULL COMPUTED MOBY, DEAD STATE, NULL PVAR, OR NON--1 ALL NO-OP
 */
int networkReceiveMobyPVarWordPacket_Metropolis(
    void *unused0, void *unused1, int unusedSourceClient,
    const void *packet)
{
    int copy[2];

    (void)unused0;
    (void)unused1;
    (void)unusedSourceClient;
    memCopy_Metropolis(copy, packet, 8);
    if (copy[0] >= 0) {
        Moby *moby = (Moby *)((unsigned char *)vaBEGIN_MOBY_PTR_Metropolis +
            copy[0] * 0x100);

        if (moby != 0 && (unsigned char)moby->state != 0xFEu &&
            (unsigned char)moby->state != 0xFDu && moby->pVar != 0 &&
            *(int *)moby->pVar == -1) {
            *(int *)moby->pVar = copy[1];
        }
    }
    return 8;
}
