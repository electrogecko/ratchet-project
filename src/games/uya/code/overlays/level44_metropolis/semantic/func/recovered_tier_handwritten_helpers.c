/* Recovered direct-call hand-written helpers: DMA waits, a checksum, packed field reads
 * (Task 16, unnamed recovered-call tier -- not linked).
 * Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern unsigned char g_packageSection0Base[];   /* 0x25ba00 -- published by 0x461540 (batch 3) */

#define DMA_STATUS_BUSY 0x0100
#define MOBY_CLASS      0x0024
#define CLASS_ENTRY_N   0x002E   /* short */

/* metropolisRecoveredDirectCall_004bd894  40 bytes / 10 instructions
 * metropolisRecoveredDirectCall_004bd8bc  40 bytes / 10 instructions
 * proposed : gfxWaitDmaChannelIdleC  == metropolisRecoveredDirectCall_004bd894 0x4bd894
 *            gfxWaitDmaChannelIdleD  == metropolisRecoveredDirectCall_004bd8bc 0x4bd8bc
 * contract : (volatile unsigned char *registerBase) -> void
 * confidence: medium-high
 * matchable: NO -- hand-written assembly
 * risks    : as batch 7 -- the hardware register behind the offset is not recoverable here
 *
 * ## THE DMA-WAIT FAMILY IS FOUR ENTRIES, AND THE OFFSET IS THE ONLY VARIABLE
 *
 * With `0x4bba5c` and `0x4bce30` from batch 7 this makes four, all sharing the same ten
 * instructions and differing only in one displacement:
 *
 * | address | offset | caller |
 * |---|---|---|
 * | `0x4bba5c` | `-0x3000` | `gfxBuildTerrainRenderBuckets` |
 * | `0x4bce30` | `-0x3000` | *(none resolvable)* |
 * | `0x4bd894` | **`-0x2c00`** | `gfxEmitTerrainPostBucketDma` |
 * | `0x4bd8bc` | `-0x3000` | `gfxEmitTerrainPostBucketDma` |
 *
 * `gfxEmitTerrainPostBucketDma` calls two of them back to back on different offsets, which is what
 * identifies the displacement as a **channel selector** rather than a fixed register: the same
 * poll, two channels, one after the other. Three of the four use `-0x3000`.
 *
 * Whoever writes these out should keep four separate symbols. They are not a parameterised helper
 * -- the offset is baked into each copy, which is exactly why there are four of them.
 *
 * ## Same two hand-written tells as batch 7
 *
 * `$1`/`$at` as the loop variable (requires `.set noat`), and `lui $31,0x7000` in the `jr` delay
 * slot leaving the EE scratchpad base in the return-address register. Three elided `nop`s between
 * the load and its use, hidden by objdump as `...` -- 7 listed instructions for 40 bytes.
 */
void gfxWaitDmaChannelIdleC_Metropolis(volatile unsigned char *registerBase)
{
    while (*(volatile int *)(registerBase - 0x2C00) & DMA_STATUS_BUSY) {
    }
}

void gfxWaitDmaChannelIdleD_Metropolis(volatile unsigned char *registerBase)
{
    while (*(volatile int *)(registerBase - 0x3000) & DMA_STATUS_BUSY) {
    }
}

/* metropolisRecoveredDirectCall_00445e28  44 bytes / 11 instructions
 * proposed : packageSection0ReadStatusCode  == metropolisRecoveredDirectCall_00445e28 0x445e28
 * contract : (void) -> int
 * confidence: medium
 * matchable: NO -- hand-written assembly (trapping `addi`)
 * risks    : the address is `0x25ba00`, which batch 3 identified as the *package section-0 base*,
 *            yet the sole caller is `playerResolveGroundContactFrame`. Either the global is shared
 *            between two subsystems or one of the two attributions is wrong. **Unresolved.**
 *
 * ## TRAPPING `addi` MAKES THIS HAND-WRITTEN
 *
 *     addi $3,$0,96        ; not addiu
 *     ...
 *     addi $2,$0,-1        ; not addiu
 *
 * GCC 3.2.3 emits `addiu` for constant materialisation without exception. Trapping `addi` against
 * `$0` cannot overflow, so the two are semantically identical here -- which is precisely why no
 * compiler would pick the trapping form. Catalogued in handoff section 8.3.
 *
 * ## It returns a 2-bit field, or -1
 *
 *     v = *(int *)(0x25ba00 + 0x1c);
 *     if (v < 0) return -1;
 *     return (v & 0x60) >> 5;
 *
 * Mask `0x60` then shift 5 extracts bits 5-6, so the result is 0..3 with -1 as an error. The mask
 * happens in the `bltz` delay slot, so it is computed even on the error path.
 *
 * A caller testing `if (f())` treats code 0 as failure and -1 as success -- the sign test is the
 * only correct one.
 *
 * ## The address cross-links to batch 3, and that is a problem worth flagging
 *
 * `0x25ba00` is where `levelRelocateRuntimePackageTables` publishes its section-0 pointer. Here it
 * is read as a plain word at `+0x1c` by player ground-contact code. Both readings cannot be
 * casually true. Recorded, not resolved -- do not rename either symbol until a third sighting
 * settles it.
 */
int packageSection0ReadStatusCode_Metropolis(void)
{
    int v = *(int *)(g_packageSection0Base + 0x1C);

    if (v < 0) {
        return -1;
    }
    return (v & 0x60) >> 5;
}

/* metropolisRecoveredDirectCall_00452478  48 bytes / 12 instructions
 * proposed : byteSumChecksum  == metropolisRecoveredDirectCall_00452478 0x452478
 * evidence : sole caller `soundUpdateListenerAndBackend`; it sums bytes pairwise and returns the
 *            total.
 * contract : (const unsigned char *data, int length) -> int
 * confidence: medium-high
 * matchable: NO -- hand-written assembly (trapping `add`/`addi` throughout)
 * risks    : none
 *
 * ## EVERY ARITHMETIC INSTRUCTION IS THE TRAPPING FORM
 *
 *     addi $2,$0,0        addi $4,$4,2       addi $5,$5,-2
 *     add  $2,$2,$6       add  $2,$2,$7
 *
 * Not one `addu`/`addiu` in the body. A sum of unsigned bytes will not overflow a 32-bit signed
 * accumulator for any plausible length, so the trapping forms are harmless -- and unmistakably
 * hand-written. This is the clearest example of the tell in the tier so far.
 *
 * ## IT IS A `do`/`while`, SO A ZERO LENGTH STILL READS TWO BYTES
 *
 * Entry falls straight into the loop body and the test is at the bottom (`bgtz $5`). With
 * `length <= 0` the function still loads `data[0]` and `data[1]` and adds them. An **odd** length
 * likewise reads one byte past the end, because the counter steps by two and is tested for
 * strictly positive.
 *
 * Both are real behaviours a caller may depend on -- or may be latent overreads. Reproduce them;
 * do not add a guard.
 *
 * ## The second accumulation is in the branch delay slot
 *
 *     bgtz $5,loop
 *       add $2,$2,$7      ; the odd byte, added on EVERY iteration including the last
 *
 * A non-likely branch, so it lands whether or not the loop continues. Hoisting it above the branch
 * changes nothing semantically and everything structurally.
 */
int byteSumChecksum_Metropolis(const unsigned char *data, int length)
{
    int sum = 0;

    do {
        unsigned char lo = data[0];
        unsigned char hi = data[1];

        data += 2;
        sum += lo;
        length -= 2;
        sum += hi;
    } while (length > 0);

    return sum;
}

/* metropolisRecoveredDirectCall_0046ae50  48 bytes / 12 instructions
 * proposed : mobyClassTailEntryEnabled  == metropolisRecoveredDirectCall_0046ae50 0x46ae50
 * evidence : sole caller `chunkSpawn`; it indexes the moby's class by a count held in the class
 *            itself and tests one byte of the addressed entry.
 * contract : (Moby *moby, int bias) -> int
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `$5` is added to an already-computed address, so calling it a bias is structural.
 *            What the 16-byte entries are is not visible here.
 *
 * ## THE INDEX COMES FROM THE CLASS AND POINTS PAST ITS OWN HEADER
 *
 *     cls = moby->class;              (+0x24)
 *     n   = cls->count;               (+0x2e, signed halfword)
 *     if (n == 0) return 0;
 *     entry = bias + cls + n * 16;
 *     return (entry[1] ^ 0xff) != 0;
 *
 * The class supplies both the base and the element count, and the entry addressed is the one
 * **at** index `n` -- i.e. one past a zero-based array of `n` items, or the last item of a
 * one-based one. Which it is decides whether this reads live data or a terminator; nothing here
 * settles it, and `chunkSpawn` would have to be read to find out.
 *
 * The `sll $3,$3,0x4` sits in the zero-check delay slot, so the scaling happens even when the
 * function is about to return 0.
 *
 * ## `xori 0xff` + `sltu $0` is "differs from 255", not "is non-zero"
 *
 *     xori $2,$2,0xff
 *     sltu $2,$0,$2
 *
 * The XOR maps `0xff` to zero and everything else to non-zero, then `sltu $0,$2` normalises to
 * 0/1. So the predicate is **`entry[1] != 0xff`** -- `0xff` is the sentinel, and a byte of `0`
 * counts as enabled. Reading this as a plain truth test inverts the meaning for the two most
 * likely values.
 *
 * Unlike `mobyFlagBeBit2` (batch 5) this one *is* normalised to 0/1, so the tier is inconsistent
 * about it. Check every predicate individually.
 */
int mobyClassTailEntryEnabled_Metropolis(void *moby, int bias)
{
    unsigned char *cls = *(unsigned char **)((unsigned char *)moby + MOBY_CLASS);
    short n = *(short *)(cls + CLASS_ENTRY_N);
    unsigned char *entry;

    if (n == 0) {
        return 0;
    }
    entry = (unsigned char *)(bias + (int)(cls + n * 16));
    return (entry[1] ^ 0xFF) != 0;
}
