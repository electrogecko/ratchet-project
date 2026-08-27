/* 109d deferred owner/target search and vehicle-transition controller
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;

extern void *family2ObjectAllocOutgoingPacket_Metropolis(void);                 /* 0x531000 */
extern int family2ObjectBuildPacketHeader_Metropolis(
    int kind, int uid, int tag, int subtype, void *packet);                      /* 0x530fc8 */
extern void *vaFindPlayerByHandle_Metropolis(int handle);                       /* 0x4dfc60 */
extern float vecDistance3Squared_Metropolis(const float *a, const float *b);    /* 0x4520f8 */
extern float vecDistance3_Metropolis(const float *a, const float *b);           /* 0x4520a0 */
extern int family2ActorTargetFindNearbyUid_Metropolis(
    void *moby, int team, int enabled, int flags,
    float radius, float selector, float maxHeight);                              /* 0x52fe80 */
extern int family2ActorTargetResolveUidPosition_Metropolis(
    int uid, float *out, int mode, int allowFallback);                           /* 0x530438 */
extern long long vaCollLineFix_Metropolis(
    const float *from, const float *to, int mask, void *ignore, int flags);      /* 0x441b10 */
extern int collisionSegmentIsClear_Metropolis(
    const float *from, const float *to, const float *unused);                    /* 0x483800 */
extern int randomIntRangeInclusive_Metropolis(int low, int high);                /* 0x474740 */
extern int randomIntMod_Metropolis(int modulus);                                /* 0x474710 */
extern void effect109dUpdateGroundProbeGate_Metropolis(void *moby);             /* 0x3e3b80 */
extern void metropolisRecoveredDirectCall_003e7550(Vec4 position);              /* 0x3e7550 */

extern int g_family2PacketTag;                  /* 0x1a5f78 */
extern int g_effectFrameCounter;                /* 0x2412ac */
extern int g_vaCollidedMoby;                    /* 0x25ba18 */
extern unsigned char g_effectPlayerSlots[];     /* 0x22f550, eight * 0xc70 */
extern unsigned char *g_effectActorPaths[];     /* 0x28fe00 */
extern unsigned char vaPlayerObfuscateAddr_Metropolis[]; /* 0x3b6fe0 */

#define MOBY_POSITION            0x0010
#define MOBY_STATE               0x0020
#define MOBY_PVAR                0x0068
#define MOBY_GUBER               0x0090

#define GUBER_UID                0x0000

#define PV_TYPE4_EVENT_PAYLOAD   0x026C
#define PV_SELECTED_TARGET_UID   0x02A4
#define PV_GROUND_PROBE_GATE     0x02B0
#define PV_PATH_TABLE_INDEX      0x02B8
#define PV_ACTOR_TARGET_MODE     0x02C0
#define PV_TARGET_SCAN_TIMER     0x02F0
#define PV_TARGET_SCAN_COUNTER   0x02F8
#define PV_SEARCH_STATE          0x0300
#define PV_ACTIVE_OWNER_HANDLE   0x0304
#define PV_ACTIVE_TARGET_UID     0x0308
#define PV_PATH_NODE_INDEX       0x030C
#define PV_ALTERNATE_SEARCH_MODE 0x033D
#define PV_GROUND_PROBE_POSITION 0x0390

#define PLAYER_PRIMARY_STATE     0x19E4
#define PLAYER_HEALTH            0x2476
#define PLAYER_LOCAL_MOBY        0x2524
#define PLAYER_VEHICLE_CHILD     0x2528
#define PLAYER_NET_PLAYER        0x2558

#define NET_POSITION             0x0180
#define NET_DATA                 0x0004
#define NET_DATA_TEAM            0x0040
#define VEHICLE_CHILD_SLOT       0x02FC

static unsigned int effect109dDecodePlayerA5Deferred(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int i, step;
    if (marker == 0) return 0;
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; ++i, step += 5) {
        buf[i] = vaPlayerObfuscateAddr_Metropolis[
            ((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0] ^
          (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

static float effect109dDecodePlayerHealthDeferred(const unsigned char *field)
{
    unsigned int bits = effect109dDecodePlayerA5Deferred(field);
    return *(float *)&bits;
}

static int effect109dQueueDeferredWord(int uid, int subtype, int word)
{
    int *packet = (int *)family2ObjectAllocOutgoingPacket_Metropolis();
    int header;
    int *payload;
    if (packet == 0) return 0;
    header = family2ObjectBuildPacketHeader_Metropolis(
        1, uid, g_family2PacketTag + 500, subtype, packet);
    payload = (int *)((unsigned char *)packet + header);
    payload[0] = word;
    packet[0] = header + 4;
    return 1;
}

static int effect109dQueueDeferredNoPayload(int uid, int subtype)
{
    int *packet = (int *)family2ObjectAllocOutgoingPacket_Metropolis();
    if (packet == 0) return 0;
    packet[0] = family2ObjectBuildPacketHeader_Metropolis(
        1, uid, g_family2PacketTag + 500, subtype, packet);
    return 1;
}

static int effect109dQueueDeferredPosition(int uid, int subtype, const Vec4 *position)
{
    int *packet = (int *)family2ObjectAllocOutgoingPacket_Metropolis();
    int header;
    if (packet == 0) return 0;
    header = family2ObjectBuildPacketHeader_Metropolis(
        1, uid, g_family2PacketTag + 500, subtype, packet);
    *(Vec4 *)((unsigned char *)packet + header) = *position;
    packet[0] = header + 16;
    return 1;
}

static int effect109dFindTargetDeferred(
    unsigned char *moby, int team, float radius)
{
    /* `$f13=-1` is absent from every Ghidra rendering of this helper. */
    return family2ActorTargetFindNearbyUid_Metropolis(
        moby, team, 1, 0, radius, -1.0f, 30.0f);
}

static int effect109dTargetHasLineOfSight(
    unsigned char *moby, int targetUid, Vec4 *targetPosition)
{
    Vec4 source;
    int resolvedTarget;
    if (targetUid == -1) return 0;
    resolvedTarget = family2ActorTargetResolveUidPosition_Metropolis(
        targetUid, (float *)targetPosition, -1, 1);
    if (resolvedTarget == 0) return 0;
    source = *(Vec4 *)(moby + MOBY_POSITION);
    source.z += 0.5f;
    targetPosition->z += 0.1f;
    if (vaCollLineFix_Metropolis(
            (const float *)&source, (const float *)targetPosition,
            0x10, moby, 0) == 0) return 1;
    return g_vaCollidedMoby != 0 && g_vaCollidedMoby == resolvedTarget;
}

static int effect109dAdvanceScanCounter(unsigned char *p)
{
    int next = *(int *)(p + PV_TARGET_SCAN_COUNTER) + 1;
    *(int *)(p + PV_TARGET_SCAN_COUNTER) = next;
    if (next > 60) *(int *)(p + PV_TARGET_SCAN_COUNTER) = 0;
    return next;
}

static void effect109dCheckVehicleEntry(
    unsigned char *p, int actorUid)
{
    unsigned char *player = (unsigned char *)vaFindPlayerByHandle_Metropolis(
        *(int *)(p + PV_ACTIVE_OWNER_HANDLE));
    unsigned char *vehicle;
    if (player == 0) return;
    vehicle = *(unsigned char **)(player + PLAYER_VEHICLE_CHILD);
    if (vehicle == 0 || *(short *)(vehicle + VEHICLE_CHILD_SLOT) == 2) return;
    if (effect109dQueueDeferredNoPayload(actorUid, 4))
        *(int *)(p + PV_SEARCH_STATE) = 0x1B;
}

/* effect109dDeferredTargetSearch  2832 bytes / 708 instructions
 * contract : (void *moby) -> void
 * confidence: high
 * matchable: unlikely -- obfuscated player fields, mixed float lanes, and packet back-patching
 * risks    : the eight global player-slot records and alternate-mode ground event remain structural
 *
 * ## ONE STATE FIELD DRIVES TWO DIFFERENT CONTROLLERS
 *
 * Pvar byte `+0x33d` selects alternate mode. There states 1/12 perform target/path searches and
 * can emit subtype 1, 3, or 7 packets. Normal mode uses states 1,2,7,12,23,24,27 for owner
 * selection, target visibility, and vehicle transitions. All four target searches carry three
 * float lanes `(radius,-1,30)`; Ghidra consistently loses the middle `-1`.
 *
 * ## COLLISION WITH THE RESOLVED TARGET COUNTS AS VISIBLE
 *
 * The line test raises the source by 0.5 and target by 0.1. No hit is visible; a hit is also
 * accepted when global collision moby `0x25ba18` equals the object returned by UID resolution.
 * State 12 sends a changed target only when it is visible or is already `-1`. Once per 64-way
 * frame shard, an unchanged target is forcibly cleared when the separate segment-clear test fails.
 */
void effect109dDeferredTargetSearch_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *p;
    int actorUid;
    int state;
    if (moby == 0) return;
    p = *(unsigned char **)(moby + MOBY_PVAR);
    actorUid = **(int **)(moby + MOBY_GUBER);

    if (p[PV_ALTERNATE_SEARCH_MODE] != 0) {
        int targetUid;
        if (*(int *)(p + PV_SEARCH_STATE) == 0)
            *(int *)(p + PV_SEARCH_STATE) = 1;
        state = *(int *)(p + PV_SEARCH_STATE);
        if (state == 1) {
            int team = *(int *)(p + PV_ACTOR_TARGET_MODE);
            if (team != -1) {
                targetUid = effect109dFindTargetDeferred(moby, team, 35.0f);
                if (targetUid != -1 &&
                    effect109dQueueDeferredWord(actorUid, 1, targetUid)) {
                    *(int *)(p + PV_SEARCH_STATE) = 12;
                    *(int *)(p + PV_SELECTED_TARGET_UID) = targetUid;
                }
                return;
            }
            if (randomIntMod_Metropolis(2499999) == 0)
                effect109dUpdateGroundProbeGate_Metropolis(moby);
            if (*(int *)(p + PV_GROUND_PROBE_GATE) != 0) {
                Vec4 position = *(Vec4 *)(p + PV_GROUND_PROBE_POSITION);
                *(int *)(p + PV_GROUND_PROBE_GATE) = 0;
                if (effect109dQueueDeferredPosition(actorUid, 7, &position)) {
                    metropolisRecoveredDirectCall_003e7550(position);
                }
            }
            return;
        }
        if (state != 12) return;
        {
            int pathIndex = *(int *)(p + PV_PATH_TABLE_INDEX);
            unsigned char *path = pathIndex == -1 ? 0 : g_effectActorPaths[pathIndex];
            int node = *(int *)(p + PV_PATH_NODE_INDEX);
            targetUid = effect109dFindTargetDeferred(
                moby, *(int *)(p + PV_ACTOR_TARGET_MODE), 42.0f);
            if (targetUid != *(int *)(p + PV_SELECTED_TARGET_UID)) {
                if (!effect109dQueueDeferredWord(actorUid, 1, targetUid)) return;
                *(int *)(p + PV_SEARCH_STATE) = 12;
                *(int *)(p + PV_SELECTED_TARGET_UID) = targetUid;
            }
            if (targetUid == -1) {
                *(int *)(p + PV_SEARCH_STATE) = 1;
                return;
            }
            if (pathIndex == -1) return;
            if (vecDistance3_Metropolis(
                    (const float *)(moby + MOBY_POSITION),
                    (const float *)(path + 0x10 + node * 0x10)) < 0.5f) {
                Vec4 targetPosition;
                int count;
                int i;
                float best = 99999.0f;
                if (family2ActorTargetResolveUidPosition_Metropolis(
                        targetUid, (float *)&targetPosition, -1, 1) == 0) return;
                count = *(int *)path;
                for (i = 0; i < count; ++i) {
                    float distance = vecDistance3_Metropolis(
                        (const float *)&targetPosition,
                        (const float *)(path + 0x10 + i * 0x10));
                    if (distance < best) {
                        best = distance;
                        node = i;
                    }
                }
            }
            if (*(int *)(p + PV_PATH_TABLE_INDEX) != -1 &&
                node != *(int *)(p + PV_PATH_NODE_INDEX)) {
                *(int *)(p + PV_PATH_NODE_INDEX) = node;
                (void)effect109dQueueDeferredWord(actorUid, 3, node);
            }
            return;
        }
    }

    state = *(int *)(p + PV_SEARCH_STATE);
    if (state == 0) {
        *(int *)(p + PV_ACTIVE_OWNER_HANDLE) = -1;
        *(int *)(p + PV_SEARCH_STATE) = 1;
        *(int *)(p + PV_ACTIVE_TARGET_UID) = -1;
        state = 1;
    }

    if (state == 1) {
        float best = 99999.0f;
        int chosen = -1;
        int i;
        for (i = 0; i < 8; ++i) {
            unsigned char *slot = g_effectPlayerSlots + i * 0xC70;
            unsigned char *owner = *(unsigned char **)(slot + 4);
            unsigned char *player;
            Vec4 position;
            float distance;
            if (owner == 0) continue;
            player = (unsigned char *)vaFindPlayerByHandle_Metropolis(
                *(int *)(owner + 0x38));
            if (player == 0) continue;
            {
                unsigned char *net = *(unsigned char **)(player + PLAYER_NET_PLAYER);
                if (net == 0) {
                    unsigned char *localMoby = *(unsigned char **)(player + PLAYER_LOCAL_MOBY);
                    position = *(Vec4 *)(localMoby + MOBY_POSITION);
                } else {
                    position = *(Vec4 *)(net + NET_POSITION);
                }
            }
            distance = vecDistance3Squared_Metropolis(
                (const float *)(moby + MOBY_POSITION), (const float *)&position);
            if (distance <= best &&
                (*(int *)(p + PV_ACTOR_TARGET_MODE) == -1 ||
                 *(int *)(owner + 0x40) == *(int *)(p + PV_ACTOR_TARGET_MODE))) {
                best = distance;
                chosen = i;
            }
        }
        if (best < 400.0f) {
            unsigned char *owner = *(unsigned char **)(
                g_effectPlayerSlots + chosen * 0xC70 + 4);
            int handle = *(int *)(owner + 0x38);
            if (effect109dQueueDeferredWord(actorUid, 0, handle)) {
                *(int *)(p + PV_ACTIVE_OWNER_HANDLE) = handle;
                *(int *)(p + PV_SEARCH_STATE) = 0x17;
            }
        }
        return;
    }

    if (state == 2) {
        int handle = *(int *)(p + PV_TYPE4_EVENT_PAYLOAD);
        if (effect109dQueueDeferredWord(actorUid, 0, handle)) {
            *(int *)(p + PV_ACTIVE_OWNER_HANDLE) = handle;
            *(int *)(p + PV_SEARCH_STATE) = 0x17;
        }
        return;
    }

    if (state == 12) {
        int timer = *(int *)(p + PV_TARGET_SCAN_TIMER) + 1;
        *(int *)(p + PV_TARGET_SCAN_TIMER) = timer;
        if (timer > 30) {
            unsigned char *player;
            int targetUid = -1;
            int visible = 0;
            Vec4 targetPosition;
            *(int *)(p + PV_TARGET_SCAN_TIMER) = 0;
            player = (unsigned char *)vaFindPlayerByHandle_Metropolis(
                *(int *)(p + PV_ACTIVE_OWNER_HANDLE));
            if (player != 0 && *(unsigned char **)(player + PLAYER_NET_PLAYER) != 0) {
                unsigned char *net = *(unsigned char **)(player + PLAYER_NET_PLAYER);
                unsigned char *data = *(unsigned char **)(net + NET_DATA);
                targetUid = effect109dFindTargetDeferred(
                    moby, *(int *)(data + NET_DATA_TEAM), 48.0f);
            }
            effect109dAdvanceScanCounter(p);
            if (*(int *)(p + PV_SELECTED_TARGET_UID) == targetUid) {
                if ((g_effectFrameCounter & 0x3F) ==
                    (((unsigned int)(unsigned long)moby >> 8) & 0x3F) &&
                    family2ActorTargetResolveUidPosition_Metropolis(
                        targetUid, (float *)&targetPosition, -1, 1) != 0 &&
                    !collisionSegmentIsClear_Metropolis(
                        (const float *)(moby + MOBY_POSITION),
                        (const float *)&targetPosition, 0)) {
                    targetUid = -1;
                    if (!effect109dQueueDeferredWord(actorUid, 1, targetUid)) return;
                    *(int *)(p + PV_SEARCH_STATE) = 12;
                    *(int *)(p + PV_SELECTED_TARGET_UID) = targetUid;
                }
            } else {
                visible = effect109dTargetHasLineOfSight(moby, targetUid, &targetPosition);
                if (visible || targetUid == -1) {
                    if (!effect109dQueueDeferredWord(actorUid, 1, targetUid)) return;
                    *(int *)(p + PV_SEARCH_STATE) = 12;
                    *(int *)(p + PV_SELECTED_TARGET_UID) = targetUid;
                }
            }
            if (targetUid == -1) *(int *)(p + PV_SEARCH_STATE) = 0x17;
        }
        effect109dCheckVehicleEntry(p, actorUid);
        return;
    }

    if (state == 0x17) {
        unsigned char *player;
        int targetUid = -1;
        Vec4 targetPosition;
        if (moby[MOBY_STATE] == 0x18)
            *(int *)(p + PV_SEARCH_STATE) = 0x18;
        player = (unsigned char *)vaFindPlayerByHandle_Metropolis(
            *(int *)(p + PV_ACTIVE_OWNER_HANDLE));
        if (player != 0 && *(unsigned char **)(player + PLAYER_NET_PLAYER) != 0) {
            unsigned char *net = *(unsigned char **)(player + PLAYER_NET_PLAYER);
            unsigned char *data = *(unsigned char **)(net + NET_DATA);
            targetUid = effect109dFindTargetDeferred(
                moby, *(int *)(data + NET_DATA_TEAM), 43.0f);
        }
        effect109dAdvanceScanCounter(p);
        if (effect109dTargetHasLineOfSight(moby, targetUid, &targetPosition)) {
            if (effect109dQueueDeferredWord(actorUid, 1, targetUid)) {
                *(int *)(p + PV_SEARCH_STATE) = 12;
                *(int *)(p + PV_SELECTED_TARGET_UID) = targetUid;
            }
            return;
        }
        effect109dCheckVehicleEntry(p, actorUid);
        return;
    }

    if (state == 0x18) {
        if (moby[MOBY_STATE] == 0x18) return;
        *(int *)(p + PV_SEARCH_STATE) = 0x17;
        return;
    }
    if (state == 7) {
        *(int *)(p + PV_SEARCH_STATE) = 0x17;
        return;
    }
    if (state == 0x1B) {
        unsigned char *player = (unsigned char *)vaFindPlayerByHandle_Metropolis(
            *(int *)(p + PV_ACTIVE_OWNER_HANDLE));
        unsigned char *localMoby;
        Vec4 position;
        if (player == 0 || *(unsigned char **)(player + PLAYER_VEHICLE_CHILD) != 0) return;
        if (effect109dDecodePlayerA5Deferred(player + PLAYER_PRIMARY_STATE) == 0x39) return;
        if (!(effect109dDecodePlayerHealthDeferred(player + PLAYER_HEALTH) > 0.0f)) return;
        localMoby = *(unsigned char **)(player + PLAYER_LOCAL_MOBY);
        position = *(Vec4 *)(localMoby + MOBY_POSITION);
        position.x += (float)randomIntRangeInclusive_Metropolis(3, 7);
        position.y += (float)randomIntRangeInclusive_Metropolis(3, 7);
        if (effect109dQueueDeferredPosition(actorUid, 5, &position))
            *(int *)(p + PV_SEARCH_STATE) = 7;
    }
}
