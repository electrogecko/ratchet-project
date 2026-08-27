/* Guber master pool construction (Task 13, semantic reconstruction -- not linked).
 *
 * Eight functions, 69 instructions each, differing in exactly two words. Diffing
 * their instruction streams pairwise showed the bodies are otherwise byte-identical,
 * so this is one routine inlined at eight call sites with two constant arguments --
 * the family's storage base and the family's function table. The family index is
 * still passed at runtime and used to index four config arrays, which is why the
 * source almost certainly looked like the wrappers at the bottom of this file
 * rather than like eight hand-written functions.
 *
 * That also settles the open question left by guberObjectPoolsInitAll, which calls
 * seven similarly-named guberObjectPoolInitFamily* symbols: the argument is not
 * redundant with the symbol. One is a runtime index, the others are compile-time
 * constants, and constant-folding produced the duplication.
 *
 * Only family 7 actually has masters -- the count table reads
 * { 0, 0, 0, 0, 0, 0, 0, 512 } -- so seven of these eight run their loop zero
 * times and only assign the three list heads.
 */
#include "proposed/guber.h"

/* Per-family config, read out of the overlay ROM rather than inferred:
 *   0x246130 counts   { 0, 0, 0, 0, 0, 0, 0, 512 }
 *   0x246150 strides  { 16, 16, 16, 16, 16, 16, 16, 28 }
 * The family-7 stride of 28 is exactly sizeof(GuberMaster), which is what makes
 * the struct's size a measurement instead of a guess. */
extern int g_guberMasterCount[];                  /* 0x246130 */
extern int g_guberMasterStride[];                 /* 0x246150 */

/* Three parallel arrays continuing the tiling from the object side. */
extern GuberMaster *g_guberMasterActiveHead[];    /* 0x249520 */
extern GuberMaster *g_guberMasterFreeHead[];      /* 0x249540 */
extern GuberMaster *g_guberMasterPoolBase[];      /* 0x249560 */

/* Per-family storage bases (0x34a4c8..0x34a500, 8 bytes apart) and function
 * tables (0x2460a0..0x246118 and 0x246510/0x246528, 0x18 apart).
 *
 * Neither list is in family order -- family 0 takes the *sixth* table, family 6
 * the first. A scrambled mapping cannot be computed from the index, which is the
 * concrete reason the compiler could not fold these eight calls into a loop. */
extern char g_guberMasterStorage_f0[];   /* 0x34a4c8 */
extern char g_guberMasterStorage_f1[];   /* 0x34a4e0 */
extern char g_guberMasterStorage_f2[];   /* 0x34a4d8 */
extern char g_guberMasterStorage_f3[];   /* 0x34a4d0 */
extern char g_guberMasterStorage_f4[];   /* 0x34a4e8 */
extern char g_guberMasterStorage_f5[];   /* 0x34a4f0 */
extern char g_guberMasterStorage_f6[];   /* 0x34a4f8 */
extern char g_guberMasterStorage_f7[];   /* 0x34a500 */

extern void *g_guberMasterFunctions_f0[];   /* 0x246118 */
extern void *g_guberMasterFunctions_f1[];   /* 0x2460d0 */
extern void *g_guberMasterFunctions_f2[];   /* 0x2460e8 */
extern void *g_guberMasterFunctions_f3[];   /* 0x246100 */
extern void *g_guberMasterFunctions_f4[];   /* 0x2460b8 */
extern void *g_guberMasterFunctions_f5[];   /* 0x246510 */
extern void *g_guberMasterFunctions_f6[];   /* 0x2460a0 */
extern void *g_guberMasterFunctions_f7[];   /* 0x246528 */

/* The shared body.
 *
 * contract : (int family, char *storage, void **functions) -> void
 * confidence: high -- 69 instructions, every branch accounted for
 * risks    : none
 *
 * Seeds the three list heads, then threads every element of the pool onto a
 * doubly-linked free list. Element addresses are recomputed as
 * base + i * stride from the arrays on each iteration rather than carried in a
 * cursor, which is why the loop reloads them so often.
 *
 * The two ends are written as explicit null cases -- element 0 gets prev = 0,
 * element count-1 gets next = 0 -- which is the direct evidence for +0x04 being
 * the forward link and +0x08 the back link. The dispatch loop only ever reads
 * +0x04, so on its own it could not tell the two apart.
 */
static void guberMasterPoolInit(int family, char *storage, void **functions)
{
    int count = g_guberMasterCount[family];
    int i;

    g_guberMasterActiveHead[family] = 0;
    g_guberMasterFreeHead[family] = (GuberMaster *)storage;
    g_guberMasterPoolBase[family] = (GuberMaster *)storage;

    for (i = 0; i < count; i++) {
        int stride = g_guberMasterStride[family];
        char *base = (char *)g_guberMasterPoolBase[family];
        GuberMaster *e = (GuberMaster *)(base + i * stride);

        e->functions = functions;

        if (i == 0) {
            e->prev = 0;
        } else {
            e->prev = (GuberMaster *)(base + (i - 1) * stride);
        }

        if (i == count - 1) {
            e->next = 0;
        } else {
            e->next = (GuberMaster *)(base + (i + 1) * stride);
        }
    }
}

void guberMasterPoolInitFamily0_Metropolis(int family)
{ guberMasterPoolInit(family, g_guberMasterStorage_f0, g_guberMasterFunctions_f0); }

void guberMasterPoolInitFamily1_Metropolis(int family)
{ guberMasterPoolInit(family, g_guberMasterStorage_f1, g_guberMasterFunctions_f1); }

void guberMasterPoolInitFamily2_Metropolis(int family)
{ guberMasterPoolInit(family, g_guberMasterStorage_f2, g_guberMasterFunctions_f2); }

void guberMasterPoolInitFamily3_Metropolis(int family)
{ guberMasterPoolInit(family, g_guberMasterStorage_f3, g_guberMasterFunctions_f3); }

void guberMasterPoolInitFamily4_Metropolis(int family)
{ guberMasterPoolInit(family, g_guberMasterStorage_f4, g_guberMasterFunctions_f4); }

void guberMasterPoolInitFamily5_Metropolis(int family)
{ guberMasterPoolInit(family, g_guberMasterStorage_f5, g_guberMasterFunctions_f5); }

void guberMasterPoolInitFamily6_Metropolis(int family)
{ guberMasterPoolInit(family, g_guberMasterStorage_f6, g_guberMasterFunctions_f6); }

void guberMasterPoolInitFamily7_Metropolis(int family)
{ guberMasterPoolInit(family, g_guberMasterStorage_f7, g_guberMasterFunctions_f7); }
