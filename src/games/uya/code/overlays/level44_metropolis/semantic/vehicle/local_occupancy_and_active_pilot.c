/* Vehicle-child local hovership occupancy and active-passenger update
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;
typedef struct VehicleChild VehicleChild;

extern unsigned char *vaGetMissionDef_Metropolis(int playerIndex);            /* 0x4dfbe8 */
extern int playerDecodeStateMarker_Metropolis(unsigned char *marker);         /* semantic helper */
extern void metropolisRecoveredDirectCall_004e4ff8(void *player);
extern void padResetButtonHistory_Metropolis(void *pad);                       /* 0x487bc8 */
extern void vehicleChildUpdatePilotSeatTransform_Metropolis(
    VehicleChild *child, Vec4 *outPosition, int mode);                           /* 0x52c3b8 */
extern void vehicleChildDetachPassenger_Metropolis(
    VehicleChild *child, void *player, int forceClearActiveFlag);                /* 0x52b140 */
extern void playerSetPosRotAndSnapHistory_Metropolis(
    void *player, const Vec4 *position, const Vec4 *rotation,
    int snap, int mode);                                                         /* 0x4e0c78 */
extern float angleAbsDelta_Metropolis(float angle, float target);              /* 0x452ff0 */
extern void vehicleChildSendTransformPacket_Metropolis(
    VehicleChild *child, int timestamp, int snapOrForce,
    int blend, int alternateMode);                                               /* 0x52ae18 */

extern int vehicleChildPoolCount_Metropolis;           /* 0x246378 */
extern unsigned char vehicleChildPool_Metropolis[];    /* 0x333ec0 */
extern unsigned char vehicleChildRegisteredCallbacks_Metropolis[]; /* 0x3372c8 */
extern int collisionCellOverrideMode_Metropolis;
extern unsigned char g_activeLocalPlayerIndex;         /* 0x241298 */
extern int g_family2PacketTag;                         /* 0x1a5f78 */

#define VEHICLE_CHILD_STRIDE        0x0340
#define VEHICLE_OWNER               0x02D0
#define VEHICLE_PILOT               0x02D8
#define VEHICLE_PASSENGER           0x02DC
#define VEHICLE_ALTERNATE_BLEND_TICK 0x02E4
#define VEHICLE_FLAGS               0x02F8
#define VEHICLE_SLOT                0x02FC
#define VEHICLE_PENDING_PLAYER_INDEX 0x0328
#define VEHICLE_ALT_SOURCE          0x0210
#define VEHICLE_ALT_REMOTE          0x0220

#define CALLBACK_STRIDE             0x001C
#define CALLBACK_MANIP_B            0x0014

#define MOBY_POSITION               0x0010
#define MOBY_MODE_BITS              0x0034
#define MOBY_OPACITY                0x003E
#define MOBY_PVAR                   0x0068
#define MOBY_OCLASS                 0x00AA
#define MOBY_SUBSTATE               0x00BC
#define MOBY_ROTATION               0x00F0
#define MOBY_RMTX                   0x00C0

#define PLAYER_POSE_RMTX            0x0020
#define PLAYER_POSITION             0x00A0
#define PLAYER_ROTATION             0x00B0
#define PLAYER_SECONDARY_STATE      0x19E6
#define PLAYER_PRIMARY_STATE        0x19E4
#define PLAYER_IS_LOCAL             0x1A14
#define PLAYER_EFFECT_ANCHOR        0x2530
#define PLAYER_PAD                  0x2534
#define PLAYER_VEHICLE_ROLE         0x254C
#define PLAYER_ACTIVE_VEHICLE       0x2528
#define PLAYER_LOCAL_INDEX          0x24C9
#define PLAYER_STATE_TIMER          0x02F0
#define PLAYER_STATE_FLOAT          0x2476
#define PLAYER_CONTROL_WORD         0x2D0

static float vehicleDecodePlayerStateFloat(unsigned char *player)
{
    union { unsigned int bits; float value; } decoded;
    decoded.bits = (unsigned int)playerDecodeStateMarker_Metropolis(
        player + PLAYER_STATE_FLOAT);
    return decoded.value;
}

static int vehiclePlayerIsActiveLocal(
    const unsigned char *player)
{
    return player != 0 && player[PLAYER_IS_LOCAL] != 0
        && player[PLAYER_LOCAL_INDEX] == g_activeLocalPlayerIndex;
}

/* vehicleChildUpdateLocalHovershipOccupancyMode  512 bytes / 128 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: unlikely -- one inlined obfuscated-state decode and repeated occupant loads
 * risks    : collision override mode two's engine-level name remains unresolved
 *
 * ## PILOT AFFECTS COLLISION OVERRIDE; PASSENGER ALONE AFFECTS VISIBILITY
 *
 * The global override begins at zero. For every oClass 0x107e owner, it becomes two if the pvar
 * view selector identifies the active local player and that player either has null `+0x2d0` or
 * secondary state 20. An active local pilot or passenger also sets two.
 *
 * Owner opacity and mode bit 0x800 depend only on the passenger: active local passenger selects
 * opacity 0x20 and sets the bit; null, inactive, or nonlocal passenger selects 0x80 and clears it.
 * The mutable child count is reloaded each iteration. The retail null-child test is retained in
 * prose: for ordinary nonnegative indices its fixed-base expression can never be null.
 */
void vehicleChildUpdateLocalHovershipOccupancyMode_Metropolis(void)
{
    int i;

    collisionCellOverrideMode_Metropolis = 0;
    for (i = 0; i < vehicleChildPoolCount_Metropolis; ++i) {
        unsigned char *child =
            vehicleChildPool_Metropolis + i * VEHICLE_CHILD_STRIDE;
        unsigned char *owner = *(unsigned char **)(child + VEHICLE_OWNER);
        unsigned char *pilot;
        unsigned char *passenger;

        if (child == 0 || owner == 0 || *(short *)(owner + MOBY_OCLASS) != 0x107E)
            continue;

        {
            unsigned char *pvars = *(unsigned char **)(owner + MOBY_PVAR);
            unsigned char selected = pvars[0x382];
            if (selected != 0) {
                unsigned char *player = vaGetMissionDef_Metropolis(selected - 1);
                if (player != 0
                    && player[PLAYER_LOCAL_INDEX] == g_activeLocalPlayerIndex
                    && (*(int *)(player + PLAYER_CONTROL_WORD) == 0
                        || playerDecodeStateMarker_Metropolis(
                            player + PLAYER_SECONDARY_STATE) == 20)) {
                    collisionCellOverrideMode_Metropolis = 2;
                }
            }
        }

        pilot = *(unsigned char **)(child + VEHICLE_PILOT);
        if (vehiclePlayerIsActiveLocal(pilot))
            collisionCellOverrideMode_Metropolis = 2;
        passenger = *(unsigned char **)(child + VEHICLE_PASSENGER);
        if (vehiclePlayerIsActiveLocal(passenger))
            collisionCellOverrideMode_Metropolis = 2;

        if (vehiclePlayerIsActiveLocal(passenger)) {
            owner[MOBY_OPACITY] = 0x20;
            *(unsigned short *)(owner + MOBY_MODE_BITS) |= 0x0800;
        } else {
            owner[MOBY_OPACITY] = 0x80;
            *(unsigned short *)(owner + MOBY_MODE_BITS) &= 0xF7FF;
        }
    }
}

/* vehicleChildUpdateActivePilot  876 bytes / 219 instructions
 * contract : (void *player, int allowInput) -> void (return register is unspecified residue)
 * confidence: high
 * matchable: unlikely -- two inlined decoders, 128-bit pose copies, and mixed return residue
 * risks    : `allowInput` is named from control flow rather than a caller-side enum
 *
 * ## DESPITE THE NAME, ROLE SIX IS REQUIRED
 *
 * The updater requires player vehicle role six and a nonnull active child, invokes callback slot
 * `+0x14`, then requires the player to be local. It mirrors owner position, rotation, and three
 * matrix rows into the player before the shared pose refresh. Flag 0x08000000 suppresses writing
 * player word `+0x2450 = 29`.
 *
 * ## THE INPUT-ZERO PATH MAY DETACH THE PASSENGER
 *
 * Nonzero input and owner substate 11 skip detachment. Otherwise timer/pad gates decode the
 * obfuscated state float. A nonpositive value detaches. A positive value detaches only when the
 * effect-anchor guard is live and primary state equals 49; without that conjunction it remains
 * attached. Detach resets pad history, writes local index plus one to child `+0x328`, gets a seat
 * exit point, detaches passenger with force one, and snaps player position/rotation.
 *
 * Alternate-vector publication waits 57 ticks and compares all three remote/source angle pairs
 * against 0.03. Any excess sends with hidden alternate mode one, timestamps `+0x2e4`, and copies
 * source `+0x210` to remote `+0x220`. Retail has no stable return value; callers ignore `$v0`.
 */
void vehicleChildUpdateActivePilot_Metropolis(
    void *playerPtr, int allowInput)
{
    unsigned char *player = (unsigned char *)playerPtr;
    unsigned char *child;
    unsigned char *owner;
    int nowTicks;

    if (*(int *)(player + PLAYER_VEHICLE_ROLE) != 6)
        return;
    child = *(unsigned char **)(player + PLAYER_ACTIVE_VEHICLE);
    if (child == 0)
        return;

    {
        short slot = *(short *)(child + VEHICLE_SLOT);
        unsigned char *callbacks =
            vehicleChildRegisteredCallbacks_Metropolis + slot * CALLBACK_STRIDE;
        void (*manipB)(void *) = *(void (**)(void *))(callbacks + CALLBACK_MANIP_B);
        if (manipB != 0)
            manipB(*(void **)(child + VEHICLE_OWNER));
    }
    if (player[PLAYER_IS_LOCAL] == 0)
        return;

    nowTicks = g_family2PacketTag;
    if ((*(unsigned int *)(child + VEHICLE_FLAGS) & 0x08000000) == 0)
        *(int *)(player + 0x2450) = 29;
    owner = *(unsigned char **)(child + VEHICLE_OWNER);
    *(Vec4 *)(player + PLAYER_POSITION) = *(Vec4 *)(owner + MOBY_POSITION);
    *(Vec4 *)(player + PLAYER_ROTATION) = *(Vec4 *)(owner + MOBY_ROTATION);
    *(Vec4 *)(player + PLAYER_POSE_RMTX + 0x00) = *(Vec4 *)(owner + MOBY_RMTX + 0x00);
    *(Vec4 *)(player + PLAYER_POSE_RMTX + 0x10) = *(Vec4 *)(owner + MOBY_RMTX + 0x10);
    *(Vec4 *)(player + PLAYER_POSE_RMTX + 0x20) = *(Vec4 *)(owner + MOBY_RMTX + 0x20);
    metropolisRecoveredDirectCall_004e4ff8(player);

    if (allowInput == 0 && owner[MOBY_SUBSTATE] != 11) {
        int shouldDetach;
        int checkedStateFloat = 0;
        float stateFloat = 0.0f;

        if (*(int *)(player + PLAYER_STATE_TIMER) < 31) {
            stateFloat = vehicleDecodePlayerStateFloat(player);
            checkedStateFloat = 1;
            shouldDetach = stateFloat <= 0.0f;
        } else if ((*(unsigned int *)(*(unsigned char **)(player + PLAYER_PAD) + 0x1A4)
                    & 0x10) == 0) {
            stateFloat = vehicleDecodePlayerStateFloat(player);
            checkedStateFloat = 1;
            shouldDetach = stateFloat <= 0.0f;
        } else {
            shouldDetach = 1;
        }

        if (!shouldDetach && checkedStateFloat && stateFloat > 0.0f) {
            unsigned char *anchor = *(unsigned char **)(player + PLAYER_EFFECT_ANCHOR);
            shouldDetach = anchor != 0 && anchor[0x27B] != 0
                && playerDecodeStateMarker_Metropolis(
                    player + PLAYER_PRIMARY_STATE) == 49;
        }

        if (shouldDetach) {
            Vec4 exitPosition;
            padResetButtonHistory_Metropolis(*(void **)(player + PLAYER_PAD));
            *(int *)(child + VEHICLE_PENDING_PLAYER_INDEX) =
                player[PLAYER_LOCAL_INDEX] + 1;
            vehicleChildUpdatePilotSeatTransform_Metropolis(
                (VehicleChild *)child, &exitPosition, 0);
            vehicleChildDetachPassenger_Metropolis(
                (VehicleChild *)child, player, 1);
            playerSetPosRotAndSnapHistory_Metropolis(
                player, &exitPosition, (const Vec4 *)(player + PLAYER_ROTATION), 1, 0);
        }
    }

    if (*(int *)(child + VEHICLE_ALTERNATE_BLEND_TICK) + 57 > nowTicks)
        return;
    if (angleAbsDelta_Metropolis(
            *(float *)(child + VEHICLE_ALT_REMOTE + 0x0),
            *(float *)(child + VEHICLE_ALT_SOURCE + 0x0)) <= 0.03f
        && angleAbsDelta_Metropolis(
            *(float *)(child + VEHICLE_ALT_REMOTE + 0x4),
            *(float *)(child + VEHICLE_ALT_SOURCE + 0x4)) <= 0.03f
        && angleAbsDelta_Metropolis(
            *(float *)(child + VEHICLE_ALT_REMOTE + 0x8),
            *(float *)(child + VEHICLE_ALT_SOURCE + 0x8)) <= 0.03f) {
        return;
    }

    *(int *)(child + VEHICLE_ALTERNATE_BLEND_TICK) = nowTicks;
    vehicleChildSendTransformPacket_Metropolis(
        (VehicleChild *)child, nowTicks, 0, 0, 1);
    *(Vec4 *)(child + VEHICLE_ALT_REMOTE) = *(Vec4 *)(child + VEHICLE_ALT_SOURCE);
}
