/* 109f deferred actor-target and path-node selection
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct PathPointTable { int count; int pad[3]; Vec4 points[1]; } PathPointTable;

extern int family2ActorTargetFindNearbyUid_Metropolis(
    float radius, float minHeight, float maxHeight,
    void *moby, int targetMode, int mode, int filter);                          /* 0x52fe80 */
extern void *family2ObjectAllocOutgoingPacket_Metropolis(void);                 /* 0x531000 */
extern int family2ObjectBuildPacketHeader_Metropolis(
    int kind, unsigned long long id, int tag, int type, void *packet);           /* 0x530fc8 */
extern float vecDistance3_Metropolis(const float *a, const float *b);           /* 0x4520a0 */
extern int randomIntMod_Metropolis(int limit);                                  /* 0x474710 */
extern int family2ActorTargetResolveUidPosition_Metropolis(
    int uid, float *out, int mode, int allowFallback);                          /* 0x530438 */
extern int randomIntRangeInclusive_Metropolis(int lo, int hi);                  /* 0x474740 */

extern int g_family2PacketTag;                  /* 0x1a5f78 */
extern int g_effectGameMode;                    /* 0x24145c */
extern PathPointTable *g_effectPathPointTables[]; /* 0x28fe00 */

#define MOBY_POSITION       0x0010
#define MOBY_PVAR           0x0068
#define MOBY_GUBER          0x0090
#define GUBER_UID           0x0000

#define PV_TARGET_FILTER         0x02A0
#define PV_SELECTED_TARGET_UID   0x02B4
#define PV_PATH_TABLE_INDEX      0x02C8
#define PV_TARGET_SEARCH_RADIUS  0x02C0
#define PV_ACTOR_TARGET_MODE     0x02F0
#define PV_PATH_TARGET_INDEX     0x036C
#define PV_PATH_CURRENT_INDEX    0x0370
#define PV_DEFERRED_TARGET_STATE 0x0360
#define PV_PATH_DIRECTION        0x03DC

static int effect109fQueueTargetPacket(
    int actorUid, int subtype, int tag, const int *words, int wordCount)
{
    int *packet = (int *)family2ObjectAllocOutgoingPacket_Metropolis();
    int header;
    int *payload;
    int i;
    if (packet == 0) return 0;
    header = family2ObjectBuildPacketHeader_Metropolis(
        1, (unsigned int)actorUid, tag, subtype, packet);
    payload = (int *)((unsigned char *)packet + header);
    for (i = 0; i < wordCount; ++i) payload[i] = words[i];
    packet[0] = header + wordCount * 4;
    return packet[0];
}

/* effect109fDeferredTargetSearch  1172 bytes / 293 instructions
 * contract : (void *moby) -> int (incidental `$2` residue; only unexpected state deliberately 2)
 * confidence: high
 * matchable: unlikely -- four packet shapes, random path walking, and return-register residue
 * risks    : return residue is intentionally represented only at the semantic level
 *
 * ## NEARBY SEARCH HAS THREE FLOAT LANES
 *
 * Both queries pass `(radius,-1,maxHeight)` where maxHeight is ten only in game modes 0x2d/0x37,
 * otherwise -1. Ghidra drops the fixed middle lane. State one searches at base radius and, on a
 * miss, may move along a path once per 99-way random hit. State two searches at radius+7, returns
 * to state one on target loss, and may steer its path index one node toward the node nearest the
 * resolved target.
 *
 * Type-zero packets carry selected UID; type three carries `(newPath,oldPath)`; type two carries
 * the stepped path index and randomizes its tag by 0..300. Every header takes packet in hidden `$8`.
 */
int effect109fDeferredTargetSearch_Metropolis(void *mobyPtr)
{
    unsigned char *moby = (unsigned char *)mobyPtr;
    unsigned char *p;
    unsigned char *guber;
    int actorUid;
    int state;
    float maxHeight;
    int found;
    int residue = -1;

    if (moby == 0) return residue;
    p = *(unsigned char **)(moby + MOBY_PVAR);
    guber = *(unsigned char **)(moby + MOBY_GUBER);
    actorUid = *(int *)(guber + GUBER_UID);
    state = *(int *)(p + PV_DEFERRED_TARGET_STATE);
    if (state == 0) {
        *(int *)(p + PV_DEFERRED_TARGET_STATE) = 1;
        state = 1;
    }
    if (state != 1 && state != 2) return 2;

    maxHeight = (g_effectGameMode == 0x2D || g_effectGameMode == 0x37) ? 10.0f : -1.0f;
    if (state == 1) {
        if (*(int *)(p + PV_ACTOR_TARGET_MODE) == -1) return -1;
        found = family2ActorTargetFindNearbyUid_Metropolis(
            *(float *)(p + PV_TARGET_SEARCH_RADIUS), -1.0f, maxHeight,
            moby, *(int *)(p + PV_ACTOR_TARGET_MODE), 0,
            *(int *)(p + PV_TARGET_FILTER));
        residue = found;
        if (found != -1) {
            int word = found;
            residue = effect109fQueueTargetPacket(
                actorUid, 0, g_family2PacketTag + 500, &word, 1);
            if (residue != 0) {
                *(int *)(p + PV_DEFERRED_TARGET_STATE) = 2;
                *(int *)(p + PV_SELECTED_TARGET_UID) = found;
            }
            return residue;
        }
        if (*(int *)(p + PV_PATH_TABLE_INDEX) != -1) {
            PathPointTable *table = g_effectPathPointTables[*(int *)(p + PV_PATH_TABLE_INDEX)];
            int oldIndex = *(int *)(p + PV_PATH_CURRENT_INDEX);
            if (oldIndex == -1 || vecDistance3_Metropolis(
                    (const float *)(moby + MOBY_POSITION),
                    (const float *)&table->points[oldIndex]) < 1.0f) {
                residue = randomIntMod_Metropolis(99);
                if (residue == 0) {
                    int direction = *(int *)(p + PV_PATH_DIRECTION);
                    int next;
                    int words[2];
                    if (direction == 0) direction = 1;
                    next = oldIndex + direction;
                    if (next > table->count - 1) {
                        direction = -1;
                        next = table->count - 2;
                    }
                    if (next < 0) {
                        direction = 1;
                        next = 0;
                    }
                    *(int *)(p + PV_PATH_DIRECTION) = direction;
                    if (next != oldIndex) {
                        *(int *)(p + PV_PATH_TARGET_INDEX) = next;
                        *(int *)(p + PV_PATH_CURRENT_INDEX) = next;
                        words[0] = next;
                        words[1] = oldIndex;
                        residue = effect109fQueueTargetPacket(
                            actorUid, 3, g_family2PacketTag + 500, words, 2);
                    }
                }
            }
        }
        return residue;
    }

    {
        int tableIndex = *(int *)(p + PV_PATH_TABLE_INDEX);
        PathPointTable *table = tableIndex == -1 ? 0 : g_effectPathPointTables[tableIndex];
        int targetIndex = *(int *)(p + PV_PATH_TARGET_INDEX);
        found = family2ActorTargetFindNearbyUid_Metropolis(
            *(float *)(p + PV_TARGET_SEARCH_RADIUS) + 7.0f, -1.0f, maxHeight,
            moby, *(int *)(p + PV_ACTOR_TARGET_MODE), 0,
            *(int *)(p + PV_TARGET_FILTER));
        if (*(int *)(p + PV_SELECTED_TARGET_UID) != found) {
            int word = found;
            residue = effect109fQueueTargetPacket(
                actorUid, 0, g_family2PacketTag + 500, &word, 1);
            if (residue == 0) return 0;
            *(int *)(p + PV_DEFERRED_TARGET_STATE) = 2;
            *(int *)(p + PV_SELECTED_TARGET_UID) = found;
        }
        if (found == -1) {
            *(int *)(p + PV_DEFERRED_TARGET_STATE) = 1;
            return 1;
        }
        if (tableIndex == -1) return -1;

        if (table != 0 && vecDistance3_Metropolis(
                (const float *)(moby + MOBY_POSITION),
                (const float *)&table->points[targetIndex]) < 0.5f &&
            randomIntMod_Metropolis(99) == 0) {
            Vec4 targetPosition;
            if (!family2ActorTargetResolveUidPosition_Metropolis(
                    *(int *)(p + PV_SELECTED_TARGET_UID), (float *)&targetPosition, -1, 1)) {
                return 0;
            }
            if (table->count > 0) {
                float bestDistance = 99999.0f;
                int bestIndex = targetIndex;
                int i;
                for (i = 0; i < table->count; ++i) {
                    float distance = vecDistance3_Metropolis(
                        (const float *)&targetPosition, (const float *)&table->points[i]);
                    if (distance < bestDistance) {
                        bestDistance = distance;
                        bestIndex = i;
                    }
                }
                targetIndex = bestIndex;
            }
        }

        if (targetIndex != *(int *)(p + PV_PATH_TARGET_INDEX)) {
            int oldIndex = *(int *)(p + PV_PATH_TARGET_INDEX);
            int next = targetIndex < oldIndex ? oldIndex - 1 : oldIndex + 1;
            int *packet;
            int header;
            int *payload;
            *(int *)(p + PV_PATH_CURRENT_INDEX) = next;
            *(int *)(p + PV_PATH_TARGET_INDEX) = next;
            packet = (int *)family2ObjectAllocOutgoingPacket_Metropolis();
            if (packet == 0) return 0;
            /* Retail allocates before advancing the RNG. */
            header = family2ObjectBuildPacketHeader_Metropolis(
                1, (unsigned int)actorUid,
                g_family2PacketTag + randomIntRangeInclusive_Metropolis(0, 300) + 500,
                2, packet);
            payload = (int *)((unsigned char *)packet + header);
            payload[0] = next;
            packet[0] = header + 4;
            residue = packet[0];
        }
    }
    return residue;
}
