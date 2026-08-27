/* Vehicle-weapon network-event creation and player-facing target resolution
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;
typedef struct VehicleWeaponNetEvent VehicleWeaponNetEvent;

extern VehicleWeaponNetEvent *vehicleWeaponNetEventAlloc_Metropolis(void);      /* 0x5335a8 */
extern void *vaFindPlayerByHandle_Metropolis(int handle);                       /* 0x4dfc60 */
extern void *mobyGetOwnerPlayer_Metropolis(void *moby);                         /* 0x4e0138 */
extern void *vehicleChildFindByOwner_Metropolis(void *owner);                   /* 0x52c378 */
extern void *vehicleChildFindByHandle_Metropolis(int handle);                   /* 0x52c330 */
extern unsigned int *family2ObjectFindByMoby_Metropolis(void *moby);            /* 0x530f68 */
extern void *family2ObjectFindByUid_Metropolis(int uid);                        /* 0x530f20 */
extern unsigned long long func_0x00197588(int kind);                            /* 0x197588 */
extern void metropolisRecoveredNetworkSend_0014ad08(
    int connection, int route, long long recipients,
    int packetType, int packetSize, const void *packet);
int vehicleWeaponNetEventCreate_Metropolis(
    int sourceHandle, int targetHandle, int eventType, int sendNow,
    int receivedNetId, int receivedTickOrLocalId,
    void *spawnedMoby, const Vec4 *eventVector);

extern int g_localPlayerSlot_1A5E58;             /* 0x1a5e58 */
extern int g_networkClientMode;                  /* 0x1a5fc0 */
extern unsigned char g_networkConnectionByte;   /* 0x1a6624 */
extern int g_networkRoute;                       /* 0x1a5e54 */
extern int g_family2PacketTag;                   /* 0x1a5f78 */
extern int g_vehicleWeaponEventInitialTimer;     /* 0x2412e0 */
extern int g_vehicleWeaponNetEventPacketType;    /* 0x24072c */

#define PLAYER_LOCAL_MOBY              0x2524
#define PLAYER_NET_PLAYER              0x2558
#define NET_PLAYER_DATA                0x0004
#define NET_PLAYER_DATA_UID            0x0038

#define EVENT_VECTOR                   0x0010
#define EVENT_SPAWNED_MOBY             0x0028
#define EVENT_SOURCE_MOBY              0x002C
#define EVENT_STATE_TIMER              0x0038
#define EVENT_CREATED_TICK_OR_LOCAL_ID 0x003C
#define EVENT_TARGET_PLAYER            0x0040
#define EVENT_TARGET_VEHICLE           0x0044
#define EVENT_TARGET_NET_OBJECT        0x0048
#define EVENT_SOURCE_PLAYER            0x004C
#define EVENT_TARGET_HANDLE            0x0050
#define EVENT_SOURCE_HANDLE            0x0054
#define EVENT_NET_ID                   0x0058
#define EVENT_FALLBACK_OCLASS          0x005C
#define EVENT_RESERVED                 0x0060
#define EVENT_SEND_NOW                 0x0064
#define EVENT_TYPE                     0x0034
#define EVENT_STATE                    0x0036

typedef struct VehicleWeaponCreatePacket {
    float vector[3];
    int createdTick;
    int sourceHandle;
    int targetHandle;
    int netEventId;
    unsigned char eventType;
    unsigned char unwrittenPadding[3];
} VehicleWeaponCreatePacket;

static int vehicleWeaponPlayerUid(const unsigned char *player)
{
    unsigned char *netPlayer = *(unsigned char *const *)(player + PLAYER_NET_PLAYER);
    unsigned char *netData = *(unsigned char **)(netPlayer + NET_PLAYER_DATA);
    return *(int *)(netData + NET_PLAYER_DATA_UID);
}

/* vehicleWeaponNetEventCreateForPlayer  236 bytes / 59 instructions
 * contract : (void *sourcePlayer, int eventType, void *spawnedMoby,
 *             void *targetObject, const Vec4 *eventVector) -> int netEventId
 * confidence: high
 * matchable: unlikely -- it marshals all eight integer argument registers to the core creator
 * risks    : family-two object type remains opaque
 *
 * ## TARGET HANDLE PRECEDENCE IS PLAYER, VEHICLE, FAMILY-TWO OBJECT, THEN ZERO
 *
 * A moby-owned player supplies its network uid. Otherwise a vehicle-child owner match supplies
 * the family-three handle, then a family-two object match supplies that object's first word.
 * Failure through every resolver leaves handle zero. No target pointer is required to be nonnull.
 *
 * Creation is host-only here: a negative local-player slot or nonzero client mode returns -1.
 * The core call fixes `sendNow=1`, both receive-only integers to zero, and forwards spawned moby
 * and vector through `$10/$11`, lanes absent from Ghidra's core signature.
 */
int vehicleWeaponNetEventCreateForPlayer_Metropolis(
    void *sourcePlayerPtr, int eventType, void *spawnedMoby,
    void *targetObject, const Vec4 *eventVector)
{
    unsigned char *sourcePlayer = (unsigned char *)sourcePlayerPtr;
    unsigned char *targetPlayer;
    unsigned char *targetVehicle;
    unsigned int *targetNetObject;
    int targetHandle = 0;

    if (g_localPlayerSlot_1A5E58 < 0 || g_networkClientMode != 0)
        return -1;

    targetPlayer = (unsigned char *)mobyGetOwnerPlayer_Metropolis(targetObject);
    if (targetPlayer != 0) {
        targetHandle = vehicleWeaponPlayerUid(targetPlayer);
    } else {
        targetVehicle = (unsigned char *)vehicleChildFindByOwner_Metropolis(targetObject);
        if (targetVehicle != 0) {
            targetHandle = *(int *)targetVehicle;
        } else {
            targetNetObject = family2ObjectFindByMoby_Metropolis(targetObject);
            if (targetNetObject != 0)
                targetHandle = *(int *)targetNetObject;
        }
    }

    return vehicleWeaponNetEventCreate_Metropolis(
        vehicleWeaponPlayerUid(sourcePlayer), targetHandle, eventType, 1,
        0, 0, spawnedMoby, eventVector);
}

/* vehicleWeaponNetEventCreate  544 bytes / 136 instructions
 * contract : ($4=sourceHandle, $5=targetHandle, $6=eventType, $7=sendNow,
 *             $8=receivedNetId, $9=receivedTickOrLocalId,
 *             $10=spawnedMoby, $11=eventVector) -> int netEventId
 * confidence: high
 * matchable: unlikely -- Ghidra dropped four live extended integer-register arguments
 * risks    : timer `0x2412e0` and fallback oClass 0x106d lack higher-level names
 *
 * ## SOURCE FAMILY NONZERO LEAVES THE SOURCE-PLAYER WORD UNTOUCHED
 *
 * Family-zero sources resolve player `+0x4c` and player moby `+0x2c`. Other source families skip
 * both writes. The free primitive clears source moby but not source player, so `+0x4c` can retain
 * a stale pointer when a pool record is reused for a non-player source. Target pointers do not
 * have this behavior: all three are cleared before family 0/3/2 resolution.
 *
 * ## SEND-NOW AND RECEIVED EVENTS INITIALIZE DIFFERENT HALVES
 *
 * Received (`sendNow=0`) records use caller id/tick, state one, and timer zero. Host-created
 * records use spawned moby, global initial timer and tick, state zero, and a fresh kind-one id.
 * Only host-created records send. The 32-byte packet writes XYZ and a one-byte event type but
 * leaves its final three padding bytes as stack residue.
 */
int vehicleWeaponNetEventCreate_Metropolis(
    int sourceHandle, int targetHandle, int eventType, int sendNow,
    int receivedNetId, int receivedTickOrLocalId,
    void *spawnedMoby, const Vec4 *eventVector)
{
    unsigned char *event;
    unsigned int sourceFamily;
    unsigned int targetFamily;

    if (eventType < 5)
        return -1;
    event = (unsigned char *)vehicleWeaponNetEventAlloc_Metropolis();
    if (event == 0)
        return -1;

    *(short *)(event + EVENT_TYPE) = (short)eventType;
    *(int *)(event + EVENT_SEND_NOW) = sendNow;
    if (eventVector == 0) {
        *(Vec4 *)(event + EVENT_VECTOR) = (Vec4){0.0f, 0.0f, 0.0f, 0.0f};
    } else {
        *(float *)(event + EVENT_VECTOR + 0x0) = eventVector->x;
        *(float *)(event + EVENT_VECTOR + 0x4) = eventVector->y;
        *(float *)(event + EVENT_VECTOR + 0x8) = eventVector->z;
        *(float *)(event + EVENT_VECTOR + 0xC) = 0.0f;
    }

    *(int *)(event + EVENT_SOURCE_HANDLE) = sourceHandle;
    sourceFamily = (unsigned int)sourceHandle >> 24 & 0xF;
    if (sourceFamily == 0) {
        unsigned char *sourcePlayer =
            (unsigned char *)vaFindPlayerByHandle_Metropolis(sourceHandle);
        *(unsigned char **)(event + EVENT_SOURCE_PLAYER) = sourcePlayer;
        *(void **)(event + EVENT_SOURCE_MOBY) = sourcePlayer == 0 ?
            0 : *(void **)(sourcePlayer + PLAYER_LOCAL_MOBY);
    }

    *(int *)(event + EVENT_TARGET_HANDLE) = targetHandle;
    targetFamily = (unsigned int)targetHandle >> 24 & 0xF;
    *(void **)(event + EVENT_TARGET_PLAYER) = 0;
    *(void **)(event + EVENT_TARGET_VEHICLE) = 0;
    *(void **)(event + EVENT_TARGET_NET_OBJECT) = 0;
    if (targetFamily == 0) {
        *(void **)(event + EVENT_TARGET_PLAYER) =
            vaFindPlayerByHandle_Metropolis(targetHandle);
    } else if (targetFamily == 3) {
        *(void **)(event + EVENT_TARGET_VEHICLE) =
            vehicleChildFindByHandle_Metropolis(targetHandle);
    } else if (targetFamily == 2) {
        *(void **)(event + EVENT_TARGET_NET_OBJECT) =
            family2ObjectFindByUid_Metropolis(targetHandle);
    }

    *(int *)(event + EVENT_RESERVED) = 0;
    *(int *)(event + EVENT_FALLBACK_OCLASS) = 0x106D;
    if (sendNow == 0) {
        *(int *)(event + EVENT_CREATED_TICK_OR_LOCAL_ID) = receivedTickOrLocalId;
        *(short *)(event + EVENT_STATE) = 1;
        *(int *)(event + EVENT_NET_ID) = receivedNetId;
        *(int *)(event + EVENT_STATE_TIMER) = 0;
    } else {
        VehicleWeaponCreatePacket packet;

        *(void **)(event + EVENT_SPAWNED_MOBY) = spawnedMoby;
        *(int *)(event + EVENT_STATE_TIMER) = g_vehicleWeaponEventInitialTimer;
        *(short *)(event + EVENT_STATE) = 0;
        *(int *)(event + EVENT_CREATED_TICK_OR_LOCAL_ID) = g_family2PacketTag;
        *(int *)(event + EVENT_NET_ID) = (int)func_0x00197588(1);

        if (g_networkClientMode == 0) {
            packet.vector[0] = *(float *)(event + EVENT_VECTOR + 0x0);
            packet.vector[1] = *(float *)(event + EVENT_VECTOR + 0x4);
            packet.vector[2] = *(float *)(event + EVENT_VECTOR + 0x8);
            packet.createdTick = g_family2PacketTag;
            packet.sourceHandle = sourceHandle;
            packet.targetHandle = targetHandle;
            packet.netEventId = *(int *)(event + EVENT_NET_ID);
            packet.eventType = (unsigned char)eventType;
            metropolisRecoveredNetworkSend_0014ad08(
                g_networkConnectionByte, g_networkRoute, -1,
                g_vehicleWeaponNetEventPacketType, 32, &packet);
            return *(int *)(event + EVENT_NET_ID);
        }
    }
    return *(int *)(event + EVENT_NET_ID);
}
