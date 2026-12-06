/* Vehicle-child death barrier and delayed destruction effects
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;
typedef struct VehicleChild VehicleChild;

extern int vaGetLocalPlayerIndexForPlayer_Metropolis(void *player);            /* 0x4dfc18 */
extern void vehicleChildDetachPilot_Metropolis(
    VehicleChild *child, void *player, int mode);                               /* 0x52b458 */
extern void vehicleChildDetachPassenger_Metropolis(
    VehicleChild *child, void *player, int mode);                               /* 0x52b140 */
extern void playerRequestDeathDefault_Metropolis(void *player);                /* 0x525778 */
extern float randomFloatRange_Metropolis(float lo, float hi);                  /* 0x474788 */
extern int randomIntRangeInclusive_Metropolis(int lo, int hi);                 /* 0x474740 */
extern int randomIntMod_Metropolis(int modulus);                               /* 0x474710 */
extern void *vaPartType17SpawnStagedAlphaVelocity_Metropolis(
    const float *position, short spin, const float *stage,
    unsigned int color, int scaleInt, float jitterMagnitude,
    float rateLo, float rateHi, float height);                                  /* 0x48d8a0 */
extern void mobyGetJointWorldPosition_Metropolis(
    void *moby, int joint, float *out);                                         /* 0x46bb60 */
extern void weaponImpactBurstEmitDebrisSpray_Metropolis(
    float f12Value, float f13Value, float f14Value,
    const float *position, const float *defaultVector,
    int i06, int i07, int i08, int i09, int i10, int i11);                     /* 0x4287d0 */
extern void sharedEffectBurstCreate_Metropolis(
    float f0, float f1, float f2, float f3, const float *position,
    int i01, int i02, int i03, int i04, int i05, int i06, int i07,
    int i08, int i09, int i10, int i11, int i12, int i13, int i14,
    int i15, int i16, int i17, int i18, int i19, int i20, int i21,
    int i22, int i23, int i24, int i25);                                        /* 0x3d9760 */

extern float vaDeathBarrier_Metropolis;
extern int g_family2PacketTag;                 /* 0x1a5f78 */
extern float g_vehicleDeathJointRandomLo;      /* 0x246390 */
extern float g_vehicleDeathDebrisScale;        /* 0x246394 */
extern float g_vehicleDeathJointVelocityZ;     /* 0x246398 */

#define VEHICLE_OWNER             0x02D0
#define VEHICLE_PILOT             0x02D8
#define VEHICLE_PASSENGER         0x02DC
#define VEHICLE_STATE_TIMER       0x02E8
#define VEHICLE_SUBSTATE_TIMER    0x02F0
#define VEHICLE_APPLIED_POSITION  0x0290

#define MOBY_POSITION             0x0010
#define MOBY_MODE_BITS            0x0034
#define MOBY_COLL_DATA            0x0098
#define MOBY_SUBSTATE             0x00BC
#define PLAYER_DEATH_REQUEST_MODE 0x1A0A

/* vehicleChildCheckDeathBarrier  244 bytes / 61 instructions
 * contract : (VehicleChild *child, float heightOffset) -> void
 * confidence: high
 * matchable: unlikely -- the float lane precedes no integer lane in the recovered export
 * risks    : player byte `+0x1a0a` has only a request-mode name
 *
 * ## EITHER OF TWO STRICT HEIGHT TESTS KILLS THE VEHICLE
 *
 * The barrier path runs when owner Z plus caller offset is below applied-position Z, or owner Z
 * itself is below the global death barrier. Equality in both tests survives. Only local pilot and
 * passenger slots are detached and sent a default death request; null/remote slots are ignored.
 * The request-mode byte is two across detach/death and restored to one afterward.
 *
 * Vehicle destruction then clears owner collision data, ORs mode bits `0x41`, sets owner
 * substate seven, and sets child substate timer 30, regardless of occupant locality.
 */
void vehicleChildCheckDeathBarrier_Metropolis(
    VehicleChild *childPtr, float heightOffset)
{
    unsigned char *child = (unsigned char *)childPtr;
    unsigned char *owner = *(unsigned char **)(child + VEHICLE_OWNER);
    float ownerZ = *(float *)(owner + MOBY_POSITION + 8);
    unsigned char *player;

    if (!(ownerZ + heightOffset < *(float *)(child + VEHICLE_APPLIED_POSITION + 8))
        && !(ownerZ < vaDeathBarrier_Metropolis)) {
        return;
    }

    player = *(unsigned char **)(child + VEHICLE_PILOT);
    if (vaGetLocalPlayerIndexForPlayer_Metropolis(player) >= 0) {
        player[PLAYER_DEATH_REQUEST_MODE] = 2;
        vehicleChildDetachPilot_Metropolis(childPtr, player, 0);
        playerRequestDeathDefault_Metropolis(player);
        player[PLAYER_DEATH_REQUEST_MODE] = 1;
    }
    player = *(unsigned char **)(child + VEHICLE_PASSENGER);
    if (vaGetLocalPlayerIndexForPlayer_Metropolis(player) >= 0) {
        player[PLAYER_DEATH_REQUEST_MODE] = 2;
        vehicleChildDetachPassenger_Metropolis(childPtr, player, 1);
        playerRequestDeathDefault_Metropolis(player);
        player[PLAYER_DEATH_REQUEST_MODE] = 1;
    }

    *(void **)(owner + MOBY_COLL_DATA) = 0;
    *(unsigned short *)(owner + MOBY_MODE_BITS) |= 0x41;
    owner[MOBY_SUBSTATE] = 7;
    *(int *)(child + VEHICLE_SUBSTATE_TIMER) = 30;
}

/* vehicleChildSpawnDelayedDeathEffect  340 bytes / 85 instructions
 * contract : (VehicleChild *child, void *owner) -> void
 * confidence: high
 * matchable: unlikely -- four float arguments to the type-17 spawner were partly hidden
 * risks    : particle field meanings beyond the shared allocator layout are provisional
 *
 * Owner substate must equal nine and `child.stateTimer - 100` must be at least the global tick.
 * The emitted position is owner position plus 0.75 Z. Velocity starts zero and gains Z
 * `(random(0,1.25)+0.25)/60`. The corrected type-17 ABI receives jitter zero, rate range
 * 1.0..1.01, and height 210000.
 */
void vehicleChildSpawnDelayedDeathEffect_Metropolis(
    VehicleChild *childPtr, void *ownerPtr)
{
    unsigned char *child = (unsigned char *)childPtr;
    unsigned char *owner = (unsigned char *)ownerPtr;
    Vec4 position;
    Vec4 velocity = {0.0f, 0.0f, 0.0f, 0.0f};
    unsigned char *part;

    if (owner[MOBY_SUBSTATE] != 9
        || *(int *)(child + VEHICLE_STATE_TIMER) - 100 < g_family2PacketTag) {
        return;
    }

    position = *(Vec4 *)(owner + MOBY_POSITION);
    position.z += 0.75f;
    velocity.z += (randomFloatRange_Metropolis(0.0f, 1.25f) + 0.25f)
        * 0.016666668f;
    part = (unsigned char *)vaPartType17SpawnStagedAlphaVelocity_Metropolis(
        (const float *)&position, 1, (const float *)&velocity, 0x00101010, 0,
        0.0f, 1.0f, 1.00999999f, 210000.0f);
    if (part != 0) {
        part[0x03] = 0x44;
        *(short *)(part + 0x0A) =
            (short)randomIntRangeInclusive_Metropolis(60, 160);
        part[0x09] = 100;
        part[0x2A] = 0x7F;
        *(int *)(part + 0x24) = 3;
        *(float *)(part + 0x3C) =
            (float)randomIntRangeInclusive_Metropolis(1, 10);
        part[0x2B] = part[0x0A];
    }
}

/* vehicleChildSpawnDelayedDeathJointEffects  596 bytes / 149 instructions
 * contract : (VehicleChild *child, void *owner, int extraBurstRandomRange,
 *             const int *jointIndexTable) -> void
 * confidence: high
 * matchable: unlikely -- the optional burst uses all float/int registers and eighteen stack words
 * risks    : three global effect-tuning floats remain generically named
 *
 * The same substate-nine/timer gate applies. All three table joints emit debris sprays of counts
 * 10 and 20. A one-in-fifteen roll enables at most one extra burst; its selected index comes from
 * `randomIntMod(extraBurstRandomRange)`, so values above two deliberately select no visited joint.
 */
void vehicleChildSpawnDelayedDeathJointEffects_Metropolis(
    VehicleChild *childPtr, void *owner, int extraBurstRandomRange,
    const int *jointIndexTable)
{
    unsigned char *child = (unsigned char *)childPtr;
    Vec4 velocity = {0.0f, 0.0f, 0.0f, 0.0f};
    int extraBurstJoint = -1;
    int i;

    if (((unsigned char *)owner)[MOBY_SUBSTATE] != 9
        || *(int *)(child + VEHICLE_STATE_TIMER) - 100 < g_family2PacketTag) {
        return;
    }

    if (randomIntMod_Metropolis(15) == 0)
        extraBurstJoint = randomIntMod_Metropolis(extraBurstRandomRange);
    velocity.z = g_vehicleDeathJointVelocityZ * 0.016666668f;

    for (i = 0; i < 3; ++i) {
        Vec4 jointPosition;
        float randomScale = randomFloatRange_Metropolis(
            g_vehicleDeathJointRandomLo, g_vehicleDeathJointRandomLo + 0.3f);

        mobyGetJointWorldPosition_Metropolis(
            owner, jointIndexTable[i], (float *)&jointPosition);
        weaponImpactBurstEmitDebrisSpray_Metropolis(
            -100000.0f, randomScale, g_vehicleDeathDebrisScale,
            (const float *)&jointPosition, (const float *)&velocity,
            10, 2, 0, 2, 64, 0);
        weaponImpactBurstEmitDebrisSpray_Metropolis(
            -100000.0f, randomScale, g_vehicleDeathDebrisScale,
            (const float *)&jointPosition, (const float *)&velocity,
            20, 2, 0, 2, 64, 0);

        if (extraBurstJoint == i) {
            sharedEffectBurstCreate_Metropolis(
                0.5f, 0.0f, 0.0f, 2.0f, (const float *)&jointPosition,
                0, 5, 0, 5, 10, 0, 0,
                0, 1, 0, 0, 0, 0, 0x01010000, 0,
                0x00388EF7, 0x000063F7, 0x00407FFF, 0x000020FF,
                0x00008FFF, 0x003064FF, 0x7F60A0FF, 0x280000FF,
                0x003064FF, 0);
        }
    }
}
