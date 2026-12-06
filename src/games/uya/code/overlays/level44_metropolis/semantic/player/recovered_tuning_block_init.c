/* Recovered direct-call player tuning-block initialiser (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

typedef struct Task16QuadWord {
    unsigned long long lo;
    unsigned long long hi;
} Task16QuadWord;

extern void metropolisRecoveredDirectCall_00452718(void *block, const void *scratch);

extern float g_tuningDefault134;   /* 0x2429f8, gp-22344 */

/* metropolisRecoveredDirectCall_00456b30  364 bytes / 91 instructions
 * proposed : playerInitTuningBlock  == metropolisRecoveredDirectCall_00456b30 0x456b30
 * evidence : callers `playerCreateLocalForSlot` and `playerCreateRemoteForSession`; it seeds a
 *            block with fifteen float constants, ten zeroed fields, and two copies of a
 *            caller-supplied quadword.
 * contract : (unsigned char *block, const void *sourceQuad, int word, float a, float b) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : field meanings are not visible; the constants are given as bit patterns because that
 *            is what the assembly holds
 *
 * ## FIFTEEN CONSTANTS ARE MATERIALISED BEFORE THE FIRST STORE
 *
 * `$f0`-`$f11` and `$f14`/`$f15` are all built with `lui`(+`ori`)+`mtc1` **up front**, in a block
 * of forty instructions, before a single `swc1` executes. The register file is used as the
 * constant pool. Only then do the stores run, in an order unrelated to either the load order or
 * the address order.
 *
 * This is the batch-20/25 "stores grouped by value" pattern taken to its limit: rather than
 * grouping stores by shared constant, every constant gets its own live register for the whole
 * function. A reconstruction that writes fifteen `*(float *)(block + N) = C;` statements will
 * rematerialise constants at each store and cannot match.
 *
 *     +0x40 = a          +0x60 = b          +0x48 = 0x3dd67751   +0x4c = 0x3cd67751
 *     +0x50 = 0x3bbea2f2 +0x54 = 0x3afe2e98 +0x5c = 0.5f         +0x68 = 0x3d0efa36
 *     +0x6c = 0x3abea2f2 +0x70 = 0x3f19999a +0x74 = 0x3f2a7efa   +0x78 = 0.85f
 *     +0x7c = 0x3e860a92 +0xb4 = 0x3fc6d3f2 +0xb8 = 0xbfc6d3f2   +0x120 = 30.0f
 *
 * `+0xb4` and `+0xb8` are the **same magnitude with opposite signs**, built as two separate
 * `lui`+`ori` pairs rather than one value and a `neg.s` -- a symmetric limit pair.
 *
 * ## `por` IS USED TO ZERO A QUADWORD -- AN MMI INSTRUCTION
 *
 *     por $2,$0,$0
 *     ...
 *     sq  $2,0($29)
 *
 * Parallel-OR of `$0` with itself gives a 128-bit zero, which then clears the stack scratch in one
 * `sq`. MMI instructions are on the Task 13 hand-written tell list, **but this one is compiler
 * output** -- it is the natural way to produce a zero quadword and there is no other tell in the
 * function. Recorded so the next reader does not mistake a lone `por` for hand-written assembly:
 * `por rd,$0,$0` as a quad-zero idiom is benign.
 *
 * ## TEN FIELDS ARE ZEROED AT THREE DIFFERENT WIDTHS
 *
 * `+0x44`, `+0x64`, `+0x88`, `+0x80`, `+0x12c`, `+0x138`, `+0x8c`, `+0xb0` with `sw`; `+0x86` and
 * `+0x84` with `sh`. The two halfwords sit between word-sized fields, so the block is not a
 * uniform array of floats -- it has packed 16-bit state in the `+0x84`/`+0x86` region.
 *
 * ## THE SOURCE QUADWORD IS LOADED TWICE FOR TWO DESTINATIONS
 *
 *     lq $2,0($17) / sq $2,48($16)      ; +0x30
 *     lq $3,0($17) / sq $3,320($16)     ; +0x140
 *
 * Two `lq`s of the same address into two registers rather than one load and two stores, with the
 * `ld $31` epilogue restore scheduled between them. Both copies land after the call to
 * `0x452718`, so that callee sees the block **before** either copy exists.
 *
 * ## The two float arguments are spilled to the stack as well as stored
 *
 * `a` and `b` go to `block[+0x40]`/`block[+0x60]` *and* to `4($29)`/`8($29)`, and the stack copy
 * is what `0x452718` receives as its second argument. So the callee reads them through the scratch
 * buffer, not from the block.
 */
void playerInitTuningBlock_Metropolis(unsigned char *block, const void *sourceQuad,
                                      int word, float a, float b)
{
    static const Task16QuadWord zeroQuad = { 0, 0 };
    float scratch[4];

    *(Task16QuadWord *)scratch = zeroQuad;          /* por + sq */

    *(unsigned int *)(block + 0x48) = 0x3DD67751u;
    *(unsigned int *)(block + 0x4C) = 0x3CD67751u;
    *(unsigned int *)(block + 0x50) = 0x3BBEA2F2u;
    *(unsigned int *)(block + 0x54) = 0x3AFE2E98u;
    *(float *)(block + 0x5C) = 0.5f;
    *(unsigned int *)(block + 0x68) = 0x3D0EFA36u;
    *(unsigned int *)(block + 0x6C) = 0x3ABEA2F2u;
    *(unsigned int *)(block + 0x70) = 0x3F19999Au;
    *(unsigned int *)(block + 0x74) = 0x3F2A7EFAu;
    *(float *)(block + 0x78) = 0.85f;
    *(unsigned int *)(block + 0x7C) = 0x3E860A92u;
    *(int *)(block + 0xBC) = word;
    *(float *)(block + 0x120) = 30.0f;
    *(unsigned int *)(block + 0xB4) = 0x3FC6D3F2u;
    *(unsigned int *)(block + 0xB8) = 0xBFC6D3F2u;

    *(int *)(block + 0x44) = 0;
    *(int *)(block + 0x64) = 0;
    *(short *)(block + 0x86) = 0;
    *(int *)(block + 0x88) = 0;
    *(short *)(block + 0x84) = 0;
    *(int *)(block + 0x80) = 0;
    *(int *)(block + 0x12C) = 0;
    *(int *)(block + 0x138) = 0;
    *(int *)(block + 0x8C) = 0;
    *(int *)(block + 0xB0) = 0;

    scratch[1] = b;
    scratch[2] = a;
    *(float *)(block + 0x40) = a;
    *(float *)(block + 0x60) = b;

    metropolisRecoveredDirectCall_00452718(block, scratch);

    *(Task16QuadWord *)(block + 0x30) = *(const Task16QuadWord *)sourceQuad;
    *(Task16QuadWord *)(block + 0x140) = *(const Task16QuadWord *)sourceQuad;
    *(float *)(block + 0x134) = g_tuningDefault134;
}
