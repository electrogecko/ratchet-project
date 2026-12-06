/* Vehicle-child local seat exit, proximity prompts, and direct seat swaps
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;
typedef struct VehicleChild VehicleChild;

extern int vaGetLocalPlayerIndexForPlayer_Metropolis(void *player);            /* 0x4dfc18 */
extern unsigned char *vaGetMissionDef_Metropolis(int playerIndex);            /* 0x4dfbe8 */
extern int playerDecodeStateMarker_Metropolis(unsigned char *marker);         /* semantic helper */
extern void vehicleChildUpdatePilotSeatTransform_Metropolis(
    VehicleChild *child, Vec4 *outPosition, int mode);                          /* 0x52c3b8 */
extern void vehicleChildDetachPilot_Metropolis(
    VehicleChild *child, void *player, int forceClearActiveFlag);               /* 0x52b458 */
extern void padResetButtonHistory_Metropolis(void *pad);                       /* 0x487bc8 */
extern void playerSetPosRotAndSnapHistory_Metropolis(
    void *player, const Vec4 *position, const Vec4 *rotation,
    int snap, int mode);                                                        /* 0x4e0c78 */
extern void metropolisRecoveredDirectCall_004e4ff8(void *player);
extern float vecDistance3Squared_Metropolis(const Vec4 *a, const Vec4 *b);      /* 0x4520a0 */
extern void uiShowPopupMessage_Metropolis(int messageId, int mode, int playerIndex);
extern void vehicleChildQueueGuberEvent_Metropolis(
    VehicleChild *child, int payloadWord, int eventId, int recipientOrRoute);   /* 0x52af60 */

extern int *g_activePlayerCount;                       /* pointer at 0x2412a0 */
extern unsigned char vehicleChildRegisteredCallbacks_Metropolis[]; /* 0x3372c8 */
extern unsigned char g_vehicleInteractionRecords[];    /* 0x3a18a0, 0x1c stride */
extern unsigned char g_disableVehicleSeatInteractions; /* 0x1a64fc */
extern int g_vehicleEventRecipientOrRoute;             /* 0x1a5fbc */

#define VEHICLE_OWNER              0x02D0
#define VEHICLE_PILOT              0x02D8
#define VEHICLE_PASSENGER          0x02DC
#define VEHICLE_FLAGS              0x02F8
#define VEHICLE_SLOT               0x02FC
#define VEHICLE_HEALTH             0x0308
#define VEHICLE_PENDING_PLAYER_INDEX 0x0328

#define CALLBACK_STRIDE            0x001C
#define CALLBACK_SUBSTATE          0x000C

#define MOBY_POSITION              0x0010
#define MOBY_PVAR                  0x0068
#define MOBY_OCLASS                0x00AA
#define MOBY_SUBSTATE              0x00BC
#define MOBY_ROTATION              0x00F0
#define MOBY_RMTX                  0x00C0

#define PLAYER_HANDLE              0x0000
#define PLAYER_POSE_RMTX           0x0020
#define PLAYER_POSITION            0x00A0
#define PLAYER_ROTATION            0x00B0
#define PLAYER_HELD_MOBY           0x02CC
#define PLAYER_STATE_TIMER         0x02F0
#define PLAYER_PRIMARY_STATE       0x19E4
#define PLAYER_SECONDARY_STATE     0x19E6
#define PLAYER_STATE_FLOAT         0x2476
#define PLAYER_UI_WORD             0x2450
#define PLAYER_LOCAL_INDEX         0x24C9
#define PLAYER_BUSY_WORD           0x251C
#define PLAYER_PAD                 0x2534
#define PLAYER_MP_INDEX            0x2544
#define PLAYER_TEAM                0x2548
#define PLAYER_VEHICLE_ROLE        0x254C
#define PLAYER_PENDING_VEHICLE     0x252C
#define PLAYER_VEHICLE_TIMER       0x2550

#define INTERACTION_STRIDE         0x001C
#define INTERACTION_STATE          0x0000
#define INTERACTION_WORD           0x0004
#define INTERACTION_TIMER          0x0008

static float vehicleSeatDecodeStateFloat(unsigned char *player)
{
    union { unsigned int bits; float value; } decoded;
    decoded.bits = (unsigned int)playerDecodeStateMarker_Metropolis(
        player + PLAYER_STATE_FLOAT);
    return decoded.value;
}

static int vehicleSeatAnchorGuardIsActive(unsigned char *player)
{
    unsigned char *anchor = *(unsigned char **)(player + 0x2530);
    return anchor != 0 && anchor[0x27B] != 0
        && playerDecodeStateMarker_Metropolis(player + PLAYER_PRIMARY_STATE) == 49;
}

static unsigned int vehicleSeatPadWord(unsigned char *player)
{
    unsigned char *pad = *(unsigned char **)(player + PLAYER_PAD);
    return *(unsigned int *)(pad + 0x1A4);
}

static int vehicleSeatPlayerHasBlockingHeldMoby(unsigned char *player)
{
    unsigned char *held = *(unsigned char **)(player + PLAYER_HELD_MOBY);
    return held != 0 && *(short *)(held + MOBY_OCLASS) == 0x10C3;
}

static int vehicleSeatPrimaryStateAllowsPrompt(unsigned char *player)
{
    int state = playerDecodeStateMarker_Metropolis(player + PLAYER_PRIMARY_STATE);
    return state != 49 && state != 55;
}

static int vehicleSeatTeamFlagsAllow(
    unsigned int flags, int team, int passengerRequest)
{
    if (!passengerRequest) {
        if ((flags & 0x400) == 0 || ((flags & 0x100) != 0 && team == 0))
            return 1;
        return (flags & 0x200) != 0 && team == 1;
    }
    if ((flags & 0x400) != 0 && ((flags & 0x100) == 0 || team != 0))
        return (flags & 0x200) != 0 && team == 1;
    return 1;
}

static int vehicleSeatPlayerWithinPromptRange(
    unsigned char *child, unsigned char *player, int passengerRequest)
{
    unsigned char *owner = *(unsigned char **)(child + VEHICLE_OWNER);
    float z = *(float *)(player + PLAYER_POSITION + 8);
    float ownerZ = *(float *)(owner + MOBY_POSITION + 8);
    float distanceSquared;
    float limit = 20.0f;

    if (z < ownerZ - 2.5f || z > ownerZ + 3.0f)
        return 0;
    if (!passengerRequest
        && (*(unsigned int *)(child + VEHICLE_FLAGS) & 0x01000000) != 0) {
        limit = 8.0f;
    }
    distanceSquared = vecDistance3Squared_Metropolis(
        (const Vec4 *)(owner + MOBY_POSITION),
        (const Vec4 *)(player + PLAYER_POSITION));
    return distanceSquared < limit;
}

static void vehicleSeatPublishPrompt(
    unsigned char *child, unsigned char *player,
    int passengerRequest, unsigned char *interactionConsumedOut)
{
    int mpIndex = *(int *)(player + PLAYER_MP_INDEX);
    unsigned char *record =
        g_vehicleInteractionRecords + mpIndex * INTERACTION_STRIDE;
    int message;

    *(int *)(record + INTERACTION_STATE) = 7;
    *(int *)(record + INTERACTION_TIMER) = 10;
    *(int *)(record + INTERACTION_WORD) = 0;
    if (passengerRequest)
        message = 0x8C3;
    else if ((*(unsigned int *)(child + VEHICLE_FLAGS) & 0x01000000) != 0)
        message = 0x8C5;
    else
        message = 0x8C2;
    uiShowPopupMessage_Metropolis(message, 4, player[PLAYER_LOCAL_INDEX]);

    if ((vehicleSeatPadWord(player) & 0x10) != 0) {
        *(int *)(player + PLAYER_VEHICLE_TIMER) = 0;
        *(int *)(player + PLAYER_VEHICLE_ROLE) = passengerRequest ? 2 : 1;
        *(VehicleChild **)(player + PLAYER_PENDING_VEHICLE) = (VehicleChild *)child;
        vehicleChildQueueGuberEvent_Metropolis(
            (VehicleChild *)child, *(int *)(player + PLAYER_HANDLE),
            passengerRequest ? 1 : 0, g_vehicleEventRecipientOrRoute);
        if (passengerRequest)
            *interactionConsumedOut = 1;
    }
}

static void vehicleSeatMirrorOwnerPose(
    unsigned char *child, unsigned char *player)
{
    unsigned char *owner = *(unsigned char **)(child + VEHICLE_OWNER);
    *(Vec4 *)(player + PLAYER_POSITION) = *(Vec4 *)(owner + MOBY_POSITION);
    *(Vec4 *)(player + PLAYER_ROTATION) = *(Vec4 *)(owner + MOBY_ROTATION);
    *(Vec4 *)(player + PLAYER_POSE_RMTX + 0x00) = *(Vec4 *)(owner + MOBY_RMTX + 0x00);
    *(Vec4 *)(player + PLAYER_POSE_RMTX + 0x10) = *(Vec4 *)(owner + MOBY_RMTX + 0x10);
    *(Vec4 *)(player + PLAYER_POSE_RMTX + 0x20) = *(Vec4 *)(owner + MOBY_RMTX + 0x20);
    metropolisRecoveredDirectCall_004e4ff8(player);
}

/* vehicleChildUpdateSeatInteractions  3460 bytes / 865 instructions
 * contract : (VehicleChild *child, unsigned char *interactionConsumedOut) -> void
 * confidence: high
 * matchable: unlikely -- repeated inline decoders, two prompt pipelines and occupant seat swaps
 * risks    : UI record and several flag meanings remain descriptive rather than engine-named
 *
 * ## THREE CONTROLLERS ARE INTERLEAVED IN RETAIL
 *
 * First, an active local pilot either mirrors owner pose or exits. Exit occurs when the state
 * float is nonpositive, its anchor/primary-state-49 guard is active, or the mature timer's pad
 * gate demands it. Exit computes seat transform mode one, marks the interaction consumed, sets
 * child flag two, detaches with force one, resets pad history, and optionally snaps the player.
 *
 * Second, every active player slot is tested for pilot or passenger proximity prompts. Both need
 * role zero, health above zero, allowed primary/secondary state, no blocking oClass 0x10c3 held
 * moby, compatible team/flags, Z in `[ownerZ-2.5, ownerZ+3]`, and UI record state zero or seven.
 * Pilot distance is below 20 squared, tightened to 8 under child flag 0x01000000; passenger stays
 * at 20. Pad bit 0x10 queues event zero/one and roles one/two.
 *
 * Third, occupants pressing pad bit two can request direct swaps on oClasses 0x107c/0x107e while
 * owner substate is neither 11 nor 10. A pilot with empty passenger requests role three/event one;
 * a passenger with empty pilot requests role four/event zero. Both set the consumed byte.
 */
void vehicleChildUpdateSeatInteractions_Metropolis(
    VehicleChild *childPtr, unsigned char *interactionConsumedOut)
{
    unsigned char *child = (unsigned char *)childPtr;
    unsigned char *owner = *(unsigned char **)(child + VEHICLE_OWNER);
    int pilotIndex = vaGetLocalPlayerIndexForPlayer_Metropolis(
        *(void **)(child + VEHICLE_PILOT));
    int i;

    if (pilotIndex >= 0) {
        unsigned char *pilot = vaGetMissionDef_Metropolis(pilotIndex);
        int evaluateState = *(int *)(pilot + PLAYER_STATE_TIMER) < 31
            || owner[MOBY_SUBSTATE] == 11
            || (vehicleSeatPadWord(pilot) & 0x10) == 0;
        int exitPilot = 1;

        if (evaluateState) {
            float stateFloat = vehicleSeatDecodeStateFloat(pilot);
            if (stateFloat > 0.0f && !vehicleSeatAnchorGuardIsActive(pilot)) {
                int role = *(int *)(pilot + PLAYER_VEHICLE_ROLE);
                exitPilot = 0;
                if (role == 5 || role == 3) {
                    short slot = *(short *)(child + VEHICLE_SLOT);
                    unsigned char *callbacks =
                        vehicleChildRegisteredCallbacks_Metropolis
                        + slot * CALLBACK_STRIDE;
                    void (*substateCallback)(void *) =
                        *(void (**)(void *))(callbacks + CALLBACK_SUBSTATE);
                    if (substateCallback != 0)
                        substateCallback(owner);
                    if ((*(unsigned int *)(child + VEHICLE_FLAGS) & 0x02000000) == 0)
                        *(int *)(pilot + PLAYER_UI_WORD) = 29;
                    if ((*(unsigned int *)(child + VEHICLE_FLAGS) & 0x10000000) == 0)
                        vehicleSeatMirrorOwnerPose(child, pilot);
                }
            }
        }

        if (exitPilot) {
            Vec4 exitPosition;
            vehicleChildUpdatePilotSeatTransform_Metropolis(
                childPtr, &exitPosition, 1);
            *interactionConsumedOut = 1;
            *(unsigned int *)(child + VEHICLE_FLAGS) |= 2;
            vehicleChildDetachPilot_Metropolis(childPtr, pilot, 1);
            padResetButtonHistory_Metropolis(*(void **)(pilot + PLAYER_PAD));
            *(int *)(child + VEHICLE_PENDING_PLAYER_INDEX) = pilotIndex + 1;
            if ((*(unsigned int *)(child + VEHICLE_FLAGS) & 0x10000000) == 0) {
                playerSetPosRotAndSnapHistory_Metropolis(
                    pilot, &exitPosition,
                    (const Vec4 *)(pilot + PLAYER_ROTATION), 1, 0);
            }
        }
    }

    for (i = 0; i < *g_activePlayerCount; ++i) {
        unsigned char *player = vaGetMissionDef_Metropolis(i);
        unsigned char *pilot = *(unsigned char **)(child + VEHICLE_PILOT);
        unsigned char *passenger = *(unsigned char **)(child + VEHICLE_PASSENGER);
        int role = *(int *)(player + PLAYER_VEHICLE_ROLE);

        if (*interactionConsumedOut == 0
            && g_disableVehicleSeatInteractions == 0
            && *(int *)(player + PLAYER_BUSY_WORD) == 0
            && !vehicleSeatPlayerHasBlockingHeldMoby(player)
            && role == 0
            && vehicleSeatPrimaryStateAllowsPrompt(player)
            && vehicleSeatDecodeStateFloat(player) > 0.0f
            && *(float *)(child + VEHICLE_HEALTH) > 0.0f
            && playerDecodeStateMarker_Metropolis(
                player + PLAYER_SECONDARY_STATE) != 20) {
            int mpIndex = *(int *)(player + PLAYER_MP_INDEX);
            int recordState = *(int *)(g_vehicleInteractionRecords
                + mpIndex * INTERACTION_STRIDE + INTERACTION_STATE);

            if (pilot == 0
                && (recordState == 0 || recordState == 7)
                && (passenger == 0
                    || *(int *)(passenger + PLAYER_TEAM)
                        == *(int *)(player + PLAYER_TEAM))
                && vehicleSeatTeamFlagsAllow(
                    *(unsigned int *)(child + VEHICLE_FLAGS),
                    *(int *)(player + PLAYER_TEAM), 0)
                && vehicleSeatPlayerWithinPromptRange(child, player, 0)) {
                vehicleSeatPublishPrompt(
                    child, player, 0, interactionConsumedOut);
            } else if (pilot != 0
                && passenger == 0
                && *(int *)(pilot + PLAYER_TEAM) == *(int *)(player + PLAYER_TEAM)
                && (recordState == 0 || recordState == 7)
                && vehicleSeatTeamFlagsAllow(
                    *(unsigned int *)(child + VEHICLE_FLAGS),
                    *(int *)(player + PLAYER_TEAM), 1)
                && vehicleSeatPlayerWithinPromptRange(child, player, 1)) {
                vehicleSeatPublishPrompt(
                    child, player, 1, interactionConsumedOut);
            }
        }

        pilot = *(unsigned char **)(child + VEHICLE_PILOT);
        passenger = *(unsigned char **)(child + VEHICLE_PASSENGER);
        if (pilot == player && (vehicleSeatPadWord(player) & 2) != 0) {
            short oClass = *(short *)(owner + MOBY_OCLASS);
            if ((oClass == 0x107C || oClass == 0x107E)
                && owner[MOBY_SUBSTATE] != 11 && owner[MOBY_SUBSTATE] != 10
                && *(int *)(player + PLAYER_VEHICLE_ROLE) != 3
                && passenger == 0) {
                *(int *)(player + PLAYER_VEHICLE_ROLE) = 3;
                *(int *)(player + PLAYER_VEHICLE_TIMER) = 0;
                *(VehicleChild **)(player + PLAYER_PENDING_VEHICLE) = childPtr;
                vehicleChildQueueGuberEvent_Metropolis(
                    childPtr, *(int *)(player + PLAYER_HANDLE),
                    1, g_vehicleEventRecipientOrRoute);
                *interactionConsumedOut = 1;
            }
        }

        pilot = *(unsigned char **)(child + VEHICLE_PILOT);
        passenger = *(unsigned char **)(child + VEHICLE_PASSENGER);
        if (passenger == player
            && *(int *)(player + PLAYER_BUSY_WORD) == 0
            && (vehicleSeatPadWord(player) & 2) != 0) {
            short oClass = *(short *)(owner + MOBY_OCLASS);
            if (owner[MOBY_SUBSTATE] != 11 && owner[MOBY_SUBSTATE] != 10
                && *(int *)(player + PLAYER_VEHICLE_ROLE) != 4
                && (oClass == 0x107C || oClass == 0x107E)
                && pilot == 0) {
                *(int *)(player + PLAYER_VEHICLE_ROLE) = 4;
                *(int *)(player + PLAYER_VEHICLE_TIMER) = 0;
                *(VehicleChild **)(player + PLAYER_PENDING_VEHICLE) = childPtr;
                vehicleChildQueueGuberEvent_Metropolis(
                    childPtr, *(int *)(player + PLAYER_HANDLE),
                    0, g_vehicleEventRecipientOrRoute);
                *interactionConsumedOut = 1;
            }
        }
    }
}
