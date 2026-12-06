/* Recovered direct-call series accumulation, table lookup and colour packing (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void mobyGetColorRgb_Metropolis(void *moby, int *r, int *g, int *b);  /* 0x46c8f0 */

extern unsigned char g_stormCellTable[];   /* 0x259a80 */

#define STORM_ROW_SHIFT   7    /* 128-byte rows */
#define STORM_COL_SHIFT   4    /* 16-byte columns */
#define SRC_MAJOR         0x054C   /* byte */
#define SRC_MINOR         0x0557   /* byte */

/* metropolisRecoveredDirectCall_003e7cb0  60 bytes / 15 instructions
 * proposed : integrateConstantAcceleration  == metropolisRecoveredDirectCall_003e7cb0 0x3e7cb0
 * evidence : the body is exactly `n*v + n*(n-1)/2 * a`, the closed form of summing `v + k*a` for
 *            `k = 0 .. n-1`. Sole caller `effect109dBuildPathCandidatePoint` uses it to project a
 *            path point `n` steps ahead.
 * contract : (int n, float v, float a) -> float
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : "velocity" and "acceleration" are the shape; nothing here names the two floats
 *
 * ## A CLOSED-FORM ARITHMETIC SERIES, NOT A LOOP
 *
 *     return n * v  +  (n * (n - 1)) * a * 0.5f;
 *
 * `sum(v + k*a, k = 0..n-1)` = `n*v + a*n*(n-1)/2`. Recognising it matters: a reconstruction
 * written as a loop is algebraically right and structurally unrelated.
 *
 * ## THE INTEGER PRODUCT IS COMPUTED BEFORE THE CONVERSION, SO IT CAN OVERFLOW FIRST
 *
 *     addiu $2,$4,-1
 *     mult  $2,$2,$4        ; (n-1) * n  in 32-bit INTEGER arithmetic
 *     mtc1  $2,$f0
 *     cvt.s.w $f0,$f0
 *
 * `n*(n-1)` is formed as an `int` and only then converted to float. For `n` around 46341 the
 * product wraps and the result goes negative -- whereas computing it in float would not. Callers
 * are passing small step counts, so this is latent, but it is a real difference from the obvious
 * float-first reconstruction.
 *
 * Note this is the EE three-operand `mult rd,rs,rt`, writing `$2` directly rather than going
 * through `LO`.
 *
 * ## `0.5f` is multiplied in last, and built in a register
 *
 * `lui 0x3f00` + `mtc1` gives `0.5f`; the halving is applied to `(n*(n-1)) * a` **after** the
 * acceleration multiply, not folded into a `/2` on the integer. Order is fixed: the `add.s` that
 * combines the two terms sits in the `jr` delay slot.
 *
 * `n` is converted to float twice over -- once directly (`$f1`) and once as part of the product --
 * so the `mtc1`/`cvt.s.w` pair appears twice with a `nop` between each `mtc1` and its `cvt`.
 */
float integrateConstantAcceleration_Metropolis(int n, float v, float a)
{
    return (float)n * v + (float)(n * (n - 1)) * a * 0.5f;
}

/* metropolisRecoveredDirectCall_00438e68  60 bytes / 15 instructions
 * proposed : stormCellFlagSet  == metropolisRecoveredDirectCall_00438e68 0x438e68
 * evidence : sole caller `n60StormUpdate`; it indexes a byte table at `0x259a80` by a row derived
 *            from a source record and a column from its first argument, and returns whether the
 *            byte is non-zero.
 * contract : (int column, unsigned char *source) -> int
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x259a80` is unnamed elsewhere; the row/column reading rests on the two shift
 *            amounts, and which axis is which is a convention I have chosen
 *
 * ## A NULL SOURCE SELECTS ROW ZERO RATHER THAN FAILING
 *
 *     beqz $5,0x438e80
 *       daddu $2,$0,$0        ; delay slot: row index = 0
 *
 * The null check does not return -- it falls into the shared address computation with a zero row.
 * So a null source is a *valid* lookup of row 0, not an error. A caller cannot distinguish
 * "no source" from "row 0 is set".
 *
 * ## The row index is a two-field composite
 *
 *     row = source[+0x54c] * 4 + source[+0x557];
 *
 * Two unsigned bytes eleven apart, combined as a base-4 pair -- so `+0x557` is expected to hold
 * 0..3 and `+0x54c` is the major index. If `+0x557` ever exceeds 3 the rows overlap silently.
 *
 * ## Address arithmetic: rows are 128 bytes, columns 16
 *
 *     addr = 0x259a80 + (column << 4) + (row << 7);
 *
 * Eight columns per row, if the strides are meant to tile. The final `sltu $0,$2` normalises the
 * byte to 0/1 -- so unlike `mobyFlagBeBit2` (batch 5) this predicate *is* boolean. The tier
 * remains inconsistent about that; check each one.
 */
int stormCellFlagSet_Metropolis(int column, unsigned char *source)
{
    int row = 0;

    if (source != 0) {
        row = source[SRC_MAJOR] * 4 + source[SRC_MINOR];
    }
    return g_stormCellTable[(column << STORM_COL_SHIFT) + (row << STORM_ROW_SHIFT)] != 0;
}

/* metropolisRecoveredDirectCall_0047cb88  72 bytes / 18 instructions
 * proposed : mobyPackColorWithHighBit  == metropolisRecoveredDirectCall_0047cb88 0x47cb88
 * evidence : it calls `mobyGetColorRgb` into three stack slots and folds them into one word with
 *            bit 31 forced. Callers are `effect109dInitRuntimeState` and
 *            `effect109fInitRuntimeState`.
 * contract : (Moby *moby) -> unsigned int
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the channel order below follows the byte positions; nothing here proves which of the
 *            three outputs `mobyGetColorRgb` calls red
 *
 * ## THE OUT-PARAMETER ADDRESSES ARE BUILT WITH `ori`, NOT `addiu`
 *
 *     daddu $5,$29,$0
 *     ori   $6,$29,0x4
 *     ori   $7,$29,0x8
 *
 * `$29 | 4` equals `$29 + 4` **only because the stack pointer is 16-byte aligned** by the EE ABI,
 * so the low four bits are known zero. It is one instruction either way; the compiler picked `ori`
 * because it could prove the alignment.
 *
 * Worth recognising elsewhere in the tier: an `ori` against `$29` or another known-aligned base is
 * address arithmetic, not a bit operation. Reading it as a flag merge would be wrong.
 *
 * ## The pack forces bit 31, so the result is never a plain colour
 *
 *     result = (c << 16) | ((b << 8) | 0x80000000) | a;
 *
 * `0x80000000` is `or`-ed into the middle term rather than applied at the end, which is why the
 * constant appears before the third load. The three components occupy bits 0-7, 8-15 and 16-23,
 * leaving 24-30 clear and 31 set -- the shape of a GS colour word with a fixed high alpha bit.
 *
 * ## The three results are read back in a different order from how they were written
 *
 * The callee fills slots `0`, `4`, `8`; this reads `4`, then `8`, then `0`, interleaving the loads
 * with the shifts and with the `$31` restore. `ld $31,16($29)` lands **between** two `or`s. A
 * reconstruction that reads the slots in order schedules differently.
 */
unsigned int mobyPackColorWithHighBit_Metropolis(void *moby)
{
    int a;
    int b;
    int c;

    mobyGetColorRgb_Metropolis(moby, &a, &b, &c);
    return (unsigned int)(c << 16) | ((unsigned int)(b << 8) | 0x80000000u) | (unsigned int)a;
}
