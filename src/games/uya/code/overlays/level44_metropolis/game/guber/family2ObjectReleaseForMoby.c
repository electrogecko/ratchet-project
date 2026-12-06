/* shelf-compile-profile: opt_stack */
#include "uya_overlay_types.h"

/* Guber Subsystem: Family-two Class Callback Lookup & Moby Release
 *
 * Scans class callback table (10 entries) and object table (50 entries)
 * to release an active record associated with a given Moby.
 */

#define FAMILY2_CALLBACK_COUNT         10
#define FAMILY2_CALLBACK_STRIDE        0x10
#define FAMILY2_OBJECT_COUNT           50
#define FAMILY2_OBJECT_STRIDE          0x44
#define FAMILY2_OBJECT_UID             0x00
#define FAMILY2_OBJECT_MOBY            0x1C
#define FAMILY2_OBJECT_ACTIVE          0x31

extern unsigned char g_family2ObjectClassCallbackTable_Metropolis[];
extern unsigned char g_family2ObjectTable_Metropolis[];

void family2ObjectQueueReleasePacket_Metropolis(int uid);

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

int family2ObjectReleaseForMoby_Metropolis(void *moby)
{
    int i;
    for (i = 0; i < FAMILY2_OBJECT_COUNT; ++i) {
        unsigned char *record =
            g_family2ObjectTable_Metropolis + i * FAMILY2_OBJECT_STRIDE;
        if (*(unsigned char *)(record + FAMILY2_OBJECT_ACTIVE) == 1 &&
            *(void **)(record + FAMILY2_OBJECT_MOBY) == moby) {
            int uid = *(int *)(record + FAMILY2_OBJECT_UID);
            *(unsigned char *)(record + FAMILY2_OBJECT_ACTIVE) = 0;
            family2ObjectQueueReleasePacket_Metropolis(uid);
            return *(int *)(record + FAMILY2_OBJECT_UID);
        }
    }
    return -1;
}
