/* Vehicle-child damage filtering, replicated health request, and terminal effects
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;
typedef struct VehicleChild VehicleChild;

extern void *vaMobyGetDamageFunc_Metropolis(void *moby, long long mask, int peek); /* 0x477090 */
extern int playerWhoHitMe_Metropolis(void *player, void *sourceMoby, int mode);   /* 0x4ea5e8 */
extern float mobyEffectQueryStateValue_Metropolis(void *moby, void *damage);     /* 0x4770e8 */
extern int func_0x00132100(float value);
extern void vehicleChildQueueGuberEvent_Metropolis(
    VehicleChild *child, int payloadWord, int eventId, int recipientOrRoute);     /* 0x52af60 */
extern int vaGetLocalPlayerIndexForPlayer_Metropolis(void *player);              /* 0x4dfc18 */
extern void playerPlaySound_Metropolis(int sound, void *context);                /* 0x438dc8 */
extern void vaSoundPlayByOClassFunc_Metropolis(
    int sound, int flags, void *moby, int oClass);                                /* 0x4b7958 */
extern void vecNormalizeToLength_Metropolis(
    Vec4 *out, const Vec4 *source, float length);                                 /* 0x4521a0 */
extern void sharedEffectBurstCreate_Metropolis(
    float f0, float f1, float f2, float f3, const float *position,
    int i01, int i02, int i03, int i04, int i05, int i06, int i07,
    int i08, int i09, int i10, int i11, int i12, int i13, int i14,
    int i15, int i16, int i17, int i18, int i19, int i20, int i21,
    int i22, int i23, int i24, int i25);                                          /* 0x3d9760 */
extern void effectEmitImpactBurstWide_Metropolis(
    float f12, float f13, float f14, float f15,
    float f16, float f17, float f18, float f19,
    void *moby, int i5, const Vec4 *vector, int i7,
    int i8, int i9, int i10, int i11, int stack0, int stack1);                    /* 0x47f8d0 */
extern void mobySpawnImpactEffectUnlessStateObjectActive_Metropolis(
    float f12, float f13, float f14, float f15,
    float f16, float f17, float f18,
    void *moby, int i5, const Vec4 *vector, int i7,
    int i8, int i9, int i10, int i11);                                            /* 0x47fc00 */

extern unsigned char g_allowUnoccupiedVehicleDamage; /* 0x1a5fb8 */
extern int g_vehicleEventRecipientOrRoute;           /* 0x1a5fbc */
extern int g_family2PacketTag;                       /* 0x1a5f78 */
extern float g_vehicleDeathBurstFloatA;              /* 0x24637c */
extern float g_vehicleDeathBurstFloatB;              /* 0x246380 */

#define VEHICLE_DEATH_VECTOR        0x0270
#define VEHICLE_OWNER               0x02D0
#define VEHICLE_PILOT               0x02D8
#define VEHICLE_PASSENGER           0x02DC
#define VEHICLE_STATE_TIMER         0x02E8
#define VEHICLE_FLAGS               0x02F8
#define VEHICLE_HEALTH              0x0308
#define VEHICLE_PENDING_PLAYER_INDEX 0x0328

#define MOBY_POSITION               0x0010
#define MOBY_MODE_BITS              0x0034
#define MOBY_COLL_DATA              0x0098
#define MOBY_STATE_TIMER            0x0096
#define MOBY_COLL_DAMAGE            0x00A8
#define MOBY_OCLASS                 0x00AA
#define MOBY_SUBSTATE               0x00BC

#define PLAYER_VTABLE               0x0014
#define PLAYER_IS_LOCAL             0x1A14
#define PLAYER_DEATH_REQUEST_MODE   0x1A0A
#define PLAYER_LOCAL_MOBY           0x2524
#define PLAYER_SOUND_CONTEXT        0x2534

static void vehicleMarkOccupantForDeath(
    unsigned char *child, unsigned char *player)
{
    int localIndex = vaGetLocalPlayerIndexForPlayer_Metropolis(player);

    if (localIndex >= 0)
        *(int *)(child + VEHICLE_PENDING_PLAYER_INDEX) = localIndex + 1;
    if ((*(unsigned int *)(child + VEHICLE_FLAGS) & 0x04000000) == 0) {
        unsigned char *playerMoby = *(unsigned char **)(player + PLAYER_LOCAL_MOBY);
        *(void **)(playerMoby + MOBY_COLL_DATA) = 0;
        player[PLAYER_DEATH_REQUEST_MODE] = 1;
    } else {
        unsigned char *vtable = *(unsigned char **)(player + PLAYER_VTABLE);
        void (*setState)(void *, int, int, int, int) =
            *(void (**)(void *, int, int, int, int))(vtable + 0x34);
        setState(player, 57, 1, 0, 1);
    }
    if (player[PLAYER_IS_LOCAL] != 0)
        playerPlaySound_Metropolis(
            28, *(void **)(player + PLAYER_SOUND_CONTEXT));
}

/* vehicleChildApplyDamageAndDeath  1340 bytes / 335 instructions
 * contract : (VehicleChild *child) -> void
 * confidence: high
 * matchable: unlikely -- damage authority, duplicated occupant paths and three wide effect calls
 * risks    : two burst-tuning globals and event route retain generic names
 *
 * ## FRIENDLY-HIT REJECTION EXITS BEFORE DAMAGE QUERY
 *
 * A damage record with a source moby is checked against each present occupant through
 * `playerWhoHitMe`. A zero result for either occupant sets owner collision-damage byte 0xff and
 * returns. Null damage records or null source mobies skip this filter.
 *
 * ## CALCULATED HEALTH IS QUEUED, NOT WRITTEN
 *
 * Nonzero damage is accepted only with an active local occupant, or with no occupants while the
 * global unoccupied-damage byte is set. Damage record types at least three multiply by 2.2 unless
 * the source is oClass 0x15a5. Retail converts `currentHealth - damage` to an integer and queues
 * event 0x0f; it does not assign that result to health. Only an already-negative health value is
 * clamped locally, and nonpositive current health queues death event six.
 *
 * ## TERMINAL SUBSTATES ARE TIME-GATED
 *
 * Substate nine transitions when its timer is at or before the global tick; substate eleven when
 * its timer is nonpositive. Collision is disabled, mode bits 0x41 are set, both occupants receive
 * locality/flag-dependent death treatment, and oClass 0x10c2 plays its class sound. Substate 11
 * uses the impact-burst path; substate 9 uses the shared burst plus impact effect. Both finish at
 * owner substate ten with timer and byte `+0x97` cleared.
 */
void vehicleChildApplyDamageAndDeath_Metropolis(VehicleChild *childPtr)
{
    unsigned char *child = (unsigned char *)childPtr;
    unsigned char *owner = *(unsigned char **)(child + VEHICLE_OWNER);
    unsigned char *damage = (unsigned char *)vaMobyGetDamageFunc_Metropolis(
        owner, -1, 0);
    unsigned char *sourceMoby =
        damage == 0 ? 0 : *(unsigned char **)(damage + 0x20);
    unsigned char *pilot = *(unsigned char **)(child + VEHICLE_PILOT);
    unsigned char *passenger = *(unsigned char **)(child + VEHICLE_PASSENGER);
    float damageValue;

    if (sourceMoby != 0) {
        if (pilot != 0 && playerWhoHitMe_Metropolis(pilot, sourceMoby, 0) == 0) {
            owner[MOBY_COLL_DAMAGE] = 0xFF;
            return;
        }
        if (passenger != 0
            && playerWhoHitMe_Metropolis(passenger, sourceMoby, 0) == 0) {
            owner[MOBY_COLL_DAMAGE] = 0xFF;
            return;
        }
    }

    damageValue = mobyEffectQueryStateValue_Metropolis(owner, damage);
    if (damageValue != 0.0f) {
        int canApply = 0;

        if (pilot != 0 && pilot[PLAYER_IS_LOCAL] != 0)
            canApply = 1;
        else if (passenger != 0 && passenger[PLAYER_IS_LOCAL] != 0)
            canApply = 1;
        else if (pilot == 0 && passenger == 0 && g_allowUnoccupiedVehicleDamage != 0)
            canApply = 1;

        if (canApply) {
            if (damage[0x29] >= 3
                && (sourceMoby == 0
                    || *(short *)(sourceMoby + MOBY_OCLASS) != 0x15A5)) {
                damageValue *= 2.2f;
            }
            if (pilot != 0)
                playerWhoHitMe_Metropolis(pilot, sourceMoby, 0);
            if (passenger != 0)
                playerWhoHitMe_Metropolis(passenger, sourceMoby, 0);
            vehicleChildQueueGuberEvent_Metropolis(
                childPtr,
                func_0x00132100(*(float *)(child + VEHICLE_HEALTH) - damageValue),
                15, -1);
        }
    }

    if (*(float *)(child + VEHICLE_HEALTH) < 0.0f)
        *(float *)(child + VEHICLE_HEALTH) = 0.0f;
    if (*(float *)(child + VEHICLE_HEALTH) <= 0.0f)
        vehicleChildQueueGuberEvent_Metropolis(
            childPtr, -1, 6, g_vehicleEventRecipientOrRoute);
    owner[MOBY_COLL_DAMAGE] = 0xFF;

    if (!((owner[MOBY_SUBSTATE] == 9
           && *(int *)(child + VEHICLE_STATE_TIMER) <= g_family2PacketTag)
          || (owner[MOBY_SUBSTATE] == 11
              && *(int *)(child + VEHICLE_STATE_TIMER) <= 0))) {
        return;
    }

    *(void **)(owner + MOBY_COLL_DATA) = 0;
    *(unsigned short *)(owner + MOBY_MODE_BITS) |= 0x41;
    if (pilot != 0)
        vehicleMarkOccupantForDeath(child, pilot);
    if (passenger != 0)
        vehicleMarkOccupantForDeath(child, passenger);
    if (*(short *)(owner + MOBY_OCLASS) == 0x10C2)
        vaSoundPlayByOClassFunc_Metropolis(0, 0, owner, 0x10C2);

    {
        Vec4 direction;
        vecNormalizeToLength_Metropolis(
            &direction, (const Vec4 *)(child + VEHICLE_DEATH_VECTOR),
            0.083333336f);
        if (owner[MOBY_SUBSTATE] == 11) {
            effectEmitImpactBurstWide_Metropolis(
                1.0f, 1.5f, 0.5f, 0.75f, 1.0f, -1.0f, 1.0f, 1.0f,
                owner, 1023, &direction, 255, 180, 0, 0, 35, 0, 3);
        } else {
            sharedEffectBurstCreate_Metropolis(
                1.5f, 10.0f, g_vehicleDeathBurstFloatA,
                g_vehicleDeathBurstFloatB, (const float *)(owner + MOBY_POSITION),
                1, 25, 20, 20, 20, 45, 2,
                0, 0, 0, 0, 1, 0, 0x01010001, 0,
                0x00388EF7, 0x000063F7, 0x00407FFF, 0x000020FF,
                0x00008FFF, 0x003064FF, 0x7F60A0FF, 0x280000FF,
                0x003064FF, 0);
            mobySpawnImpactEffectUnlessStateObjectActive_Metropolis(
                -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, -1.0f, -1.0f,
                owner, 1023, &direction, 1, 35, 255, 180, 0);
        }
    }

    owner[MOBY_SUBSTATE] = 10;
    *(short *)(owner + MOBY_STATE_TIMER) = 0;
    owner[0x97] = 0;
}
