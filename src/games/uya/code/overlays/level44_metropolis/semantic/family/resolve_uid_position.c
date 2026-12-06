/* Family-two UID target-position resolution (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef unsigned char *(*GuberGetMobyCallback)(unsigned char *guber);

extern unsigned char g_obfStoreA[];                                       /* 0x3b6fe0 */
extern unsigned char *family2ObjectFindByUid_Metropolis(int uid);         /* 0x530f20 */
extern unsigned char *vaFindPlayerByHandle_Metropolis(int handle);        /* 0x4dfc60 */
extern unsigned char *vaGuberGetObjectByUID_Metropolis(int uid);          /* 0x4e0e88 */

#define FAMILY2_OBJECT_GROUP        0x18
#define FAMILY2_OBJECT_MOBY         0x1C
#define FAMILY2_OBJECT_ACTIVE       0x31

#define PLAYER_GATE_A               0x19E4
#define PLAYER_GATE_B               0x19E6
#define PLAYER_HEALTH               0x2476
#define PLAYER_LOCAL_MOBY           0x2524
#define PLAYER_ACTIVE_VEHICLE       0x2528
#define PLAYER_NET_PLAYER           0x2558

#define NET_PLAYER_DATA             0x04
#define NET_PLAYER_TEAM             0x40

#define VEHICLE_OWNER               0x2D0
#define VEHICLE_HEALTH              0x308

#define MOBY_POSITION               0x10
#define MOBY_STATE                  0x20
#define MOBY_TARGETABLE             0x98
#define MOBY_OCLASS                 0xAA

#define GUBER_CALLBACKS             0x14
#define GUBER_GET_MOBY              0x10

static unsigned int family2DecodeStep5Field(const unsigned char *field)
{
    unsigned char gathered[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int i;
    int step;

    if (marker == 0)
        return 0;
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; ++i, step += 5) {
        gathered[i] = g_obfStoreA[
            ((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&gathered[0] ^
          (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&gathered[4] ^ key;
}

static unsigned char *family2ResolveGuberMoby(int uid)
{
    unsigned char *guber = vaGuberGetObjectByUID_Metropolis(uid);
    if (guber == 0)
        return 0;
    return (*(GuberGetMobyCallback *)(
        *(unsigned char **)(guber + GUBER_CALLBACKS) + GUBER_GET_MOBY))(guber);
}

static void family2CopyPosition(float *dst, const unsigned char *moby)
{
    dst[0] = *(const float *)(moby + MOBY_POSITION + 0x00);
    dst[1] = *(const float *)(moby + MOBY_POSITION + 0x04);
    dst[2] = *(const float *)(moby + MOBY_POSITION + 0x08);
    dst[3] = *(const float *)(moby + MOBY_POSITION + 0x0C);
}

/* family2ActorTargetResolveUidPosition  996 bytes / 249 instructions
 * contract : (uid,out,excludedGroup,allowRetry) -> resolved moby pointer as int, or zero
 * confidence: high -- source precedence, three obfuscated fields, player/vehicle gates, family offsets, duplicate guber lookup, and state gate are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : several selected moby pointers are unchecked; the nominal fallback flag controls only a retry
 *
 * ## GUBER RESOLUTION RUNS ONCE EVEN WHEN FALLBACK IS DISABLED
 *
 * Resolution prefers an active family record, then an eligible player, then a generic guber. If
 * neither family nor player yields a target, the first guber lookup occurs regardless of
 * `allowRetry` and accepts any nonnull moby state. Only after that failure does the flag permit a
 * second identical lookup, and only when no player handle existed; that retry accepts states 2..5.
 * A found but ineligible family record blocks all guber fallback.
 *
 * Player eligibility rejects decoded +0x19e4 value 0x39, decoded +0x19e6 value 0x14, nonpositive
 * decoded health, missing net-player data, or the excluded team. A live vehicle owner supersedes
 * the local moby; dead vehicle health returns zero immediately. Family oClass 0x109d raises output
 * Z by 0.35 after copying its full position quadword.
 */
int family2ActorTargetResolveUidPosition_Metropolis(
    int targetUid, float *outPosition, int excludeTeamOrGroup,
    int allowGuberRetry)
{
    unsigned char *object = family2ObjectFindByUid_Metropolis(targetUid);
    unsigned char *player = 0;
    unsigned char *moby;

    if (object != 0) {
        if (object[FAMILY2_OBJECT_ACTIVE] != 0 &&
            *(int *)(object + FAMILY2_OBJECT_GROUP) != excludeTeamOrGroup) {
            moby = *(unsigned char **)(object + FAMILY2_OBJECT_MOBY);
            if (*(void **)(moby + MOBY_TARGETABLE) != 0) {
                family2CopyPosition(outPosition, moby);
                if (*(short *)(moby + MOBY_OCLASS) == 0x109D)
                    outPosition[2] += 0.35f;
                return (int)moby;
            }
        }
        /* A found family record blocks the generic-guber route even when requested. */
        return 0;
    }

    player = vaFindPlayerByHandle_Metropolis(targetUid);
    if (player != 0) {
        unsigned int gateA = family2DecodeStep5Field(player + PLAYER_GATE_A);
        if (gateA != 0x39) {
            unsigned int gateB = family2DecodeStep5Field(player + PLAYER_GATE_B);
            if (gateB != 0x14) {
                union { unsigned int u; float f; } health;
                unsigned char *netPlayer;
                unsigned char *netData;

                health.u = family2DecodeStep5Field(player + PLAYER_HEALTH);
                netPlayer = *(unsigned char **)(player + PLAYER_NET_PLAYER);
                netData = netPlayer != 0 ? *(unsigned char **)(netPlayer + NET_PLAYER_DATA) : 0;
                if (health.f > 0.0f && netData != 0 &&
                    *(int *)(netData + NET_PLAYER_TEAM) != excludeTeamOrGroup) {
                    unsigned char *vehicle =
                        *(unsigned char **)(player + PLAYER_ACTIVE_VEHICLE);
                    if (vehicle != 0 &&
                        *(unsigned char **)(vehicle + VEHICLE_OWNER) != 0) {
                        unsigned char *owner =
                            *(unsigned char **)(vehicle + VEHICLE_OWNER);
                        if (*(float *)(vehicle + VEHICLE_HEALTH) <= 0.0f)
                            return 0;
                        family2CopyPosition(outPosition, owner);
                        return (int)owner;
                    }

                    moby = *(unsigned char **)(player + PLAYER_LOCAL_MOBY);
                    family2CopyPosition(outPosition, moby);
                    return (int)moby;
                }
            }
        }
    }

    moby = family2ResolveGuberMoby(targetUid);
    if (moby != 0) {
        family2CopyPosition(outPosition, moby);
        return (int)moby;
    }
    if (!allowGuberRetry || player != 0)
        return 0;

    moby = family2ResolveGuberMoby(targetUid);
    if (moby == 0)
        return 0;
    if ((unsigned int)(moby[MOBY_STATE] - 2) < 4) {
        family2CopyPosition(outPosition, moby);
        return (int)moby;
    }
    return 0;
}
