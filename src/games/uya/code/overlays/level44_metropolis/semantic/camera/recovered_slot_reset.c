/* Recovered direct-call per-player slot reset (Task 16, unnamed recovered-call tier -- not
 * linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern unsigned char g_cameraSlotRecords[];   /* 0x255d10, stride 0x800 per player */
extern int g_cameraActiveSlotIndex[];         /* 0x248000, one word per player */

#define SLOT_BLOCK_STRIDE 0x0800   /* 2048 */
#define SLOT_RECORD_COUNT 32
#define SLOT_RECORD_SIZE  64
#define SLOT_FLAG_OFFSET  0x001D   /* byte, within each 64-byte record */

/* metropolisRecoveredDirectCall_00439670  76 bytes / 19 instructions
 * proposed : cameraResetPlayerSlotRecords  == metropolisRecoveredDirectCall_00439670 0x439670
 * evidence : sole caller is `cameraResetGlobalState`, which passes the same player index it has
 *            just used to stride a 176-byte array; this clears one byte in each of 32 records and
 *            then parks a per-player word at -1.
 * contract : (int playerIndex) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the 64-byte record stride and the 32 count are read straight off the loop, but
 *            nothing here shows what a record *is*. `0x255d10` and `0x248000` are unnamed
 *            elsewhere in the tree, so both symbol names above are mine and provisional.
 *
 * ## THE LOOP RUNS BACKWARDS THROUGH 32 RECORDS
 *
 *     p = 0x255d10 + playerIndex * 2048 + 2013;   /- 2013 = 0x7DD -/
 *     i = 31;
 *     do { *p = 0; i--; p -= 64; } while (i >= 0);
 *
 * It starts at the **last** record's flag (`+0x7DD`) and walks down by 64, so the first byte
 * cleared is the highest address and the last is `+0x1D`. That makes `+0x1D` the flag's offset
 * inside a 64-byte record, and `0x800` the per-player block stride -- neither of which is
 * apparent from the base address alone.
 *
 * The same descending-clear idiom as `effectChildListClear` and `vaEnterNetworkedGameplaySystems`
 * in Task 13. Reproduce the direction: a forward loop emits different addressing, and the base
 * address `0x255d10` never appears as an operand -- only `base + index*2048 + 2013` does.
 *
 * ## TWO `nop`s SIT INSIDE THE LOOP BODY, AND OBJDUMP HIDES THEM
 *
 * The listing for `0x439690`-`0x439694` is a bare `...` line, because objdump elides runs of zero
 * bytes. Those two words are `00000000` -- two `nop`s between the decrement and the `bgez`.
 * A four-instruction loop body is really six.
 *
 * **This is a trap worth naming for the rest of Task 16.** A `...` in the disassembly is not a
 * formatting artefact, it is instructions. Any function whose listed instruction count falls short
 * of `size / 4` has elided zero words; check before concluding anything about its shape. Here the
 * TSV says 76 bytes = 19 instructions and the listing shows 17.
 *
 * ## The index is scaled two different ways in one function
 *
 * `sll $3,$4,0xb` (x2048) for the record block and `sll $2,$4,0x2` (x4) for the word array at
 * `0x248000`. Two shifts, two different globals, one index -- so the per-player record block and
 * the per-player active-slot word are separate structures that happen to share an index.
 *
 * ## The sentinel store is in the `jr` delay slot
 *
 *     jr $31
 *       sw $4,0($2)        ; g_cameraActiveSlotIndex[playerIndex] = -1
 *
 * `-1` is built into `$4` -- overwriting the incoming player index -- two instructions before the
 * return, after the index has been consumed by both shifts. Reusing the argument register for the
 * sentinel is what lets the store fit in the delay slot.
 */
void cameraResetPlayerSlotRecords_Metropolis(int playerIndex)
{
    unsigned char *flag = g_cameraSlotRecords + playerIndex * SLOT_BLOCK_STRIDE
                        + SLOT_FLAG_OFFSET + (SLOT_RECORD_COUNT - 1) * SLOT_RECORD_SIZE;
    int i = SLOT_RECORD_COUNT - 1;

    do {
        *flag = 0;
        i--;
        flag -= SLOT_RECORD_SIZE;
    } while (i >= 0);

    g_cameraActiveSlotIndex[playerIndex] = -1;
}
