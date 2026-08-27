/* Family-two nearby actor/player target selection (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_family2ActiveActorTargetTable_Metropolis[];                  /* 0x33f950 */
extern unsigned char *vaPlayerStructArray_Metropolis[8];                  /* 0x2494a0 */
extern unsigned char g_obfStoreA[];                                       /* 0x3b6fe0 */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;                        /* 0x2485dc */
extern unsigned char *g_pathDescriptorBase_Metropolis;                    /* 0x34f4ec */
extern unsigned char *g_matchConfig;                                      /* 0x2417c0 */
extern int playerIsActiveOrRecentlyUpdated_Metropolis(void *player);      /* 0x50bfc8 */
extern float vecDistance3Squared_Metropolis(const float *a, const float *b); /* 0x4520f8 */
extern unsigned char *vaGuberGetObjectByMoby_Metropolis(void *moby);      /* 0x4e1460 */
extern int family2ActorTargetFindPathFallbackUid_Metropolis(
    float radiusSquared, int excludedGroup, unsigned char *sourceMoby);   /* 0x52fb10 */

#define ACTIVE_TARGET_COUNT          40
#define ACTIVE_TARGET_RECORD_WORDS   3
#define ACTIVE_TARGET_UID            0
#define ACTIVE_TARGET_GROUP          1
#define ACTIVE_TARGET_OBJECT         2

#define FAMILY2_OBJECT_UID           0x00
#define FAMILY2_OBJECT_MOBY          0x1C
#define FAMILY2_OBJECT_ACTIVE        0x31

#define PLAYER_GATE_B                0x19E6
#define PLAYER_HEALTH                0x2476
#define PLAYER_LOCAL_MOBY            0x2524
#define PLAYER_ACTIVE_VEHICLE        0x2528
#define PLAYER_GROUP                 0x2548
#define PLAYER_NET_PLAYER            0x2558

#define VEHICLE_OWNER                0x2D0

#define MOBY_POSITION                0x10
#define MOBY_PVARS                   0x68
#define MOBY_OCLASS                  0xAA
#define MOBY_STRIDE                  0x100

static unsigned int family2NearbyDecodeStep5Field(const unsigned char *field)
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

static float family2Absolute(float value)
{
    return value < 0.0f ? -value : value;
}

/* family2ActorTargetFindNearbyUid  1464 bytes / 366 instructions
 * contract : (radius,pathRadius,height,source,excluded,allowPath,preferredMoby) -> selected uid or minus one
 * confidence: high -- three independent float lanes, all table/player gates, preferred-radius expansion, special fallback, sentinel distances, and final arbitration are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : actor/player sentinel distances can reject otherwise valid far targets; several pointers are unchecked
 *
 * ## THREE FLOAT ARGUMENTS ARE ASSIGNED INDEPENDENTLY OF FOUR INTEGER ARGUMENTS
 *
 * `$f12` is the ordinary radius, `$f13` the optional path-fallback radius, and `$f14` the vertical
 * limit. Ghidra exposed only two and mislabeled the third as an ambient input. Integer lanes are
 * source moby, excluded group, allow-path flag, and a preferred moby pointer. Matching that pointer
 * expands ordinary radius squared fourfold.
 *
 * ## THE PLAYER DISTANCE SENTINEL CAN SUPPRESS A VALID ACTOR
 *
 * Actor search starts at distance 999999; player search starts at only 9999. Final arbitration uses
 * the distances whenever either side found a UID. Thus a valid actor farther than 9999 can lose to
 * the still-minus-one player result. Path fallback runs only when both UIDs remain minus one.
 * Active targets require exact record/object identity and skip oClass 0x109d with pvar +0x264 equal
 * 0x539. Players require active status, a different group, decoded +0x19e6 != 0x14, and positive
 * decoded health. An optional match descriptor supplies one additional guber-backed candidate.
 */
int family2ActorTargetFindNearbyUid_Metropolis(
    float radius, float pathFallbackRadius, float heightLimit,
    unsigned char *sourceMoby, int excludeTeamOrGroup,
    int allowPathFallback, unsigned char *preferredMoby)
{
    float radiusSquared = radius * radius;
    float bestActorDistance = 999999.0f;
    float bestPlayerDistance = 9999.0f;
    int bestActorIndex = -1;
    int bestPlayerUid = -1;
    int i;

    for (i = 0; i < ACTIVE_TARGET_COUNT; ++i) {
        int *entry = g_family2ActiveActorTargetTable_Metropolis +
                     i * ACTIVE_TARGET_RECORD_WORDS;
        unsigned char *object;
        unsigned char *moby;
        float distance;
        float allowed;

        if (entry[ACTIVE_TARGET_UID] == 0)
            continue;
        object = (unsigned char *)entry[ACTIVE_TARGET_OBJECT];
        if (object[FAMILY2_OBJECT_ACTIVE] != 1 ||
            *(int *)(object + FAMILY2_OBJECT_UID) != entry[ACTIVE_TARGET_UID] ||
            entry[ACTIVE_TARGET_GROUP] == excludeTeamOrGroup)
            continue;
        moby = *(unsigned char **)(object + FAMILY2_OBJECT_MOBY);
        if (*(short *)(moby + MOBY_OCLASS) == 0x109D &&
            *(int *)(*(unsigned char **)(moby + MOBY_PVARS) + 0x264) == 0x539)
            continue;

        distance = vecDistance3Squared_Metropolis(
            (float *)(sourceMoby + MOBY_POSITION),
            (float *)(moby + MOBY_POSITION));
        allowed = moby == preferredMoby ? radiusSquared * 4.0f : radiusSquared;
        if (distance >= allowed)
            continue;
        if (heightLimit != -1.0f &&
            family2Absolute(*(float *)(sourceMoby + MOBY_POSITION + 8) -
                            *(float *)(moby + MOBY_POSITION + 8)) > heightLimit)
            continue;
        if (distance < bestActorDistance) {
            bestActorDistance = distance;
            bestActorIndex = i;
        }
    }

    for (i = 0; i < 8; ++i) {
        unsigned char *player = vaPlayerStructArray_Metropolis[i];
        unsigned char *vehicle;
        unsigned char *candidateMoby;
        float position[4];
        float distance;
        float allowed;
        union { unsigned int u; float f; } health;

        if (player == 0 || !playerIsActiveOrRecentlyUpdated_Metropolis(player) ||
            *(int *)(player + PLAYER_GROUP) == excludeTeamOrGroup)
            continue;
        if (family2NearbyDecodeStep5Field(player + PLAYER_GATE_B) == 0x14)
            continue;
        health.u = family2NearbyDecodeStep5Field(player + PLAYER_HEALTH);
        if (!(health.f > 0.0f))
            continue;

        vehicle = *(unsigned char **)(player + PLAYER_ACTIVE_VEHICLE);
        candidateMoby = vehicle != 0 ? *(unsigned char **)(vehicle + VEHICLE_OWNER) : 0;
        if (candidateMoby == 0) {
            if (*(void **)(player + PLAYER_NET_PLAYER) == 0 ||
                *(unsigned char **)(player + PLAYER_LOCAL_MOBY) == 0) {
                position[0] = 0.0f;
                position[1] = 0.0f;
                position[2] = 0.0f;
                position[3] = 0.0f;
            } else {
                candidateMoby = *(unsigned char **)(player + PLAYER_LOCAL_MOBY);
                position[0] = *(float *)(candidateMoby + MOBY_POSITION + 0x00);
                position[1] = *(float *)(candidateMoby + MOBY_POSITION + 0x04);
                position[2] = *(float *)(candidateMoby + MOBY_POSITION + 0x08);
                position[3] = *(float *)(candidateMoby + MOBY_POSITION + 0x0C);
            }
        } else {
            position[0] = *(float *)(candidateMoby + MOBY_POSITION + 0x00);
            position[1] = *(float *)(candidateMoby + MOBY_POSITION + 0x04);
            position[2] = *(float *)(candidateMoby + MOBY_POSITION + 0x08);
            position[3] = *(float *)(candidateMoby + MOBY_POSITION + 0x0C);
        }

        distance = vecDistance3Squared_Metropolis(
            (float *)(sourceMoby + MOBY_POSITION), position);
        allowed = radiusSquared;
        if ((vehicle != 0 && *(unsigned char **)(vehicle + VEHICLE_OWNER) == preferredMoby) ||
            *(unsigned char **)(player + PLAYER_LOCAL_MOBY) == preferredMoby) {
            allowed = radiusSquared * 4.0f;
        }
        if (distance >= allowed)
            continue;
        if (heightLimit != -1.0f &&
            family2Absolute(*(float *)(sourceMoby + MOBY_POSITION + 8) - position[2]) >
                heightLimit)
            continue;
        if (distance < bestPlayerDistance) {
            bestPlayerDistance = distance;
            bestPlayerUid = *(int *)player;
        }
    }

    if (*(int *)(g_matchConfig + 0x180) == 0) {
        int firstIndex = *(int *)(g_pathDescriptorBase_Metropolis +
                                 (excludeTeamOrGroup == 0 ? 0x44 : 0x40));
        if (firstIndex != -1) {
            unsigned char *firstMoby =
                vaBEGIN_MOBY_PTR_Metropolis + firstIndex * MOBY_STRIDE;
            int secondIndex = *(int *)(*(unsigned char **)(firstMoby + MOBY_PVARS) + 0xB4);
            if (secondIndex != -1) {
                unsigned char *candidate =
                    vaBEGIN_MOBY_PTR_Metropolis + secondIndex * MOBY_STRIDE;
                float distance = vecDistance3Squared_Metropolis(
                    (float *)(candidate + MOBY_POSITION),
                    (float *)(sourceMoby + MOBY_POSITION));
                if (distance < radiusSquared && distance < bestPlayerDistance &&
                    family2Absolute(*(float *)(candidate + MOBY_POSITION + 8) -
                                    *(float *)(sourceMoby + MOBY_POSITION + 8)) < 15.0f) {
                    unsigned char *guber = vaGuberGetObjectByMoby_Metropolis(candidate);
                    if (guber != 0) {
                        bestPlayerUid = *(int *)guber;
                        bestPlayerDistance = distance;
                    }
                }
            }
        }
    }

    if (bestActorIndex == -1 && bestPlayerUid == -1) {
        if (!allowPathFallback)
            return -1;
        return family2ActorTargetFindPathFallbackUid_Metropolis(
            pathFallbackRadius == -1.0f ? radiusSquared :
                pathFallbackRadius * pathFallbackRadius,
            excludeTeamOrGroup, sourceMoby);
    }
    if (bestActorDistance <= bestPlayerDistance) {
        return g_family2ActiveActorTargetTable_Metropolis[
            bestActorIndex * ACTIVE_TARGET_RECORD_WORDS + ACTIVE_TARGET_UID];
    }
    return bestPlayerUid;
}
