/* Guber moby-object construction (Task 13, semantic reconstruction -- not
 * linked). */
#include "uya_overlay_types.h"
#include "proposed/guber.h"

extern GuberObject *guberObjectCreateLocal_Metropolis(int family, int owner,
                                                      void *ownerRef);
extern void *vaGetMobyFunctions_Metropolis(Moby *m);
extern void guberMobyAttachToMoby_Metropolis(void *object, Moby *m);

extern int g_guberDefaultOwnerId;   /* 0x249a70 */
extern Moby *g_mobyPoolEnd;         /* 0x248760 */

/* GuberMobyObject, 0x54 bytes: the 0x18-byte GuberObject header then:
 *   +0x18 w  the moby              +0x1c h  the moby's +0x34 flags, snapshotted
 *   +0x20 w  the moby's function record
 *   +0x24 w  -1                    +0x28 w  -1
 *   +0x2c b  participates in master migration
 *   +0x30 w  0                     +0x34 w  -1
 *   +0x38..+0x48 w  five words, all -1
 *   +0x4c w  -1                    +0x50 b  0      +0x51 b  1
 */
#define GM_MOBY       0x18
#define GM_MOBY_FLAGS 0x1C
#define GM_MOBY_FUNCS 0x20
#define GM_MIGRATES   0x2C

#define FAMILY_MOBY   7

/* guberMobyResetFields  19 instructions
 * contract : (void *object) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Family 7's instance initialiser -- the function `guberObjectCreateLocal` reaches
 * through the vtable's `+0x08` slot. Confirmed by dumping the family vtables out of
 * the shipped image; see semantic/guber/object_pool_families.c.
 *
 * ## Every field it writes lies past the header
 *
 * The lowest offset touched is +0x18 and the highest +0x51, so it never disturbs the
 * UID, owner, state, links or vtable that the allocator just set. That is what lets
 * the allocator call it *after* wiring the object in rather than before.
 *
 * ## -1 and 0 are chosen per field, not per type
 *
 * Eleven words get -1 and four fields get 0, interleaved. Two constants are
 * materialised once at the top and reused throughout, which is why the stores appear
 * in an order that has nothing to do with the offsets: the scheduler grouped them by
 * which register they use, not by where they land.
 *
 * ## The 0x51 byte is the only field seeded to something other than 0 or -1
 *
 * It gets 1. Nothing else here does, and no other function in this cluster reads it,
 * so what it means is open. Recorded rather than named.
 */
void guberMobyResetFields_Metropolis(void *object)
{
    unsigned char *o = (unsigned char *)object;

    *(int *)(o + 0x4C) = -1;
    o[0x51] = 1;
    *(int *)(o + 0x18) = 0;
    *(int *)(o + 0x20) = 0;
    *(short *)(o + 0x1C) = 0;
    *(int *)(o + 0x24) = -1;
    *(int *)(o + 0x28) = -1;
    o[0x2C] = 0;
    *(int *)(o + 0x30) = 0;
    *(int *)(o + 0x34) = -1;
    *(int *)(o + 0x48) = -1;
    *(int *)(o + 0x38) = -1;
    *(int *)(o + 0x44) = -1;
    *(int *)(o + 0x3C) = -1;
    *(int *)(o + 0x40) = -1;
    o[0x50] = 0;
}

/* guberMobyCreateForStaticMoby  41 instructions
 * contract : (Moby *m, int owner, int migrates) -> GuberObject *, or NULL
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Wraps a moby in a family-7 guber object and links the two together.
 *
 * ## The guard is a pointer comparison against the end of the moby pool
 *
 * `m < g_mobyPoolEnd` and nothing else -- no null check, no lower bound. So a moby
 * from outside the pool is rejected only if it happens to sit above it, and NULL
 * passes the test. The comparison is unsigned, which is what makes NULL pass rather
 * than fail.
 *
 * This is a precondition, not a defect: every caller of a "static moby" constructor
 * has a pool moby in hand. Recorded as a contract note, per the rule that a function
 * documenting what it requires is not unsafe.
 *
 * ## -1 means "default owner", resolved here and again one level down
 *
 * The `nor`/`movn` pair substitutes `g_guberDefaultOwnerId` for a -1 owner, and then
 * `guberObjectCreateLocal` does the same substitution against
 * `g_guberLocalOwnerId`. Two different globals, one for each level, and the inner
 * one can never fire because this function has already replaced -1. So the default
 * that actually reaches a static moby is `0x249a70`, never `0x249a74`.
 *
 * ## The moby's flag word is snapshotted, not aliased
 *
 * `object->+0x1c = m->+0x34` copies the halfword rather than keeping a pointer, in
 * the delay slot of the call that looks up the moby's function record. So the guber
 * object carries the flags as they were at attach time; later changes to the moby do
 * not propagate.
 *
 * ## `+0x20` is one word out of the moby function record
 *
 * `vaGetMobyFunctions(m)` then `record[+0x08]`. The record itself is not kept, only
 * that word -- so whatever it is, the object needs it often enough to be worth
 * caching and never needs the rest.
 */
GuberObject *guberMobyCreateForStaticMoby_Metropolis(Moby *m, int owner,
                                                     int migrates)
{
    unsigned char *obj;
    unsigned char *funcs;

    if (!((unsigned int)(void *)m < (unsigned int)(void *)g_mobyPoolEnd)) {
        return 0;
    }

    obj = (unsigned char *)guberObjectCreateLocal_Metropolis(
        FAMILY_MOBY, (owner == -1) ? g_guberDefaultOwnerId : owner, (void *)-1);
    if (obj == 0) {
        return 0;
    }

    *(Moby **)(obj + GM_MOBY) = m;
    *(short *)(obj + GM_MOBY_FLAGS) = *(short *)((char *)m + 0x34);

    funcs = (unsigned char *)vaGetMobyFunctions_Metropolis(m);
    *(int *)(obj + GM_MOBY_FUNCS) = *(int *)(funcs + 0x08);

    guberMobyAttachToMoby_Metropolis(obj, m);
    obj[GM_MIGRATES] = (unsigned char)migrates;

    return (GuberObject *)obj;
}
