/* Guber master election (Task 13, semantic reconstruction -- not linked).
 *
 * What happens to networked objects when the peer that mastered them goes away.
 */
#include "proposed/guber.h"

/* Family 7's object pool: 512 entries of 0x54 at 0x33fcc8. Both numbers are
 * confirmed by the count and stride tables as well as by the loop bound here
 * (0xA800 / 0x54 == 512), which is why this file iterates the array directly
 * rather than walking the active list. */
extern GuberMobyObject g_guberMobyObjects[512];   /* 0x33fcc8 */
#define GUBER_MOBY_POOL_BYTES 0xA800

/* Base-executable structure at 0x1a5e50. Only three offsets are ever touched:
 * +0x08 is compared against masterHandle and read as a byte for a wire argument,
 * and +0x128 is copied into a gp-relative global on entry. Modelled as opaque
 * bytes because nothing here justifies a field layout. */
extern unsigned char g_guberNetContext_1A5E50[];

/* Player slot table. Each non-null slot is a player; +0x2558 reaches a record
 * whose first word is the player's id. */
extern void *g_playerSlots[8];                    /* 0x2494a0 */

extern int g_guberNetContextCopy_1DAC44;          /* %gp_rel, unnamed -- task 14 */

extern void vaDeleteMaster_Metropolis(GuberObject *o);
extern GuberMobyObject *vaGuberGetObjectByMoby_Metropolis(void *moby);
extern void guberMobyQueueMasterGrant_Metropolis(GuberMobyObject *o, int target,
                                                 unsigned char a, unsigned char b);

/* guberMobyMasterUpdateCallback  42 instructions
 * contract : (GuberMaster *self) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two base-executable globals (0x1a5f78, 0x24fbec) are opaque. The
 *            control flow around them is not.
 *
 * The master's per-frame tick, with a guard chain that all has to pass before the
 * cached handler is invoked:
 *
 *   moby present, handler present, and self->unk_18 + 0x104 < *(0x1a5f78)
 *
 * The third is a deadline comparison -- a stored frame plus a constant against a
 * global counter -- so unk_18 is a timestamp and 0x104 (260) is its grace period.
 *
 * Then it branches on how the moby is reached. If moby +0x28 is set, or the moby
 * IS the object at 0x24fbec, the handler is called directly. Otherwise the moby's
 * guber object must exist and have controlFlag set -- the same controlFlag
 * guberMobyIsLocallyControlled tests. Both paths call the handler with a second
 * argument of 0.
 *
 * So the fast path exists for one specific moby and for mobies flagged at +0x28,
 * and everything else pays for a lookup. Recorded as observed; which moby
 * 0x24fbec is has not been established.
 */
void guberMobyMasterUpdateCallback_Metropolis(GuberMaster *self)
{
    void *moby = self->moby;
    void (*handler)(void *, int);

    if (moby == 0) {
        return;
    }

    handler = (void (*)(void *, int))self->handler;
    if (handler == 0) {
        return;
    }

    if (!(self->unk_18 + 0x104 < *(int *)0x1a5f78)) {
        return;
    }

    if (*(int *)((char *)moby + 0x28) != 0 || moby == *(void **)0x24fbec) {
        handler(moby, 0);
        return;
    }

    {
        GuberMobyObject *o = vaGuberGetObjectByMoby_Metropolis(moby);

        if (o == 0 || o->controlFlag == 0) {
            return;
        }
        handler(self->moby, 0);
    }
}

/* Find any connected player other than the one that left.
 *
 * Retail does not write this as a helper -- it inlines the same six-instruction
 * scan twice, once forward over slots [leaving+1, 8) and once backward over
 * (0, leaving]. Split out here because the duplication is the compiler's, and
 * because the search order is the interesting part.
 *
 * Both scans use `movn` and so keep the LAST match rather than the first,
 * without breaking early. Forward-then-backward with last-wins means the chosen
 * replacement is the slot nearest below the departing player, falling back to the
 * highest slot above it. That is a deterministic rule every peer computes
 * identically, which is what makes it safe to run without agreement.
 */
static int guberFindReplacementPlayer(int leavingSlot, int leavingId)
{
    int replacement = -1;
    int i;

    for (i = leavingSlot + 1; i < 8; i++) {
        if (g_playerSlots[i] != 0) {
            int id = *(int *)(*(char **)((char *)g_playerSlots[i] + 0x2558));

            if (id != leavingId) {
                replacement = id;
            }
        }
    }

    if (replacement == -1) {
        for (i = leavingSlot; i > 0; i--) {
            if (g_playerSlots[i] != 0) {
                int id = *(int *)(*(char **)((char *)g_playerSlots[i] + 0x2558));

                if (id != leavingId) {
                    replacement = id;
                }
            }
        }
    }
    return replacement;
}

/* guberMobyHandlePlayerLeft  118 instructions
 * contract : (int leavingSlot, int leavingId) -> void
 * confidence: medium-high -- control flow is fully accounted for, but three
 *            fields (+0x44, +0x4c, +0x51) are named from this function alone
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : +0x44 and +0x4c are both compared against the leaving player's id and
 *            are clearly two different roles, but which is "current master" and
 *            which is "pending grant target" is inferred from the order the
 *            branches test them, not proven.
 *
 * Sweeps all 512 family-7 objects and repairs any that referenced the departing
 * player. Three cases, and only objects with controlFlag set are considered:
 *
 *   +0x44 == leaving   the object's master left. Drop the local master if this
 *                      object holds it, then reassign +0x44 to the replacement
 *                      and reset the handle, peer and +0x4c to -1.
 *
 *   +0x44 == context   we are the master. If +0x4c names the departing player, a
 *                      grant was in flight to them -- re-queue it to
 *                      masterPeer and bump the +0x51 counter.
 *
 *   otherwise          if +0x4c names the departing player, clear owner, handle,
 *                      peer and +0x4c without announcing anything.
 *
 * +0x51 is incremented rather than set, which is what makes it a sequence number
 * rather than a flag. guberMobyDeleteAndMobyDelete sets it to 1 on delete, so the
 * sequence restarts per object rather than being global.
 *
 * Note the replacement is chosen ONCE, before the sweep, so every object that lost
 * its master goes to the same peer. Choosing per object would be a bug: peers
 * would disagree.
 */
void guberMobyHandlePlayerLeft_Metropolis(int leavingSlot, int leavingId)
{
    int replacement;
    GuberMobyObject *o;
    GuberMobyObject *end;

    g_guberNetContextCopy_1DAC44 = *(int *)(g_guberNetContext_1A5E50 + 0x128);

    replacement = guberFindReplacementPlayer(leavingSlot, leavingId);

    o = &g_guberMobyObjects[0];
    end = (GuberMobyObject *)((char *)o + GUBER_MOBY_POOL_BYTES);

    for (; o < end; o++) {
        int context;

        if (o->controlFlag == 0) {
            continue;
        }

        context = *(int *)(g_guberNetContext_1A5E50 + 0x08);

        if (o->unk_44 == leavingId) {
            /* the peer that mastered this object has gone */
            if (o->masterHandle == context) {
                vaDeleteMaster_Metropolis(&o->base);
            }
            o->base.owner = -1;
            o->masterHandle = -1;
            o->masterPeer = -1;
            o->unk_4c = -1;
            o->flag50 = 0;
            o->flag51 = 1;
            o->unk_44 = replacement;
        } else if (o->unk_44 == context) {
            /* we master it; a grant may have been in flight to the departing peer */
            if (o->unk_4c == leavingId) {
                guberMobyQueueMasterGrant_Metropolis(
                    o, o->masterPeer,
                    o->flag51,
                    g_guberNetContext_1A5E50[0x08]);
                o->unk_4c = -1;
                o->flag51 = (unsigned char)(o->flag51 + 1);
            }
        } else if (o->unk_4c == leavingId) {
            /* only a pending grant referenced them */
            o->base.owner = -1;
            o->masterHandle = -1;
            o->masterPeer = -1;
            o->unk_4c = -1;
        }
    }
}
