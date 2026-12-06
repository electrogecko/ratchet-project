/* Player-group moby collection
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *vaPlayerStructArray_Metropolis[8]; /* 0x2494a0 */
extern Moby *g_funcPlayerGroupMobyList_Metropolis[];      /* 0x2f76c0 */
extern unsigned char g_funcPlayerGroupRecords_Metropolis[]; /* 0x337378, stride 0x44 */

static Moby *funcPlayerCurrentMoby(unsigned char *player)
{
    unsigned char *state = *(unsigned char **)(player + 0x2528);

    if (state == 0)
        return *(Moby **)(player + 0x2524);
    return *(Moby **)(state + 0x2D0);
}

/* func_0050B230  85 instructions
 * contract : player -> null-terminated list of mobies sharing its group field
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : fixed output has no capacity check; player and record pointers are trusted
 *
 * ## COLLECTS GROUP PLAYERS, ACTIVE RECORD MOBIES, OPTIONAL CHILDREN, THEN THE CALLER
 *
 * The group key is player +0x2548. First, all eight player slots with the
 * same key contribute their current moby. Fifty 0x44-byte records then contribute
 * active matching mobies; class 0x109f also contributes its pVar +0x270 child when
 * that child is class 0x109e. The caller's current moby is appended last, followed
 * by null. Retail does not deduplicate any entry.
 */
Moby **func_0050B230(unsigned char *player)
{
    int group = *(int *)(player + 0x2548);
    int count = 0;
    int i;

    for (i = 0; i < 8; ++i) {
        unsigned char *other = vaPlayerStructArray_Metropolis[i];
        if (other != 0 && *(int *)(other + 0x2548) == group)
            g_funcPlayerGroupMobyList_Metropolis[count++] =
                funcPlayerCurrentMoby(other);
    }

    for (i = 0; i < 50; ++i) {
        unsigned char *record = g_funcPlayerGroupRecords_Metropolis + i * 0x44;

        if (record[0x19] == 1 && *(int *)(record + 0x00) == group) {
            Moby *moby = *(Moby **)(record + 0x04);
            if (moby != 0) {
                g_funcPlayerGroupMobyList_Metropolis[count++] = moby;
                if (moby->oClass == 0x109F && moby->pVar != 0) {
                    Moby *child = *(Moby **)((unsigned char *)moby->pVar + 0x270);
                    if (child != 0 && child->oClass == 0x109E)
                        g_funcPlayerGroupMobyList_Metropolis[count++] = child;
                }
            }
        }
    }

    g_funcPlayerGroupMobyList_Metropolis[count++] = funcPlayerCurrentMoby(player);
    g_funcPlayerGroupMobyList_Metropolis[count] = 0;
    return g_funcPlayerGroupMobyList_Metropolis;
}
