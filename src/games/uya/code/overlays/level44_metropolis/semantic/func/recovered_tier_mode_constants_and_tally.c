/* Recovered direct-call mode-constant selection and slot tally (Task 16, unnamed recovered-call
 * tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern int  g_layoutMode;        /* 0x34f4d4 */
extern unsigned char g_tallyBase[];  /* 0x34f2e0, list pointer at +0x20c */

#define TALLY_LIST   0x020C
#define ENTRY_VALUE  0x00A8
#define TALLY_COUNT  8

/* metropolisRecoveredDirectCall_0049c390  356 bytes / 89 instructions
 * proposed : modeSelectConstantsAndTallySlots  == metropolisRecoveredDirectCall_0049c390 0x49c390
 * contract : (int *outMode, float *outA, float *outB, float *outC, int *zeroCount, int *oneCount)
 *            -> void
 * confidence: medium -- **no resolvable call site**
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : this is one of the four entries with no `jal` anywhere in the overlay, so the
 *            argument roles below come entirely from the body (brief rule 4 caps confidence at
 *            medium). The jump table at `0x39ec00` has not been checked for a match.
 *
 * ## CORRECTION: MY OWN "BAD BOUNDARY" SUSPICION WAS WRONG
 *
 * A previous pass read only the head and tail of this function and recorded it as a suspected
 * mis-boundaried entry, because `$4` is an output pointer in the head and a loop index in the
 * tail, and `$5` is a pointer in the head and a comparand in the tail.
 *
 * Reading `0x49c444`-`0x49c49c` settles it: the join **deliberately reassigns those registers**
 * after their last use.
 *
 *     swc1 $f2,0($6)  /  swc1 $f1,0($7)      ; last uses of $6 and $7 as outputs
 *     sw   $0,0($8)   /  sw   $0,0($9)       ; zero the two counters
 *     addiu $6,$2,-3360                      ; $6 REASSIGNED -> 0x34f2e0
 *     daddu $4,$0,$0                         ; $4 REASSIGNED -> loop index
 *     addiu $5,$0,1                          ; $5 REASSIGNED -> comparand
 *
 * One function, two phases, with the argument registers recycled between them. **Incompatible
 * register roles across a function are not evidence of a bad boundary** -- they are evidence that
 * the arguments are dead by the join. Check the join before doubting the extent. The suspicion is
 * struck from the progress note.
 *
 * ## FOUR CONSTANT TRIPLES SELECTED BY MODE
 *
 * | mode | `*outA` | `*outB` | `*outC` |
 * |---|---|---|---|
 * | 4 | `0xbe1374bc` | `0x3d75c28f` | `0x3d930be1` |
 * | 5 | `0xbe1a9fbe` | `0x3d3c6a7f` | `0x3d6978d5` |
 * | 6 | `0xbe1db22d` | `0x3d1a0275` | `0x3d408312` |
 * | other | `0xbe22d0e5` | `0x3cf5c28f` | `0x3d27ef9e` |
 *
 * Bit patterns, not decimals, because that is what the assembly holds -- roughly -0.144/0.060/0.072
 * for mode 4, drifting monotonically to -0.159/0.030/0.041 for the default. The first is negative
 * in every case and the other two positive; the default continues the trend past mode 6 rather
 * than resetting, which suggests the modes are ordered rather than categorical.
 *
 * All twelve are built `lui` + `ori` + `mtc1`. `*outA` is stored **inside each arm** (four separate
 * `swc1 $f0,0($5)` instructions) while `*outB` and `*outC` are stored **once at the join** -- so the
 * first output is written four different ways and the other two once each.
 *
 * The dispatch is a comparison chain, not a table: `== 5` first, then a `< 6` split to separate 4
 * from 6. Mode 5 is tested before the range split, so it is the expected common case.
 *
 * ## THE TALLY COUNTS TWO VALUES AND IGNORES EVERYTHING ELSE
 *
 *     for (i = 0; i < 8; i++) {
 *         v = ((int *)base[+0x20c])[i][+0xa8];
 *         if      (v == 0) (*zeroCount)++;
 *         else if (v == 1) (*oneCount)++;
 *     }
 *
 * A value of 2 or more is counted by neither, so the two counters need not sum to eight. The list
 * pointer at `+0x20c` is **re-loaded every iteration** -- it rides the `bnezl` delay slot -- so a
 * concurrent change to the list is picked up mid-scan.
 *
 * The loop-continue test `i < 8` is computed in the *first* branch's delay slot, three instructions
 * before it is used, and both counter increments jump to the same join.
 */
void modeSelectConstantsAndTallySlots_Metropolis(int *outMode, float *outA, float *outB,
                                                 float *outC, int *zeroCount, int *oneCount)
{
    int mode = g_layoutMode;
    unsigned int a;
    unsigned int b;
    unsigned int c;
    int i;

    *outMode = mode;

    if (mode == 5) {
        a = 0xBE1A9FBEu; b = 0x3D3C6A7Fu; c = 0x3D6978D5u;
    } else if (mode == 4) {
        a = 0xBE1374BCu; b = 0x3D75C28Fu; c = 0x3D930BE1u;
    } else if (mode == 6) {
        a = 0xBE1DB22Du; b = 0x3D1A0275u; c = 0x3D408312u;
    } else {
        a = 0xBE22D0E5u; b = 0x3CF5C28Fu; c = 0x3D27EF9Eu;
    }
    *(unsigned int *)outA = a;
    *(unsigned int *)outB = b;
    *(unsigned int *)outC = c;

    *zeroCount = 0;
    *oneCount = 0;

    for (i = 0; i < TALLY_COUNT; i++) {
        int value = *(int *)(*(unsigned char **)(g_tallyBase + TALLY_LIST) + i * 4
                             + ENTRY_VALUE);

        if (value == 0) {
            (*zeroCount)++;
        } else if (value == 1) {
            (*oneCount)++;
        }
    }
}
