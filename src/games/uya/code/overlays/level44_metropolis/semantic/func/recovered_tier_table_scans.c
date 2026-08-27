/* Recovered direct-call table scan and record reset (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern unsigned char g_activeRecordTable[];   /* 0x337360, 50 records of 68 bytes */
extern unsigned char g_streamRecordBase[];    /* 0x3a1980, stride 0xa430 */
extern int g_streamIngestFlag;                /* 0x242b88 */

#define AR_STRIDE     68
#define AR_SPAN       3400          /* 0x0d48 -> 50 records */
#define AR_LIVE_FLAG  0x0031        /* byte */
#define AR_KEY        0x001C
#define AR_RESULT     0x0000

#define SR_STRIDE     0xA430
#define SR_SPAN       0x14860
#define SR_COUNT_WORD 0x0000
#define SR_HANDLE     0x0004

/* metropolisRecoveredDirectCall_003e1200  72 bytes / 18 instructions
 * proposed : activeRecordFindHandleByKey  == metropolisRecoveredDirectCall_003e1200 0x3e1200
 * evidence : sole caller `effect109aQueueCreateFromPosition`; it walks a fixed table looking for a
 *            live record whose key matches the argument and returns that record's first word.
 * contract : (int key) -> int
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x337360` is unnamed elsewhere in the tree and lies well outside the overlay's usual
 *            `0x24xxxx`-`0x25xxxx` data band, so the table's owner is unknown
 *
 * ## THE BOUND IS AN END POINTER, NOT A COUNT
 *
 *     base = 0x337360;
 *     end  = base + 3400;          /- 3400 / 68 = 50 records -/
 *     while (p < end) { ... p += 68; }
 *
 * `3400` and `68` are both literals; the record count of 50 never appears. A reconstruction that
 * counts iterations instead of comparing pointers emits a different loop.
 *
 * ## `-1` IS "NOT FOUND", AND `0` IS A LEGITIMATE RESULT
 *
 * The miss path returns `-1` from its own `jr` delay slot. The hit path returns
 * `record[+0x00]`, which is *not* range-checked -- so a caller testing `if (result)` treats a
 * stored zero as a miss and `-1` as a hit. Only `!= -1` is correct.
 *
 * ## Both filters skip with branch-likely, so the advance is duplicated
 *
 *     bnel $2,$6,next          ; flag != 1
 *       addiu $3,$3,68
 *     ...
 *     bnel $2,$4,next          ; key mismatch
 *       addiu $3,$3,68
 *
 * `addiu $3,$3,68` appears twice, once in each annulled slot, and the loop test at `next` has the
 * flag reload in *its* branch-likely slot. Three copies of what is logically one advance-and-load.
 * That is why Ghidra-style output for functions like this looks like an if/else ladder with
 * repeated tails -- reconstruct it as one loop, but expect the triplication in the assembly.
 *
 * The live flag is a **byte** at `+0x31` tested against exactly `1`, not for truth -- the same
 * equality-not-truth convention as `effect109dGroupTickCooldown` in Task 13.
 */
int activeRecordFindHandleByKey_Metropolis(int key)
{
    unsigned char *p = g_activeRecordTable;
    unsigned char *end = g_activeRecordTable + AR_SPAN;

    while (p < end) {
        if (p[AR_LIVE_FLAG] == 1 && *(int *)(p + AR_KEY) == key) {
            return *(int *)(p + AR_RESULT);
        }
        p += AR_STRIDE;
    }
    return -1;
}

/* metropolisRecoveredDirectCall_00483410  72 bytes / 18 instructions
 * proposed : streamRecordPairReset  == metropolisRecoveredDirectCall_00483410 0x483410
 * evidence : sole caller `levelLoadIngestRuntimePackage`; it clears a global and stamps two
 *            large records with a zero count and a `-1` handle.
 * contract : (void) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the stride `0xa430` and the span `0x14860` give exactly two records, but nothing here
 *            describes what a record is; `0x3a1980` and `0x242b88` are unnamed elsewhere
 *
 * ## `dli` IS USED FOR A 16-BIT CONSTANT WITH BIT 15 SET
 *
 *     dli $4,0xa430
 *
 * `addiu $4,$0,0xa430` would **sign-extend** to `0xFFFFA430`. This is the same sign-extension
 * avoidance batch 4 found for 32-bit constants with bit 31 set (`dli`/`dsll`/`ori` for
 * `0x8066ccff`), one width down: **any immediate with its top bit set is built the long way.**
 * Writing `0xa430` plainly emits `addiu` and produces the wrong value.
 *
 * Note the end pointer is formed with `lui 1` + `ori 0x4860` for `0x14860` -- bit 15 of the low
 * half is set there too, and `ori` avoids the same trap.
 *
 * ## EXACTLY TWO RECORDS, AND THE FIRST STAMP IS OUTSIDE THE LOOP
 *
 *     p[+0x04] = -1;                       /- before the loop -/
 *     do { p[+0x00] = 0; p += 0xa430;
 *          if (p < end) p[+0x04] = -1;     /- in the branch-likely slot -/
 *     } while (p < end);
 *
 * The `-1` store is peeled: once before the loop and once per surviving iteration, from the
 * `bnezl` annulled slot. So the two records are stamped by two textually different instructions.
 * `0x14860 / 0xa430` is 1.99, so the loop body runs twice and the second record's `+0x00` is
 * cleared by the final pass while its `+0x04` was set by the previous one.
 *
 * ## The global is cleared first and never read here
 *
 * `sw $0,11144($1)` targets `0x242b88` before any record work. Whatever consumes it is elsewhere;
 * the ordering is the only thing this function says about it.
 */
void streamRecordPairReset_Metropolis(void)
{
    unsigned char *p = g_streamRecordBase;
    unsigned char *end = g_streamRecordBase + SR_SPAN;

    g_streamIngestFlag = 0;
    *(int *)(p + SR_HANDLE) = -1;
    do {
        *(int *)(p + SR_COUNT_WORD) = 0;
        p += SR_STRIDE;
        if (p < end) {
            *(int *)(p + SR_HANDLE) = -1;
        }
    } while (p < end);
}
