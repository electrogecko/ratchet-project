/* Guber master records and moby binding (Task 13, semantic reconstruction -- not linked). */
#include "proposed/guber.h"

extern GuberMaster *g_guberMasterActiveHead[];   /* 0x249520 */

/* The gp-relative global guberObjectPoolsInitAll sets to -1. Still unnamed in the
 * symbol file (see decomp_notes/gp_relative_globals.md), but its use here narrows
 * it: an object's owner is compared against it for equality, and it is initialised
 * to the same -1 sentinel g_localOwnerId uses. It is an owner-space id, and it is
 * NOT g_localOwnerId -- that lives at 0x249a74 and is reached absolutely.
 * Named by address until something proves what distinguishes the two. */
extern int g_guberUnknown_1DE1E4;

extern GuberMobyObject *vaGuberGetObjectByUID_Metropolis(unsigned int uid);
extern GuberMobyObject *vaGuberGetObjectByMoby_Metropolis(void *moby);
extern void **vaGetMobyFunctions_Metropolis(void *moby);
extern int guberObjectIsLocallyOwned_Metropolis(GuberObject *o);
extern void guberMobyCreateForStaticMoby_Metropolis(void *moby);

/* guberMasterDispatchActiveCallbacks  32 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * note     : structurally identical to guberObjectDispatchActiveCallbacks, over a
 *            different array with different offsets. Same delay-slot idiom: next
 *            is read before the callback runs, so a callback may unlink itself.
 */
void guberMasterDispatchActiveCallbacks_Metropolis(void)
{
    int family;

    for (family = 0; family < GUBER_FAMILY_COUNT; family++) {
        GuberMaster *m = g_guberMasterActiveHead[family];

        while (m != 0) {
            void (*tick)(GuberMaster *) =
                (void (*)(GuberMaster *))m->functions[0x10 / 4];
            GuberMaster *next = m->next;   /* read before the call, not after */

            tick(m);
            m = next;
        }
    }
}

/* guberMobyMasterInitCallback  24 instructions
 * contract : (GuberMaster *self) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none, but see the delay-slot note -- the obvious reading is wrong.
 *
 * Binds a master to the moby of the object its UID names, then caches a handler
 * from the moby's function table.
 *
 * The subtle part: `sw $v0, 0x14($s0)` sits in the `jalr $v0` delay slot, so it
 * stores $v0 while $v0 still holds the *function pointer* -- the call has not
 * returned. So +0x14 caches the handler, and the call's return value is discarded.
 * Reading it as `self->handler = fn(...)` would be wrong, and would look right.
 *
 * The null branch corroborates this: it writes 0 to +0x14, which is a sensible
 * "no handler" but a strange "call returned nothing".
 */
void guberMobyMasterInitCallback_Metropolis(GuberMaster *self)
{
    GuberMobyObject *o = vaGuberGetObjectByUID_Metropolis(self->uid);
    void *moby = o->moby;
    void **funcs;

    self->moby = moby;
    funcs = vaGetMobyFunctions_Metropolis(moby);

    if (funcs == 0) {
        self->handler = 0;
        self->unk_18 = 0;
    } else {
        void (*init)(void *, int) = (void (*)(void *, int))funcs[0x0c / 4];

        self->handler = (void *)init;   /* cached, not the result of the call */
        init(self->moby, 1);
        self->unk_18 = 0;
    }
}

/* guberMobyEnsureStatic  21 instructions
 * contract : (void *moby) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : g_staticMobyLimit's meaning is inferred from the comparison alone.
 *            What is certain is that a *pointer* is compared unsigned against a
 *            global pointer, so mobies are partitioned by address.
 *
 * Below the boundary the moby is registered as static; at or above it, the moby's
 * own function-table slot +0x04 is called instead. An address comparison rather
 * than a flag test, which means static and dynamic mobies live in separate regions
 * by construction.
 *
 * What slot +0x04 *is* only became clear from guberMobyDeleteAndMobyDelete, which
 * calls the same slot and uses its return value as the guber object. So +0x04 is
 * "give me your guber object", presumably creating one on demand -- which is what
 * makes this function's name accurate. Read in isolation it looks like an
 * initialiser call with the result discarded; it is a get-or-create whose result
 * this caller does not need.
 */
extern void *g_staticMobyLimit;   /* 0x2485e0 */

void guberMobyEnsureStatic_Metropolis(void *moby)
{
    if ((unsigned int)moby < (unsigned int)g_staticMobyLimit) {
        guberMobyCreateForStaticMoby_Metropolis(moby);
    } else {
        void **funcs = vaGetMobyFunctions_Metropolis(moby);
        void (*fn)(void *) = (void (*)(void *))funcs[0x04 / 4];

        fn(moby);
    }
}

/* guberMobyIsLocallyControlled  32 instructions
 * contract : (void *moby) -> int, 0 or 1
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Two different notions of control, and which one applies depends on the object's
 * family.
 *
 * Family 7 with controlFlag set gets a direct comparison of the object's owner
 * against g_guberUnknown_1DE1E4. Everything else falls through to the generic
 * guberObjectIsLocallyOwned, which compares against g_localOwnerId. Two
 * owner-space globals, two answers, and family 7 -- the family dynamic mobies are
 * created in -- is the one that uses the special path.
 *
 * The family test is `lbu $v0, 0x3($a0)` masked to 0xF: byte 3 of the
 * little-endian uidWord is bits 24-31, so this is the same family field
 * guberObjectCreateFromUID extracts, read a cheaper way.
 *
 * vaGuberGetObjectByMoby is called twice on the fallback path -- retail really
 * does repeat the lookup rather than reuse the first result. Preserved as
 * observed rather than tidied; a shared helper inlined twice is the likely cause.
 */
int guberMobyIsLocallyControlled_Metropolis(void *moby)
{
    GuberMobyObject *o = vaGuberGetObjectByMoby_Metropolis(moby);

    if (o != 0 && (int)(((unsigned char *)o)[3] & 0xF) == 7 && o->controlFlag != 0) {
        return o->base.owner == g_guberUnknown_1DE1E4;
    }

    o = vaGuberGetObjectByMoby_Metropolis(moby);
    if (o == 0) {
        return 0;
    }
    return guberObjectIsLocallyOwned_Metropolis(&o->base) != 0;
}
