/* Vehicle-child record spawn and occupant attachment
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;
typedef struct VehicleChild VehicleChild;

extern int vaGetLocalPlayerIndexForPlayer_Metropolis(void *player);            /* 0x4dfc18 */
extern void playerSoundSilencePatternGroup_Metropolis(int group, void *context); /* 0x439120 */
extern int playerStateEventBitIsSet_Metropolis(void *player, int eventId);     /* 0x50c610 */
extern void playerQueueStateEventNotification_Metropolis(
    void *player, int eventId);                                                 /* 0x50c718 */
extern void drInitVars_Metropolis(
    void *history, const Vec4 *position, int nowTicks);                          /* 0x4e2990 */

extern int vehicleChildPoolCount_Metropolis;           /* 0x246378 */
extern unsigned char vehicleChildPool_Metropolis[];    /* 0x333ec0 */
extern unsigned char vehicleChildGuberCallbackTable_Metropolis[]; /* 0x2463a0 */
extern unsigned char vehicleChildConfigTable_Metropolis[];        /* 0x3c9fc0 */
extern int g_family2PacketTag;                         /* 0x1a5f78 */

#define VEHICLE_CHILD_STRIDE       0x0340
#define VEHICLE_HISTORY            0x0020
#define VEHICLE_CONFIG             0x0110
#define VEHICLE_SYNCED_POSITION    0x01F0
#define VEHICLE_SYNCED_ROTATION    0x0200
#define VEHICLE_TARGET_POSITION    0x0230
#define VEHICLE_TARGET_ROTATION    0x0240
#define VEHICLE_INITIAL_POSITION   0x0250
#define VEHICLE_INITIAL_ROTATION   0x0260
#define VEHICLE_APPLIED_POSITION   0x0290
#define VEHICLE_APPLIED_ROTATION   0x02A0
#define VEHICLE_BLEND_START_POS    0x02B0
#define VEHICLE_BLEND_DELTA        0x02C0
#define VEHICLE_OWNER              0x02D0
#define VEHICLE_PILOT              0x02D8
#define VEHICLE_PASSENGER          0x02DC
#define VEHICLE_BLEND_START_TIME   0x02E0
#define VEHICLE_RESURRECT_TIME     0x02F4
#define VEHICLE_FLAGS              0x02F8
#define VEHICLE_SLOT               0x02FC
#define VEHICLE_OWNER_UID          0x0304
#define VEHICLE_SCALE              0x0314
#define VEHICLE_BLEND_TIMER        0x0318

#define MOBY_POSITION              0x0010
#define MOBY_ROTATION              0x00F0
#define MOBY_UID                   0x00B2
#define MOBY_PARENT                0x00B8
#define MOBY_TRIGGERS              0x00BE
#define MOBY_OCLASS                0x00AA
#define MOBY_COLL_DATA             0x0098

#define PLAYER_VTABLE              0x0014
#define PLAYER_DEATH_REQUEST_MODE  0x1A0A
#define PLAYER_LOCAL_MOBY          0x2524
#define PLAYER_ACTIVE_VEHICLE      0x2528
#define PLAYER_PENDING_VEHICLE     0x252C
#define PLAYER_SOUND_CONTEXT       0x2534
#define PLAYER_TEAM                0x2548
#define PLAYER_VEHICLE_ROLE        0x254C

static void vehicleSetPlayerState49(unsigned char *player)
{
    unsigned char *vtable = *(unsigned char **)(player + PLAYER_VTABLE);
    void (*setState)(void *, int, int, int, int) =
        *(void (**)(void *, int, int, int, int))(vtable + 0x34);
    setState(player, 49, 1, 0, 1);
}

static void vehicleApplyOccupantTeamTriggers(
    unsigned char *owner, int team)
{
    if (team == 0) {
        owner[MOBY_TRIGGERS] |= 0x10;
        owner[MOBY_TRIGGERS] &= 0xF7;
    } else if (team == 1) {
        owner[MOBY_TRIGGERS] |= 0x08;
        owner[MOBY_TRIGGERS] &= 0xEF;
    }
}

/* vehicleChildSpawn  260 bytes / 65 instructions
 * contract : ($4=slot, $5=owner, $6=unused, $7=resurrectTimeTotal,
 *             $8=flags, $f12=scale) -> VehicleChild *
 * confidence: high
 * matchable: unlikely -- Ghidra dropped `$8` and falsely assigned `$6` a stored field
 * risks    : config record contents remain opaque
 *
 * ## THE THIRD INTEGER ARGUMENT IS DISCARDED; THE FIFTH IS THE REAL FLAGS WORD
 *
 * `$6` is overwritten with owner before it is read. Resurrect time comes from `$7` and flags from
 * hidden `$8`. All known callers pass -1 in the discarded lane. There is no 16-record capacity
 * check: the current count directly selects a 0x340-byte record.
 *
 * Position/rotation seed applied, initial, synced, and target fields. Blend vectors/timer are
 * zeroed, config uses the unguarded slot at 0x28-byte stride, and history starts at the global
 * tick. The handle uses the entry count plus one, but the final count increment reloads the global.
 */
VehicleChild *vehicleChildSpawn_Metropolis(
    int slot, void *ownerPtr, int unused, int resurrectTimeTotal,
    int flags, float scale)
{
    int index = vehicleChildPoolCount_Metropolis;
    unsigned char *child =
        vehicleChildPool_Metropolis + index * VEHICLE_CHILD_STRIDE;
    unsigned char *owner = (unsigned char *)ownerPtr;

    (void)unused;
    *(void **)(child + 0x14) = vehicleChildGuberCallbackTable_Metropolis;
    *(float *)(child + VEHICLE_SCALE) = scale;
    *(short *)(child + VEHICLE_SLOT) = (short)slot;
    *(int *)child = (index + 1) | 0x03000000;
    *(void **)(child + VEHICLE_OWNER) = owner;
    *(int *)(child + VEHICLE_RESURRECT_TIME) = resurrectTimeTotal;
    *(int *)(child + VEHICLE_FLAGS) = flags;
    *(short *)(child + VEHICLE_OWNER_UID) = *(unsigned short *)(owner + MOBY_UID);

    *(Vec4 *)(child + VEHICLE_APPLIED_POSITION) = *(Vec4 *)(owner + MOBY_POSITION);
    *(Vec4 *)(child + VEHICLE_APPLIED_ROTATION) = *(Vec4 *)(owner + MOBY_ROTATION);
    *(Vec4 *)(child + VEHICLE_INITIAL_POSITION) = *(Vec4 *)(owner + MOBY_POSITION);
    *(Vec4 *)(child + VEHICLE_INITIAL_ROTATION) = *(Vec4 *)(owner + MOBY_ROTATION);
    *(void **)(child + VEHICLE_CONFIG) =
        vehicleChildConfigTable_Metropolis + slot * 0x28;
    *(Vec4 *)(child + VEHICLE_SYNCED_POSITION) = *(Vec4 *)(owner + MOBY_POSITION);
    *(Vec4 *)(child + VEHICLE_SYNCED_ROTATION) = *(Vec4 *)(owner + MOBY_ROTATION);
    *(Vec4 *)(child + VEHICLE_TARGET_POSITION) = *(Vec4 *)(owner + MOBY_POSITION);
    *(Vec4 *)(child + VEHICLE_TARGET_ROTATION) = *(Vec4 *)(owner + MOBY_ROTATION);
    *(int *)(child + VEHICLE_BLEND_TIMER) = 0;
    *(Vec4 *)(child + VEHICLE_BLEND_START_POS) = (Vec4){0, 0, 0, 0};
    *(Vec4 *)(child + VEHICLE_BLEND_DELTA) = (Vec4){0, 0, 0, 0};
    *(int *)(child + VEHICLE_BLEND_START_TIME) = g_family2PacketTag;
    drInitVars_Metropolis(
        child + VEHICLE_HISTORY, (const Vec4 *)(owner + MOBY_POSITION),
        g_family2PacketTag);
    vehicleChildPoolCount_Metropolis = vehicleChildPoolCount_Metropolis + 1;
    return (VehicleChild *)child;
}

/* vehicleChildAttachPassenger  292 bytes / 73 instructions
 * contract : (VehicleChild *child, void *player) -> void
 * confidence: high
 * matchable: likely
 * risks    : state 49's gameplay enum name remains external to this shelf
 *
 * Local passengers first silence sound group zero. Attachment sets role six, publishes the child,
 * clears the pending pointer, and calls the state vtable with a hidden fifth argument one. Owner
 * parent becomes the player's local moby and child flag 0x400 is cleared.
 *
 * Team zero sets trigger 0x10 and clears 0x08; team one does the reverse; other teams leave both.
 * The player's local-moby collision pointer is always cleared. Death-request mode becomes one
 * unless this is a remote player and child flag 0x04000000 is set.
 */
void vehicleChildAttachPassenger_Metropolis(
    VehicleChild *childPtr, void *playerPtr)
{
    unsigned char *child = (unsigned char *)childPtr;
    unsigned char *player = (unsigned char *)playerPtr;
    unsigned char *owner = *(unsigned char **)(child + VEHICLE_OWNER);
    int localIndex = vaGetLocalPlayerIndexForPlayer_Metropolis(player);
    unsigned char *localMoby;

    if (localIndex >= 0)
        playerSoundSilencePatternGroup_Metropolis(
            0, *(void **)(player + PLAYER_SOUND_CONTEXT));
    *(void **)(child + VEHICLE_PASSENGER) = player;
    *(int *)(player + PLAYER_VEHICLE_ROLE) = 6;
    *(VehicleChild **)(player + PLAYER_ACTIVE_VEHICLE) = childPtr;
    *(void **)(player + PLAYER_PENDING_VEHICLE) = 0;
    vehicleSetPlayerState49(player);
    localMoby = *(unsigned char **)(player + PLAYER_LOCAL_MOBY);
    *(void **)(owner + MOBY_PARENT) = localMoby;
    *(unsigned int *)(child + VEHICLE_FLAGS) &= 0xFFFFFBFF;
    vehicleApplyOccupantTeamTriggers(owner, *(int *)(player + PLAYER_TEAM));
    *(void **)(localMoby + MOBY_COLL_DATA) = 0;
    if (localIndex >= 0
        || (*(unsigned int *)(child + VEHICLE_FLAGS) & 0x04000000) == 0) {
        player[PLAYER_DEATH_REQUEST_MODE] = 1;
    }
}

/* vehicleChildAttachPilot  444 bytes / 111 instructions
 * contract : (VehicleChild *child, void *player) -> void
 * confidence: high
 * matchable: unlikely -- callback, team and notification paths interleave branch-likely stores
 * risks    : oClass-specific notifications are numeric state-event ids
 *
 * Pilot attachment clears child bits `0x42e`, installs role five and owner parent, then applies
 * the same state-49 call, locality-dependent death byte, and team trigger pair as passengers.
 * OClasses 0x107c, 0x107e and 0x10c2 queue unseen notifications 26, 25 and 7 respectively.
 * Finally local pilots set child flag four; remote pilots set flag 0x20.
 */
void vehicleChildAttachPilot_Metropolis(
    VehicleChild *childPtr, void *playerPtr)
{
    unsigned char *child = (unsigned char *)childPtr;
    unsigned char *player = (unsigned char *)playerPtr;
    unsigned char *owner = *(unsigned char **)(child + VEHICLE_OWNER);
    int localIndex = vaGetLocalPlayerIndexForPlayer_Metropolis(player);
    int eventId = -1;
    short oClass;

    if (localIndex >= 0)
        playerSoundSilencePatternGroup_Metropolis(
            0, *(void **)(player + PLAYER_SOUND_CONTEXT));
    *(void **)(child + VEHICLE_PILOT) = player;
    *(unsigned int *)(child + VEHICLE_FLAGS) &= 0xFFFFFBD1;
    *(void **)(owner + MOBY_PARENT) = *(void **)(player + PLAYER_LOCAL_MOBY);
    *(int *)(player + PLAYER_VEHICLE_ROLE) = 5;
    *(VehicleChild **)(player + PLAYER_ACTIVE_VEHICLE) = childPtr;
    *(void **)(player + PLAYER_PENDING_VEHICLE) = 0;
    vehicleSetPlayerState49(player);

    if (localIndex >= 0
        || (*(unsigned int *)(child + VEHICLE_FLAGS) & 0x04000000) == 0) {
        player[PLAYER_DEATH_REQUEST_MODE] = 1;
    }
    vehicleApplyOccupantTeamTriggers(owner, *(int *)(player + PLAYER_TEAM));

    oClass = *(short *)(owner + MOBY_OCLASS);
    if (oClass == 0x107C)
        eventId = 26;
    else if (oClass == 0x107E)
        eventId = 25;
    else if (oClass == 0x10C2)
        eventId = 7;
    if (eventId >= 0
        && playerStateEventBitIsSet_Metropolis(player, eventId) == 0) {
        playerQueueStateEventNotification_Metropolis(player, eventId);
    }

    if (localIndex < 0)
        *(unsigned int *)(child + VEHICLE_FLAGS) |= 0x20;
    else
        *(unsigned int *)(child + VEHICLE_FLAGS) |= 4;
}
