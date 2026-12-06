/* Guber per-family object pool initialisers (Task 13, semantic reconstruction --
 * not linked).
 *
 * Resolves the question object_pools.c left open: whether the seven
 * `guberObjectPoolInitFamilyN` symbols are genuinely seven routines or one routine
 * labelled seven times. They are **seven bodies, byte-identical except for two
 * constants each** -- one storage base and one vtable pointer. F3 differs in a third
 * word only because its base needs a different `lui` half.
 *
 * That is what a per-family instantiation of a shared template looks like after the
 * constants are folded in. The family number is still passed as an argument because
 * the *tables* are indexed by it; only the storage and the vtable are baked in.
 * Both halves of the original oddity turn out to be true at once.
 */
#include "uya_overlay_types.h"
#include "proposed/guber.h"

/* Four parallel tables, eight entries each, indexed by family. */
extern int g_guberFamilyCount[];                /* 0x246060 */
extern int g_guberFamilyStride[];               /* 0x246080 */
extern GuberObject *g_guberFamilyActiveHead[];  /* 0x2494c0 */
extern GuberObject *g_guberFamilyFreeHead[];    /* 0x2494e0 */
extern unsigned char *g_guberFamilyStorage[];   /* 0x249500 */

/* Storage bases and vtables, one pair per family, baked into each body. */
#define FAMILY1_STORAGE 0x0033FCA0u
#define FAMILY2_STORAGE 0x003380A8u
#define FAMILY3_STORAGE 0x003372C0u
#define FAMILY4_STORAGE 0x0033FCB0u
#define FAMILY5_STORAGE 0x0033FCB8u
#define FAMILY6_STORAGE 0x0033FCC0u
#define FAMILY7_STORAGE 0x0033FCC8u

#define FAMILY1_VTABLE  0x002463F8u
#define FAMILY2_VTABLE  0x00246010u
#define FAMILY3_VTABLE  0x00246038u
#define FAMILY4_VTABLE  0x00246420u
#define FAMILY5_VTABLE  0x00246460u
#define FAMILY6_VTABLE  0x002464A8u
#define FAMILY7_VTABLE  0x002464E8u

/* Read out of the shipped image, because a vtable that is really a vtable settles
 * what `+0x14` is far better than the store that writes it. Every one of the seven
 * has the same shape: two null words, then six function pointers.
 *
 *  family  +0x08     +0x0c     +0x10     +0x14     +0x18     +0x1c
 *    1     531ca0    531ca8    531cb0    4e1d18    4e1d20    4e1d28
 *    2     4e1d48    4e1d50    4e1d58    4e1d18    4e1d20    4e1d60
 *    3     4e1d30    4e1d38    4e1d40    4e1d18    4e1d20    4e1d28
 *    4     531cb8    531cd8    5333e8    532978    4e1d20    5333f0
 *    5     531cf8    531d30    531db8    4e1d18    4e1d20    4e1d28
 *    6     531dc0    531dc8    531dd0    4e1d18    4e1d20    4e1d28
 *    7     5320d8    532400    5333e8    532978    4e1d20    5333f0
 *
 * Two things fall out. **Family 7 is the moby family**: its +0x08 is
 * `guberMobyResetFields` and its +0x0c is `guberMobyUpdateMasterMigration`. And
 * families 4 and 7 share their last four slots exactly, so family 4 is a second
 * moby-shaped family with a different constructor pair.
 *
 * Five of the seven share +0x14 and +0x1c with each other -- 4e1d18 and 4e1d28 are
 * the default implementations. The slot at +0x1c is the one an earlier reading of
 * this cluster mischaracterised from a single caller; the table shows three distinct
 * implementations of it, which is consistent with the correction made there. */

/* Free-list links, past the 0x18-byte GuberObject header the family bodies share. */
#define POOL_NEXT   0x0C
#define POOL_PREV   0x10
#define POOL_VTABLE 0x14

/* guberObjectPoolInitFamilyN  70 instructions each
 * contract : (int family) -> void
 * confidence: high on the mechanism; medium on the storage bases -- see below
 * matchable: unknown -- mechanical detector could not map a retail instruction stream
 * risks    : none
 *
 * ## The overlapping storage bases, and why they are harmless
 *
 * The seven bases are 8 to 16 bytes apart while the strides are 24 to 84 bytes, so
 * two populated families would overlap. They are not:
 * `g_guberFamilyCount` reads `[0,0,0,0,0,0,0,0x200]` out of the shipped image, so
 * **only family 7 has any objects in this overlay** and every other loop here is a
 * no-op that just seeds three table slots.
 *
 * Family 7's numbers are confirmed twice over. `guberMobyRootHandleEvent` sweeps its
 * array by address with `0x33fcc8`, a limit of `0xa800` bytes and a stride of 84 --
 * and 0xa800 / 84 is exactly 512, the count in the table. Three independent readings
 * agreeing (the table, the constant here, and that sweep) is what turns the base
 * addresses from plausible into settled.
 *
 * So the six unused bases are leftovers pointing at the 0x28 bytes immediately below
 * family 7's array. Metropolis is a multiplayer overlay; the other families exist in
 * the code and are empty in the data.
 *
 * Clears the family's active head, points both the free head and the storage
 * pointer at the family's base, then walks the array linking every element into a
 * doubly-linked free list and stamping the family vtable into each.
 *
 * ## The base is written, then read back through the table
 *
 * `g_guberFamilyStorage[family] = base` happens in a branch delay slot, and every
 * iteration of the loop re-reads it -- along with the stride -- rather than keeping
 * either in a register. Four loads per element where two would do. That is what
 * makes the runtime-replacement reading plausible: the loop is written so that a
 * change to the table between iterations would be picked up.
 *
 * ## First and last are special-cased inside the loop, not outside it
 *
 * `prev` is NULL when `i == 0` and `next` is NULL when `i == count - 1`, both tested
 * per iteration rather than by peeling the ends. The vtable store sits in the delay
 * slot of the first test, so it lands on **every** element regardless of which side
 * of the branch runs -- the same delay-slot idiom `mobyAttitudeEvaluateLimits...`
 * uses for its remembered sequence.
 *
 * ## The loop exits by assignment, not by a bound
 *
 * The last element's path sets the induction variable to `count` rather than
 * `i + 1`, so the `i < count` test at the bottom fails immediately. Two ways out of
 * one comparison. Reproduced as written because the alternative -- `break` -- would
 * skip the bottom test and the two loads that precede it.
 *
 * ## `guberFamily5InitInstance` corroborates family 5
 *
 * That function recovers an instance index with the exact-division idiom against
 * 0x33fcb8 and a stride of 72, which is `g_guberFamilyStride[5]` read from the
 * image. Two independent functions agreeing on both the base and the stride is what
 * makes the per-family constants above trustworthy even though the storage regions
 * themselves are zero-filled bss.
 */
static void guberObjectPoolInitFamily(int family, unsigned char *base,
                                      unsigned char *vtable)
{
    int count;
    int i;

    g_guberFamilyActiveHead[family] = 0;
    g_guberFamilyFreeHead[family] = (GuberObject *)base;

    count = g_guberFamilyCount[family];
    g_guberFamilyStorage[family] = base;
    if (count <= 0) {
        return;
    }

    for (i = 0; i < count; ) {
        unsigned char *elem =
            g_guberFamilyStorage[family] + i * g_guberFamilyStride[family];

        *(unsigned char **)(elem + POOL_VTABLE) = vtable;

        if (i == 0) {
            *(unsigned char **)(elem + POOL_PREV) = 0;
        } else {
            *(unsigned char **)(elem + POOL_PREV) =
                g_guberFamilyStorage[family]
                + (i - 1) * g_guberFamilyStride[family];
        }

        if (i == g_guberFamilyCount[family] - 1) {
            *(unsigned char **)(elem + POOL_NEXT) = 0;
            i = g_guberFamilyCount[family];   /* exits by assignment */
        } else {
            *(unsigned char **)(elem + POOL_NEXT) =
                g_guberFamilyStorage[family]
                + (i + 1) * g_guberFamilyStride[family];
            i = i + 1;
        }
    }
}

void guberObjectPoolInitFamily1_Metropolis(int family)
{
    guberObjectPoolInitFamily(family, (unsigned char *)FAMILY1_STORAGE,
                              (unsigned char *)FAMILY1_VTABLE);
}

void guberObjectPoolInitFamily2_Metropolis(int family)
{
    guberObjectPoolInitFamily(family, (unsigned char *)FAMILY2_STORAGE,
                              (unsigned char *)FAMILY2_VTABLE);
}

void guberObjectPoolInitFamily3_Metropolis(int family)
{
    guberObjectPoolInitFamily(family, (unsigned char *)FAMILY3_STORAGE,
                              (unsigned char *)FAMILY3_VTABLE);
}

void guberObjectPoolInitFamily4_Metropolis(int family)
{
    guberObjectPoolInitFamily(family, (unsigned char *)FAMILY4_STORAGE,
                              (unsigned char *)FAMILY4_VTABLE);
}

void guberObjectPoolInitFamily5_Metropolis(int family)
{
    guberObjectPoolInitFamily(family, (unsigned char *)FAMILY5_STORAGE,
                              (unsigned char *)FAMILY5_VTABLE);
}

void guberObjectPoolInitFamily6_Metropolis(int family)
{
    guberObjectPoolInitFamily(family, (unsigned char *)FAMILY6_STORAGE,
                              (unsigned char *)FAMILY6_VTABLE);
}

void guberObjectPoolInitFamily7_Metropolis(int family)
{
    guberObjectPoolInitFamily(family, (unsigned char *)FAMILY7_STORAGE,
                              (unsigned char *)FAMILY7_VTABLE);
}
