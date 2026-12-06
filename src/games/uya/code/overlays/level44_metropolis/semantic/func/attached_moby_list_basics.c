/* Three related fixed-capacity attached-moby list families
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *g_attachedMoby1080List_Metropolis[16];          /* 0x2496c0 */
extern int g_attachedMoby1080Count_Metropolis;               /* 0x249700 */
extern void *g_attachedMoby10adList_Metropolis[16];          /* 0x249860 */
extern int g_attachedMoby10adCount_Metropolis;               /* 0x2498a0 */
extern void *g_attachedMoby10aeChildList_Metropolis[16];     /* 0x2498a8 */

static void attachedListClear(void **list)
{
    int index;
    for (index = 15; index >= 0; --index)
        list[index] = 0;
}

static int attachedListIsFull(void *const *list)
{
    int index;
    for (index = 0; index < 16; ++index) {
        if (list[index] == 0)
            return 0;
    }
    return 1;
}

static int attachedListRemove(void **list, void *moby)
{
    int index;
    for (index = 0; index < 16; ++index) {
        if (list[index] == moby) {
            list[index] = 0;
            return 1;
        }
    }
    return 0;
}

/* attachedMoby1080ListClear_Metropolis  12 instructions
 * contract : clear all 16 list slots from high to low without changing the count
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## CLEARS THE CLASS-1080 ATTACHMENT SLOTS ONLY
 */
void attachedMoby1080ListClear_Metropolis(void)
{
    attachedListClear(g_attachedMoby1080List_Metropolis);
}

/* attachedMoby1080ListIsFull_Metropolis  14 instructions
 * contract : return one iff all 16 list slots are occupied
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## STOPS AT THE FIRST EMPTY CLASS-1080 SLOT
 */
int attachedMoby1080ListIsFull_Metropolis(void)
{
    return attachedListIsFull(g_attachedMoby1080List_Metropolis);
}

/* attachedMoby1080ListRemove_Metropolis  17 instructions
 * contract : clear the first matching slot and decrement count exactly once
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a stale count remains unchanged when no slot matches
 *
 * ## REMOVES ONE CLASS-1080 ATTACHMENT AND MAINTAINS ITS COUNT
 */
void attachedMoby1080ListRemove_Metropolis(void *moby)
{
    if (attachedListRemove(g_attachedMoby1080List_Metropolis, moby))
        --g_attachedMoby1080Count_Metropolis;
}

/* attachedMoby10adListClear_Metropolis  12 instructions
 * contract : clear all 16 list slots from high to low without changing the count
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## CLEARS THE CLASS-10AD ATTACHMENT SLOTS ONLY
 */
void attachedMoby10adListClear_Metropolis(void)
{
    attachedListClear(g_attachedMoby10adList_Metropolis);
}

/* attachedMoby10adListIsFull_Metropolis  14 instructions
 * contract : return one iff all 16 list slots are occupied
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## STOPS AT THE FIRST EMPTY CLASS-10AD SLOT
 */
int attachedMoby10adListIsFull_Metropolis(void)
{
    return attachedListIsFull(g_attachedMoby10adList_Metropolis);
}

/* attachedMoby10adListRemove_Metropolis  17 instructions
 * contract : clear the first matching slot and decrement count exactly once
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a stale count remains unchanged when no slot matches
 *
 * ## REMOVES ONE CLASS-10AD ATTACHMENT AND MAINTAINS ITS COUNT
 */
void attachedMoby10adListRemove_Metropolis(void *moby)
{
    if (attachedListRemove(g_attachedMoby10adList_Metropolis, moby))
        --g_attachedMoby10adCount_Metropolis;
}

/* attachedMoby10aeChildListClear_Metropolis  12 instructions
 * contract : clear all 16 child slots from high to low
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## CLEARS THE CLASS-10AE CHILD LIST
 */
void attachedMoby10aeChildListClear_Metropolis(void)
{
    attachedListClear(g_attachedMoby10aeChildList_Metropolis);
}

/* attachedMoby10aeChildListIsFull_Metropolis  14 instructions
 * contract : return one iff all 16 child slots are occupied
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## STOPS AT THE FIRST EMPTY CLASS-10AE CHILD SLOT
 */
int attachedMoby10aeChildListIsFull_Metropolis(void)
{
    return attachedListIsFull(g_attachedMoby10aeChildList_Metropolis);
}

/* attachedMoby10aeChildListRemove_Metropolis  14 instructions
 * contract : clear the first matching child slot, if any
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## REMOVES ONE CLASS-10AE CHILD WITHOUT A SEPARATE COUNT
 */
void attachedMoby10aeChildListRemove_Metropolis(void *moby)
{
    attachedListRemove(g_attachedMoby10aeChildList_Metropolis, moby);
}
