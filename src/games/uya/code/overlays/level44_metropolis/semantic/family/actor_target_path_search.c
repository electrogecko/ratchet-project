/* Family-two actor-target path fallback searches (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_family2ActorTargetSearchTable_Metropolis[];                  /* 0x33fb30 */
extern unsigned short *g_pathListHeads_Metropolis[256];                   /* 0x28eaa0 */
extern int g_pathListMaximumIndex_Metropolis;                             /* 0x248618 */
extern unsigned char *g_pathDescriptorBase_Metropolis;                    /* 0x34f4ec */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;                        /* 0x2485dc */
extern float vecDistanceSquared_Metropolis(const float *a, const float *b); /* 0x4520d0 */
extern int vaGuberGetUID_Metropolis(void *moby);                          /* 0x4e1430 */

#define SEARCH_RECORD_WORDS          3
#define SEARCH_CONTROL_PATH          0
#define SEARCH_TEAM_PATH             1
#define SEARCH_SELECTOR              2
#define FALLBACK_SCAN_COUNT          15

#define MOBY_POSITION                0x10
#define MOBY_STATE                   0x20
#define MOBY_OCLASS                  0xAA
#define MOBY_STRIDE                  0x100

int family2ActorTargetFindNearestPathListUid_Metropolis(
    float radiusSquared, int teamOrGroup, unsigned char *sourceMoby,
    int pathListIndex);

/* family2ActorTargetFindNearestPathListUid  420 bytes / 105 instructions
 * contract : (radiusSquared,unused,source,pathIndex) -> nearest valid path moby's uid, else minus one
 * confidence: high -- byte mask, path guards, 15-bit handles, state sets, nearest tie rule, terminator, and final threshold are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : teamOrGroup is ABI-live but unused; path storage relies on a signed-ushort terminator convention
 *
 * Path index is truncated to eight bits. Each 16-bit list element uses its low 15 bits as a moby
 * index; a negative signed element terminates unless advancing the cursor wraps exactly to the list
 * head. Class 0x1a63 accepts states 2..5, all others 2..4. Equal distances retain the earlier
 * candidate. Even the nearest is returned only when distance is at most 75 percent of the supplied
 * squared radius; the second integer parameter is never read.
 */
int family2ActorTargetFindNearestPathListUid_Metropolis(
    float radiusSquared, int teamOrGroup, unsigned char *sourceMoby,
    int pathListIndex)
{
    unsigned int index = (unsigned int)pathListIndex & 0xFF;
    unsigned short *cursor = g_pathListHeads_Metropolis[index];
    unsigned char *best = 0;
    float bestDistance = 99999.0f;

    (void)teamOrGroup;
    if (index != 0xFF && (int)index <= g_pathListMaximumIndex_Metropolis &&
        cursor != 0) {
        for (;;) {
            unsigned short encoded = *cursor;
            unsigned char *candidate =
                vaBEGIN_MOBY_PTR_Metropolis + (encoded & 0x7FFF) * MOBY_STRIDE;
            unsigned short *next;

            if (candidate == 0)
                break;
            if ((*(short *)(candidate + MOBY_OCLASS) == 0x1A63 &&
                 (unsigned int)(candidate[MOBY_STATE] - 2) < 4) ||
                (*(short *)(candidate + MOBY_OCLASS) != 0x1A63 &&
                 (unsigned int)(candidate[MOBY_STATE] - 2) < 3)) {
                float distance = vecDistanceSquared_Metropolis(
                    (float *)(sourceMoby + MOBY_POSITION),
                    (float *)(candidate + MOBY_POSITION));
                if (distance < bestDistance) {
                    bestDistance = distance;
                    best = candidate;
                }
            }

            next = cursor + 1;
            if (index == 0xFF || (int)index > g_pathListMaximumIndex_Metropolis ||
                next == 0)
                break;
            if ((short)encoded < 0 && next != g_pathListHeads_Metropolis[index])
                break;
            cursor = next;
        }
    }

    if (best != 0 && bestDistance <= radiusSquared * 0.75f)
        return vaGuberGetUID_Metropolis(best);
    return -1;
}

/* family2ActorTargetFindPathFallbackUid  452 bytes / 113 instructions
 * contract : (radiusSquared,excludedGroup,source) -> first qualifying path-search uid, else minus one
 * confidence: high -- 15-entry bound, packed sentinel exit, both descriptor lanes, distance gates, and asymmetric returns are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : team-lane failure returns immediately while control-lane UID zero/minus one continues
 *
 * ## THE TWO PATH LANES HANDLE FAILED NEAREST SEARCHES DIFFERENTLY
 *
 * Only the first 15 of the 30 search records are examined, and the first record with both path
 * lanes minus one terminates the packed scan. A control-lane candidate rejects nearest results zero
 * and minus one then continues. A team-lane candidate returns the nearest result immediately,
 * including zero or minus one, so it can prevent later records from being considered. Descriptor
 * group and reference-moby offsets also differ between the lanes.
 */
int family2ActorTargetFindPathFallbackUid_Metropolis(
    float radiusSquared, int teamOrGroup, unsigned char *sourceMoby)
{
    int i;
    for (i = 0; i < FALLBACK_SCAN_COUNT; ++i) {
        int *entry = g_family2ActorTargetSearchTable_Metropolis +
                     i * SEARCH_RECORD_WORDS;

        if (entry[SEARCH_CONTROL_PATH] == -1 && entry[SEARCH_TEAM_PATH] == -1)
            return -1;

        if (entry[SEARCH_CONTROL_PATH] != -1) {
            unsigned char *descriptor =
                g_pathDescriptorBase_Metropolis + entry[SEARCH_CONTROL_PATH] * 4;
            if (*(int *)(descriptor + 0x88) != teamOrGroup) {
                unsigned char *referenceMoby = vaBEGIN_MOBY_PTR_Metropolis +
                    *(int *)(descriptor + 0x40) * MOBY_STRIDE;
                if (vecDistanceSquared_Metropolis(
                        (float *)(sourceMoby + MOBY_POSITION),
                        (float *)(referenceMoby + MOBY_POSITION)) < radiusSquared) {
                    int uid = family2ActorTargetFindNearestPathListUid_Metropolis(
                        radiusSquared, teamOrGroup, sourceMoby,
                        (unsigned char)entry[SEARCH_SELECTOR]);
                    if (uid != -1 && uid != 0)
                        return uid;
                }
            }
        } else if (entry[SEARCH_TEAM_PATH] != -1) {
            unsigned char *descriptor =
                g_pathDescriptorBase_Metropolis + entry[SEARCH_TEAM_PATH] * 4;
            if (*(int *)(descriptor + 0xA8) != teamOrGroup) {
                unsigned char *referenceMoby = vaBEGIN_MOBY_PTR_Metropolis +
                    *(int *)(descriptor + 0x60) * MOBY_STRIDE;
                if (vecDistanceSquared_Metropolis(
                        (float *)(sourceMoby + MOBY_POSITION),
                        (float *)(referenceMoby + MOBY_POSITION)) < radiusSquared) {
                    return family2ActorTargetFindNearestPathListUid_Metropolis(
                        radiusSquared, teamOrGroup, sourceMoby,
                        (unsigned char)entry[SEARCH_SELECTOR]);
                }
            }
        }
    }
    return -1;
}
