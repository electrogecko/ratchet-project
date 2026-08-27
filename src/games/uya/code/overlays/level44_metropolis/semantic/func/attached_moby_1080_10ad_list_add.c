/* Mirrored attached-moby 0x1080/0x10ad list insertion helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern Moby *g_attachedMoby1080List_Metropolis[16]; /* 0x2496c0 */
extern int g_attachedMoby1080Count_Metropolis;      /* 0x249700 */
extern Moby *g_attachedMoby10adList_Metropolis[16]; /* 0x249860 */
extern int g_attachedMoby10adCount_Metropolis;      /* 0x2498a0 */

extern int attachedMoby1080ListIsFull_Metropolis(void);
extern void attachedMoby1080ListRemove_Metropolis(void *moby);
extern void attachedMobyResolveAndDeleteOClass1080_Metropolis(
    Moby *moby, int accepted);
extern int attachedMoby10adListIsFull_Metropolis(void);
extern void attachedMoby10adListRemove_Metropolis(void *moby);
extern void attachedMobyResolveAndDeleteOClass10ad_Metropolis(
    Moby *moby, int accepted, int alternateResolution);
extern int randomIntMod_Metropolis(int modulus);

/* attachedMoby1080ListAdd_Metropolis  47 instructions
 * contract : place the moby in the first empty 0x1080 slot; if full, choose a
 *            random victim, resolve/delete it, reload/remove the slot, replace it,
 *            then increment and return the auxiliary counter
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : list-full result, random index, delete side effects, list contents,
 *            and the counter's intentionally non-cardinality behavior are trusted
 *
 * ## ORDINARY INSERTION DOES NOT INCREMENT THE COUNTER
 *
 * Finding an empty slot stores and returns zero immediately. Only full replacement
 * (or the contradictory no-empty path after isFull returned false) reaches +0x249700.
 * The counter therefore must not be described as reliable list cardinality.
 *
 * ## THE SLOT IS RELOADED AFTER THE RESOLVER
 *
 * The resolver itself may mutate/remove the victim. Retail passes the slot's live
 * post-resolver value to ListRemove before overwriting that same indexed slot.
 */
int attachedMoby1080ListAdd_Metropolis(Moby *moby)
{
    int slot;

    if (attachedMoby1080ListIsFull_Metropolis() == 0) {
        for (slot = 0; slot < 16; ++slot) {
            if (g_attachedMoby1080List_Metropolis[slot] == 0) {
                g_attachedMoby1080List_Metropolis[slot] = moby;
                return 0;
            }
        }
    } else {
        slot = randomIntMod_Metropolis(16);
        attachedMobyResolveAndDeleteOClass1080_Metropolis(
            g_attachedMoby1080List_Metropolis[slot], 0);
        attachedMoby1080ListRemove_Metropolis(
            g_attachedMoby1080List_Metropolis[slot]);
        g_attachedMoby1080List_Metropolis[slot] = moby;
    }

    g_attachedMoby1080Count_Metropolis =
        g_attachedMoby1080Count_Metropolis + 1;
    return g_attachedMoby1080Count_Metropolis;
}

/* attachedMoby10adListAdd_Metropolis  47 instructions
 * contract : mirror 0x1080 insertion for the 0x10ad list, using the three-lane
 *            resolver with both resolution flags zero
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : same trusted full/random/delete/list/counter state as the 0x1080
 *            sibling; the function's final v0 residue is not a declared return
 *
 * ## EMPTY INSERTION ALSO BYPASSES THIS FAMILY'S COUNTER INCREMENT
 *
 * Full replacement reloads the chosen slot between resolver and ListRemove exactly
 * like 0x1080, then increments +0x2498a0 after writing the replacement.
 */
void attachedMoby10adListAdd_Metropolis(Moby *moby)
{
    int slot;

    if (attachedMoby10adListIsFull_Metropolis() == 0) {
        for (slot = 0; slot < 16; ++slot) {
            if (g_attachedMoby10adList_Metropolis[slot] == 0) {
                g_attachedMoby10adList_Metropolis[slot] = moby;
                return;
            }
        }
    } else {
        slot = randomIntMod_Metropolis(16);
        attachedMobyResolveAndDeleteOClass10ad_Metropolis(
            g_attachedMoby10adList_Metropolis[slot], 0, 0);
        attachedMoby10adListRemove_Metropolis(
            g_attachedMoby10adList_Metropolis[slot]);
        g_attachedMoby10adList_Metropolis[slot] = moby;
    }

    g_attachedMoby10adCount_Metropolis =
        g_attachedMoby10adCount_Metropolis + 1;
}
