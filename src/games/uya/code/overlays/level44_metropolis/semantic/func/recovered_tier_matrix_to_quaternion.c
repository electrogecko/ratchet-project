/* Recovered direct-call matrix-to-quaternion conversion (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern const int g_quatNextIndex[3];   /* 0x2433a8 -- {1, 2, 0}, copied to the stack on entry */

/* metropolisRecoveredDirectCall_00479fe0  580 bytes / 145 instructions
 * proposed : quatFromMatrix3x3Impl  == metropolisRecoveredDirectCall_00479fe0 0x479fe0
 * evidence : sole caller `quatFromMatrix3x3_Metropolis`; the body is Shepperd's method with the
 *            standard trace test and largest-diagonal fallback.
 * contract : (float *outQuat, const float *matrix) -> void
 * confidence: medium-high
 * matchable: NO -- see the malformed `sqrt.s` below
 * risks    : `0x2433a8` is data, not in the objdump text, so the `{1, 2, 0}` contents are inferred
 *            from the algorithm rather than read. Everything else is traced.
 *
 * ## A MALFORMED `sqrt.s` THAT OBJDUMP REFUSES TO DECODE
 *
 *     0x47a04c:  46000144   sqrt.s $f5,$f0        <- canonical, ft = 0
 *     0x47a170:  46020144   c1     0x20144        <- ft = $f2, NOT ZERO
 *
 * Both words are `sqrt.s` with `fd = $f5`, `fs = $f0`, but the second sets the `ft` field to 2.
 * The MIPS FP format requires `ft = 0` for `sqrt.s`, so objdump gives up and prints the raw
 * `c1 0x20144`. The R5900 ignores `ft` for this opcode, so it executes as a square root either
 * way.
 *
 * **No compiler emits this.** It is a hand-assembled word, and it is the strongest of the tells
 * catalogued in this tier -- stronger than trapping `add` or `$at` as a general register, because
 * the encoding is not merely unusual but invalid. Tagged `matchable: NO`.
 *
 * It also leaves a real ambiguity I have not resolved. The algorithm needs `sqrt` of the value
 * just computed in `$f2`; the encoding names `$f0` as the source. Either the author intended
 * `sqrt.s $f5,$f2` and mis-encoded the operand, or `$f0` genuinely carries the value at that
 * point through a path I have not traced. **The C below writes the algorithmically correct form.**
 * Anyone attempting a byte match must reproduce the raw word, and anyone chasing a numerical
 * discrepancy in the fallback branch should start here.
 *
 * ## THE DIAGONAL IS REACHED WITH `i * 16` OVER 12-BYTE ROWS
 *
 * The 3x3 is copied to a stack scratch at `$29 + 16` with **12-byte rows**. The diagonal element
 * `m[i][i]` therefore sits at `12*i + 4*i = 16*i`, which the code exploits directly:
 *
 *     sll $2,$15,0x4        ; i * 16 -> straight to m[i][i]
 *
 * while every off-diagonal access uses the explicit `mult` by 12 plus `sll` by 2. Two different
 * addressing schemes for one array, and the `<< 4` shortcut is only correct because the row
 * stride is 12. Rewriting the scratch as `float[3][3]` with natural indexing loses it.
 *
 * ## The permutation table is copied to the stack with unaligned loads
 *
 *     ldl $3,7($7) / ldr $3,0($7) / lw $4,8($7)
 *     sdl $3,7($29) / sdr $3,0($29) / sw $4,8($29)
 *
 * Twelve bytes moved as an unaligned doubleword pair plus a word, from `0x2433a8` to `$29 + 0`.
 * `ldl`/`ldr` rather than `ld` means the source is **not** guaranteed 8-byte aligned. The table is
 * then indexed as `perm[i]` and `perm[j]` to get the two other axes.
 *
 * ## Two `0.5f` uses, and a guarded reciprocal
 *
 * Trace branch: `s = sqrt(trace + 1); out[3] = s * 0.5; s = 0.5 / s`.
 * Fallback branch: `s = sqrt(...); out[i] = s * 0.5;` then **`if (s != 0.0) s = 0.5 / s;`** --
 * the divide is skipped on exact zero via `c.eq.s` + `bc1t`, with `out[i]` stored in the annulled
 * slot. So a zero `s` leaves the three remaining components scaled by the *unreciprocated* value.
 * That is a real behaviour, not a guard against division by zero: nothing clamps the result.
 *
 * The trace branch has no such check -- it divides unconditionally.
 */
void quatFromMatrix3x3Impl_Metropolis(float *outQuat, const float *matrix)
{
    float scratch[9];
    int perm[3];
    float trace = matrix[0] + matrix[5] + matrix[10];
    float s;
    int i;
    int j;
    int k;

    perm[0] = g_quatNextIndex[0];
    perm[1] = g_quatNextIndex[1];
    perm[2] = g_quatNextIndex[2];

    if (0.0f < trace) {
        s = (float)__builtin_sqrtf(trace + 1.0f);
        outQuat[3] = s * 0.5f;
        s = 0.5f / s;
        outQuat[0] = (matrix[9] - matrix[6]) * s;
        outQuat[1] = (matrix[2] - matrix[8]) * s;
        outQuat[2] = (matrix[4] - matrix[1]) * s;
        return;
    }

    /* Pack the 3x3 into 12-byte rows so that m[i][i] lands at 16*i. */
    scratch[0] = matrix[0];  scratch[1] = matrix[1];  scratch[2] = matrix[2];
    scratch[3] = matrix[4];  scratch[4] = matrix[5];  scratch[5] = matrix[6];
    scratch[6] = matrix[8];  scratch[7] = matrix[9];  scratch[8] = matrix[10];

    i = 0;
    if (matrix[0] < matrix[5]) {
        i = 1;
    }
    if (scratch[i * 4] < matrix[10]) {
        i = 2;
    }
    j = perm[i];
    k = perm[j];

    s = (float)__builtin_sqrtf(scratch[i * 4] - (scratch[j * 4] + scratch[k * 4]) + 1.0f);
    outQuat[i] = s * 0.5f;
    if (s != 0.0f) {
        s = 0.5f / s;
    }

    outQuat[3] = (scratch[k * 3 + j] - scratch[j * 3 + k]) * s;
    outQuat[j] = (scratch[j * 3 + i] + scratch[i * 3 + j]) * s;
    outQuat[k] = (scratch[k * 3 + i] + scratch[i * 3 + k]) * s;
}
