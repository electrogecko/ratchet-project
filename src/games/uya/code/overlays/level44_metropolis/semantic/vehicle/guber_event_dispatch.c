/* Vehicle-child Guber event dispatcher
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct VehicleChild VehicleChild;

extern void guberEventReadBytes_Metropolis(void *event, void *dst, int bytes);  /* 0x526870 */
extern void *vaFindPlayerByHandle_Metropolis(int handle);                     /* 0x4dfc60 */
extern VehicleChild *vehicleChildFindByHandle_Metropolis(int handle);          /* 0x52c330 */
extern void vehicleChildQueueGuberEvent_Metropolis(
    VehicleChild *child, int payloadWord, int eventId, int recipientOrRoute);   /* 0x52af60 */
extern void vehicleChildClearPendingSeatRequests_Metropolis(
    int requestState, int childHandle);                                         /* 0x52b660 */
extern void vehicleChildAttachPilot_Metropolis(VehicleChild *child, void *player); /* 0x52b298 */
extern void vehicleChildAttachPassenger_Metropolis(
    VehicleChild *child, void *player);                                         /* 0x52b018 */
extern void vehicleChildDetachPilot_Metropolis(
    VehicleChild *child, void *player, int mode);                               /* 0x52b458 */
extern void vehicleChildDetachPassenger_Metropolis(
    VehicleChild *child, void *player, int mode);                               /* 0x52b140 */
extern int playerDecodeStateMarker_Metropolis(unsigned char *marker);         /* semantic helper */
extern void cameraRequestProjectionScaleTransition_Metropolis(
    float f12, float f13, float f14, float f15,
    int localPlayerIndex, int ticks, int mode);                                 /* 0x439ce8 */

extern int vehicleChildPoolCount_Metropolis;           /* 0x246378 */
extern unsigned char vehicleChildPool_Metropolis[];    /* 0x333ec0 */
extern unsigned char vehicleChildRegisteredCallbacks_Metropolis[]; /* 0x3372c8 */
extern int g_family2PacketTag;                         /* 0x1a5f78 */
extern int g_vehicleRespawnDelay;                      /* 0x246384 */
extern int g_vehicleEventRecipientOrRoute;             /* 0x1a5fbc */

#define VEHICLE_CHILD_STRIDE        0x0340
#define VEHICLE_OWNER               0x02D0
#define VEHICLE_PILOT               0x02D8
#define VEHICLE_PASSENGER           0x02DC
#define VEHICLE_STATE_TIMER         0x02E8
#define VEHICLE_FLAGS               0x02F8
#define VEHICLE_SLOT                0x02FC
#define VEHICLE_OWNER_UID           0x0304
#define VEHICLE_HEALTH              0x0308
#define VEHICLE_PILOT_COOLDOWN      0x031C
#define VEHICLE_PASSENGER_COOLDOWN  0x0320

#define CALLBACK_STRIDE             0x001C
#define CALLBACK_PILOT              0x0018

#define MOBY_SUBSTATE               0x00BC

#define PLAYER_PRIMARY_STATE        0x19E4
#define PLAYER_SECONDARY_STATE      0x19E6
#define PLAYER_IS_LOCAL             0x1A14
#define PLAYER_EFFECT_ANCHOR        0x2530
#define PLAYER_NET_PLAYER           0x2558
#define PLAYER_VEHICLE_ROLE         0x254C
#define PLAYER_LOCAL_INDEX          0x24C9
#define PLAYER_STATE_FLOAT          0x2476

static float vehicleEventDecodeStateFloat(unsigned char *player)
{
    union { unsigned int bits; float value; } decoded;
    decoded.bits = (unsigned int)playerDecodeStateMarker_Metropolis(
        player + PLAYER_STATE_FLOAT);
    return decoded.value;
}

static int vehicleEventAnchorGuardIsActive(unsigned char *player)
{
    unsigned char *anchor = *(unsigned char **)(player + PLAYER_EFFECT_ANCHOR);
    return anchor != 0 && anchor[0x27B] != 0
        && playerDecodeStateMarker_Metropolis(player + PLAYER_PRIMARY_STATE) == 49;
}

static int vehicleEventSeatRequestAllowed(
    unsigned char *player, int passengerRequest)
{
    int role = *(int *)(player + PLAYER_VEHICLE_ROLE);

    if (playerDecodeStateMarker_Metropolis(player + PLAYER_SECONDARY_STATE) == 20)
        return 0;
    if (!(vehicleEventDecodeStateFloat(player) > 0.0f))
        return 0;
    if (vehicleEventAnchorGuardIsActive(player))
        return 0;
    if (passengerRequest)
        return (unsigned int)(role - 2) < 2;
    return role == 1 || role == 4;
}

/* vehicleChildHandleGuberEvent  2192 bytes / 548 instructions
 * contract : (int unusedMessageId, void *event) -> int unspecified callback residue
 * confidence: high
 * matchable: unlikely -- sixteen-way jump table and five inlined obfuscated decoders
 * risks    : the retail return register carries branch/callback residue; callers treat it as void
 *
 * ## EVENT LOW NIBBLE IS THE COMPLETE DISPATCH KEY
 *
 * Every event first reads one four-byte payload, resolves it as a player handle, and reads target
 * child handle from event `+0x08`. IDs 0/1 request pilot/passenger and install 300-tick cooldowns;
 * 2/3 approve and attach; 4/5 detach; 10/11 validate requests and answer with approval 2/3 or
 * rejection 12/13; 12/13 clear cooldowns. Several paths intentionally dereference a failed child
 * lookup before testing it, matching retail's trusted-event assumption.
 *
 * IDs 6/7 schedule and enter substate nine; 14 enters substate eleven for 180 ticks. ID 9 binds
 * the network handle by scanning owner UID. ID 15 treats payload as unsigned, converts it to float,
 * and only lowers health; callback slot `+0x18` runs before the write. ID 8 is a no-op/default.
 *
 * This semantic version returns zero on paths where retail merely leaks jump-table, pointer, or
 * callback residue through `$v0`. No observed caller consumes that residue; all state mutations,
 * cooldowns, queue routes, and meaningful early-rejection return values are preserved.
 */
int vehicleChildHandleGuberEvent_Metropolis(
    int unusedMessageId, void *eventPtr)
{
    unsigned char *event = (unsigned char *)eventPtr;
    int childHandle = *(int *)(event + 0x08);
    unsigned int payload;
    unsigned char *player;
    VehicleChild *childPtr;
    unsigned char *child;
    unsigned char *owner;
    unsigned int eventId;

    (void)unusedMessageId;
    guberEventReadBytes_Metropolis(event, &payload, 4);
    player = (unsigned char *)vaFindPlayerByHandle_Metropolis((int)payload);
    eventId = *(unsigned int *)event & 0xF;

    switch (eventId) {
    case 0:
    case 1:
        if (player == 0)
            return 0;
        childPtr = vehicleChildFindByHandle_Metropolis(childHandle);
        child = (unsigned char *)childPtr;
        if (eventId == 0) {
            if (*(int *)(child + VEHICLE_PILOT_COOLDOWN) > 0)
                return *(int *)(child + VEHICLE_PILOT_COOLDOWN);
            if (*(void **)(child + VEHICLE_PILOT) != 0)
                return (int)*(void **)(child + VEHICLE_PILOT);
            *(int *)(child + VEHICLE_PILOT_COOLDOWN) = 300;
        } else {
            if (*(int *)(child + VEHICLE_PASSENGER_COOLDOWN) > 0)
                return *(int *)(child + VEHICLE_PASSENGER_COOLDOWN);
            if (*(void **)(child + VEHICLE_PASSENGER) != 0)
                return (int)*(void **)(child + VEHICLE_PASSENGER);
            *(int *)(child + VEHICLE_PASSENGER_COOLDOWN) = 300;
        }
        vehicleChildQueueGuberEvent_Metropolis(
            childPtr, (int)payload, eventId == 0 ? 10 : 11,
            **(int **)(player + PLAYER_NET_PLAYER));
        return 0;

    case 2:
        if (player == 0)
            return 0;
        vehicleChildClearPendingSeatRequests_Metropolis(1, childHandle);
        childPtr = vehicleChildFindByHandle_Metropolis(childHandle);
        child = (unsigned char *)childPtr;
        *(int *)(child + VEHICLE_PILOT_COOLDOWN) = 0;
        if (childPtr == 0 || *(void **)(child + VEHICLE_PILOT) != 0)
            return childPtr == 0 ? 0 : (int)*(void **)(child + VEHICLE_PILOT);
        if (*(void **)(child + VEHICLE_PASSENGER) == player)
            vehicleChildDetachPassenger_Metropolis(childPtr, player, 0);
        vehicleChildAttachPilot_Metropolis(childPtr, player);
        return 0;

    case 3:
        if (player == 0)
            return 0;
        vehicleChildClearPendingSeatRequests_Metropolis(2, childHandle);
        childPtr = vehicleChildFindByHandle_Metropolis(childHandle);
        child = (unsigned char *)childPtr;
        *(int *)(child + VEHICLE_PASSENGER_COOLDOWN) = 0;
        if (childPtr == 0 || *(void **)(child + VEHICLE_PASSENGER) != 0)
            return childPtr == 0 ? 0 : (int)*(void **)(child + VEHICLE_PASSENGER);
        if (*(void **)(child + VEHICLE_PILOT) == player) {
            if (player[PLAYER_IS_LOCAL] != 0) {
                cameraRequestProjectionScaleTransition_Metropolis(
                    1.109999f, 0.005f, 0.2f, 0.0f,
                    player[PLAYER_LOCAL_INDEX], 30, 3);
                *(unsigned int *)(child + VEHICLE_FLAGS) |= 2;
            }
            vehicleChildDetachPilot_Metropolis(childPtr, player, 0);
        }
        vehicleChildAttachPassenger_Metropolis(childPtr, player);
        return 0;

    case 4:
        childPtr = vehicleChildFindByHandle_Metropolis(childHandle);
        if (childPtr != 0)
            vehicleChildDetachPilot_Metropolis(childPtr, player, 0);
        return (int)childPtr;
    case 5:
        childPtr = vehicleChildFindByHandle_Metropolis(childHandle);
        if (childPtr != 0)
            vehicleChildDetachPassenger_Metropolis(childPtr, player, 0);
        return (int)childPtr;

    case 6:
        childPtr = vehicleChildFindByHandle_Metropolis(childHandle);
        child = (unsigned char *)childPtr;
        owner = *(unsigned char **)(child + VEHICLE_OWNER);
        if (owner[MOBY_SUBSTATE] != 0)
            return (int)owner;
        vehicleChildQueueGuberEvent_Metropolis(
            childPtr, g_family2PacketTag + g_vehicleRespawnDelay, 7, -1);
        return (int)owner;
    case 7:
        childPtr = vehicleChildFindByHandle_Metropolis(childHandle);
        child = (unsigned char *)childPtr;
        owner = *(unsigned char **)(child + VEHICLE_OWNER);
        if (owner[MOBY_SUBSTATE] != 0)
            return owner[MOBY_SUBSTATE];
        owner[MOBY_SUBSTATE] = 9;
        *(int *)(child + VEHICLE_STATE_TIMER) = (int)payload;
        return 9;

    case 8:
        return 0;
    case 9: {
        int i;
        for (i = 0; i < vehicleChildPoolCount_Metropolis; ++i) {
            child = vehicleChildPool_Metropolis + i * VEHICLE_CHILD_STRIDE;
            if (*(short *)(child + VEHICLE_OWNER_UID) == (int)payload) {
                *(int *)child = childHandle;
                break;
            }
        }
        return 0;
    }

    case 10:
    case 11:
        if (eventId == 11 && player == 0)
            return 0;
        childPtr = vehicleChildFindByHandle_Metropolis(childHandle);
        child = (unsigned char *)childPtr;
        if (vehicleEventSeatRequestAllowed(player, eventId == 11)
            && *(void **)(child + (eventId == 10 ? VEHICLE_PILOT : VEHICLE_PASSENGER)) == 0) {
            vehicleChildQueueGuberEvent_Metropolis(
                childPtr, (int)payload, eventId == 10 ? 2 : 3, -1);
        } else {
            vehicleChildQueueGuberEvent_Metropolis(
                childPtr, (int)payload, eventId == 10 ? 12 : 13,
                g_vehicleEventRecipientOrRoute);
        }
        return 0;

    case 12:
        vehicleChildClearPendingSeatRequests_Metropolis(1, childHandle);
        child = (unsigned char *)vehicleChildFindByHandle_Metropolis(childHandle);
        *(int *)(child + VEHICLE_PILOT_COOLDOWN) = 0;
        return (int)child;
    case 13:
        vehicleChildClearPendingSeatRequests_Metropolis(2, childHandle);
        child = (unsigned char *)vehicleChildFindByHandle_Metropolis(childHandle);
        *(int *)(child + VEHICLE_PASSENGER_COOLDOWN) = 0;
        return (int)child;

    case 14:
        childPtr = vehicleChildFindByHandle_Metropolis(childHandle);
        child = (unsigned char *)childPtr;
        owner = *(unsigned char **)(child + VEHICLE_OWNER);
        if (owner[MOBY_SUBSTATE] != 0)
            return owner[MOBY_SUBSTATE];
        owner[MOBY_SUBSTATE] = 11;
        *(int *)(child + VEHICLE_STATE_TIMER) = 180;
        return 11;

    case 15: {
        float requestedHealth = (float)payload;
        short slot;
        unsigned char *callbacks;
        void (*pilotCallback)(void *);

        childPtr = vehicleChildFindByHandle_Metropolis(childHandle);
        child = (unsigned char *)childPtr;
        if (!(requestedHealth < *(float *)(child + VEHICLE_HEALTH)))
            return 0;
        slot = *(short *)(child + VEHICLE_SLOT);
        callbacks = vehicleChildRegisteredCallbacks_Metropolis + slot * CALLBACK_STRIDE;
        pilotCallback = *(void (**)(void *))(callbacks + CALLBACK_PILOT);
        if (pilotCallback != 0)
            pilotCallback(*(void **)(child + VEHICLE_OWNER));
        *(float *)(child + VEHICLE_HEALTH) = requestedHealth;
        return 0;
    }
    }
    return 0;
}
