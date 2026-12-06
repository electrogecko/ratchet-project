/* Recovered direct-call key lookup and GIF-slot initialiser (Task 16, unnamed recovered-call
 * tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern unsigned char g_packageKeyTable[];   /* 0x3bc380, 8-byte entries, -1 terminated */

#define REC_KEY     0x0000   /* short */
#define REC_INDEX   0x0002   /* short */
#define REC_VALUE   0x0004
#define KT_STRIDE   8
#define KT_KEY      0x0000
#define KT_VALUE    0x0004

/* metropolisRecoveredDirectCall_004b7d30  108 bytes / 27 instructions
 * proposed : packageResolveKeyToIndexAndValue  == metropolisRecoveredDirectCall_004b7d30 0x4b7d30
 * evidence : sole caller `levelLoadIngestRuntimePackage`; it searches a terminated table for the
 *            record's key and writes both the index and the matched value back into the record.
 * contract : (unsigned char *record) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x3bc380` is unnamed elsewhere and sits outside the overlay's usual data band
 *
 * ## A MISS STILL WRITES -- IT STORES THE TERMINATOR'S INDEX AND READS PAST IT
 *
 * All three exits -- table empty, first entry matches, and **terminator reached** -- converge on
 * the same tail, which unconditionally does:
 *
 *     record[+0x02] = index;                       (halfword)
 *     record[+0x04] = table[index].value;
 *
 * On a miss `index` is the position of the `-1` terminator, so the value read is whatever follows
 * the terminator in memory. There is no not-found signal and no guard. A caller cannot tell a hit
 * from a miss except by re-checking the table itself.
 *
 * ## The key is a HALFWORD in the record and a WORD in the table
 *
 *     lh $2,0($6)          ; record key, signed halfword
 *     lw $2,0($3)          ; table key, full word
 *     bne $2,$4,loop
 *
 * The comparison is 64-bit on the R5900, against a sign-extended 16-bit key. A table entry above
 * `0x7fff` can therefore never match, and a negative record key would need the table to store the
 * sign-extended form. Same width mismatch class as `moby[+0x94]` (batch 14), and worth flagging
 * because the record field is *written* by this function as a halfword too.
 *
 * ## The first entry is tested outside the loop, and the advance is duplicated
 *
 *     beq $3,$2,tail        ; entry 0 checked before the loop is entered
 *     ...
 *     addiu $3,$3,8         ; 0x4b7d60, before the body
 *     ...
 *     addiu $3,$3,8         ; 0x4b7d7c, in the bne delay slot
 *
 * Two textual advances for one logical step -- the same peeled-first-iteration shape as
 * `attachedMobyBumpSpawnCounter` (batch 19) and `activeRecordFindHandleByKey` (batch 12). It is
 * this tier's standard search idiom.
 */
void packageResolveKeyToIndexAndValue_Metropolis(unsigned char *record)
{
    int first = *(int *)(g_packageKeyTable + KT_KEY);
    short key;
    int index = 0;

    if (first != -1) {
        key = *(short *)(record + REC_KEY);
        if (first != key) {
            unsigned char *entry = g_packageKeyTable;

            for (;;) {
                entry += KT_STRIDE;
                if (*(int *)(entry + KT_KEY) == -1) {
                    index++;
                    break;
                }
                index++;
                if (*(int *)(entry + KT_KEY) == key) {
                    break;
                }
            }
        }
    }

    *(short *)(record + REC_INDEX) = (short)index;
    *(int *)(record + REC_VALUE) =
        *(int *)(g_packageKeyTable + index * KT_STRIDE + KT_VALUE);
}

/* metropolisRecoveredDirectCall_003c5080  112 bytes / 28 instructions
 * proposed : lavaGunInitGroundFlameSlot  == metropolisRecoveredDirectCall_003c5080 0x3c5080
 * evidence : sole caller `lavaGunActivateGroundFlameSlot`; it primes a slot with a fixed float
 *            pattern and a 64-bit GIF tag.
 * contract : (unsigned char *slot) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the float block's meaning is not visible here; the layout below is offsets, not
 *            semantics
 *
 * ## THE 64-BIT LITERAL `0xff9000000260` IS THE GIF TAG FROM TASK 13
 *
 *     dli   $2,0xff90
 *     dsll32 $2,$2,0x0
 *     ori   $2,$2,0x260
 *     sd    $2,128($4)
 *
 * Task 13 recorded this exact literal shared between `effectOClass0ea7InitEffectTexState` and
 * `vaSetupEffectTex`, identifying them as initialiser and filler for one GIF packet. **This is a
 * third function using it**, which confirms it as a shared packet header rather than a local
 * constant and ties the lava-gun flame slot into the same GIF path.
 *
 * Note how it is built: `dli` for the high halfword, `dsll32` to place it, `ori` for the low bits
 * -- the sign-extension-avoiding construction from batches 4 and 12, here at 64-bit width. The
 * store is a genuine `sd`, so the field is 64 bits, not two words.
 *
 * ## STORES ARE GROUPED BY VALUE, NOT BY ADDRESS
 *
 * The emission order is: `+0x3c`, `+0x80`, `+0x38`, `+0x14`, `+0x70`, `+0x08`, `+0x18`, `+0x28`,
 * `+0x04`, `+0x24`, `+0x34`, `+0x00`, `+0x10`, `+0x20`, `+0x30`, `+0x0c`, `+0x1c`, `+0x2c`.
 *
 * Sorted by *value* it is obvious: every `2.0f` together, every `-1.0f` together, all four zero
 * words together, then all six `1.0f` stores. Each run reuses one loaded immediate.
 *
 * This is the same optimisation shape Task 13 documented for
 * `effectOClass0ea7InitEffectTexState`, which writes 27 words the same way. **Reordering into
 * address order changes the emitted code** -- the constants would have to be rematerialised.
 *
 * ## The block is a 4x4 word grid plus two wide fields
 *
 * `+0x00`..`+0x3c` is sixteen words in a repeating pattern of `0, -1.0f, 1.0f, 1.0f` per row of
 * four, with `+0x18`/`+0x38` carrying `2.0f` instead. `+0x70` is a 64-bit zero and `+0x80` the GIF
 * tag. Written as a matrix initialiser it would look regular; written in emission order it looks
 * random. Both descriptions are of the same bytes.
 */
void lavaGunInitGroundFlameSlot_Metropolis(unsigned char *slot)
{
    *(float *)(slot + 0x3C) = 1.0f;
    *(unsigned long long *)(slot + 0x80) = 0xFF9000000260ULL;
    *(float *)(slot + 0x38) = 2.0f;
    *(float *)(slot + 0x14) = -1.0f;
    *(unsigned long long *)(slot + 0x70) = 0;
    *(int *)(slot + 0x08) = 0;
    *(float *)(slot + 0x18) = 2.0f;
    *(int *)(slot + 0x28) = 0;
    *(float *)(slot + 0x04) = -1.0f;
    *(float *)(slot + 0x24) = 1.0f;
    *(float *)(slot + 0x34) = 1.0f;
    *(int *)(slot + 0x00) = 0;
    *(int *)(slot + 0x10) = 0;
    *(int *)(slot + 0x20) = 0;
    *(int *)(slot + 0x30) = 0;
    *(float *)(slot + 0x0C) = 1.0f;
    *(float *)(slot + 0x1C) = 1.0f;
    *(float *)(slot + 0x2C) = 1.0f;
}
