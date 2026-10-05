/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Guber Subsystem: Family-two Object Table Searches
 *
 * Linear scans of the 50-entry family2 object table for active records
 * matching a given UID or Moby pointer.
 */

#define FAMILY2_OBJECT_COUNT 50
#define FAMILY2_OBJECT_STRIDE 0x44
#define FAMILY2_OBJECT_UID 0x00
#define FAMILY2_OBJECT_MOBY 0x1C
#define FAMILY2_OBJECT_ACTIVE 0x31

extern unsigned char g_family2ObjectTable_Metropolis[];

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
