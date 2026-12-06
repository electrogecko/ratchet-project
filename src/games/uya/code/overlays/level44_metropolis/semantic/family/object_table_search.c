/* Family-two object and callback table searches (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_family2ObjectTable_Metropolis[];                     /* 0x337360 */
extern unsigned char g_family2ObjectClassCallbackTable_Metropolis[];        /* 0x3380b0 */

#define FAMILY2_OBJECT_COUNT       50
#define FAMILY2_OBJECT_STRIDE      0x44
#define FAMILY2_OBJECT_UID         0x00
#define FAMILY2_OBJECT_MOBY        0x1C
#define FAMILY2_OBJECT_ACTIVE      0x31
#define FAMILY2_CALLBACK_COUNT     10
#define FAMILY2_CALLBACK_STRIDE    0x10

/* family2ObjectFindByUid  72 bytes / 18 instructions
 * contract : (uid) -> first active object record with matching uid, else null
 * confidence: high -- base/end addresses, exact active value, stride, comparison, and exits are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : remaining record fields are intentionally untyped
 *
 * ## LOOKUPS REQUIRE ACTIVE TO EQUAL EXACTLY ONE
 *
 * Values other than zero and one are neither returned by lookup nor considered free by the free
 * slot search below. Retail scans all 50 records in ascending address order.
 */
void *family2ObjectFindByUid_Metropolis(int uid)
{
    int i;
    for (i = 0; i < FAMILY2_OBJECT_COUNT; ++i) {
        unsigned char *record =
            g_family2ObjectTable_Metropolis + i * FAMILY2_OBJECT_STRIDE;
        if (*(unsigned char *)(record + FAMILY2_OBJECT_ACTIVE) == 1 &&
            *(int *)(record + FAMILY2_OBJECT_UID) == uid)
            return record;
    }
    return 0;
}

/* family2ObjectFindByMoby  72 bytes / 18 instructions
 * contract : (moby) -> first active object record whose +0x1c pointer matches, else null
 * confidence: high -- byte gate, pointer field, 50-entry bound, and stride match the UID twin
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none beyond the neutral record typing
 */
void *family2ObjectFindByMoby_Metropolis(void *moby)
{
    int i;
    for (i = 0; i < FAMILY2_OBJECT_COUNT; ++i) {
        unsigned char *record =
            g_family2ObjectTable_Metropolis + i * FAMILY2_OBJECT_STRIDE;
        if (*(unsigned char *)(record + FAMILY2_OBJECT_ACTIVE) == 1 &&
            *(void **)(record + FAMILY2_OBJECT_MOBY) == moby)
            return record;
    }
    return 0;
}

/* family2ObjectFindFreeSlot  56 bytes / 14 instructions
 * contract : () -> first record index whose active byte is zero, else minus one
 * confidence: high -- byte address, branch-likely increment, 50-entry bound, and return are direct
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : active values above one are deliberately skipped rather than reclaimed
 */
int family2ObjectFindFreeSlot_Metropolis(void)
{
    int i;
    for (i = 0; i < FAMILY2_OBJECT_COUNT; ++i) {
        if (*(unsigned char *)(g_family2ObjectTable_Metropolis +
                              i * FAMILY2_OBJECT_STRIDE +
                              FAMILY2_OBJECT_ACTIVE) == 0)
            return i;
    }
    return -1;
}

/* family2ObjectFindClassCallbackIndex  56 bytes / 14 instructions
 * contract : (oClass) -> first matching callback-table index, else minus one
 * confidence: high -- table base, word-zero comparison, 0x10 stride, and ten-entry bound are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callback-table fields after word zero remain untyped
 */
int family2ObjectFindClassCallbackIndex_Metropolis(int oClass)
{
    int i;
    for (i = 0; i < FAMILY2_CALLBACK_COUNT; ++i) {
        if (*(int *)(g_family2ObjectClassCallbackTable_Metropolis +
                    i * FAMILY2_CALLBACK_STRIDE) == oClass)
            return i;
    }
    return -1;
}
