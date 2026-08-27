/* Recovered direct-call level-load hooks and the HUD-texture heap query (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern unsigned int D_001D7420;             /* retail gp-relative heap high-water mark */

#define HUD_TEXTURE_HEAP_LIMIT 0x001D0000u  /* 1,900,544 bytes */

/* metropolisRecoveredDirectCall_00461778   8 bytes / 2 instructions
 * metropolisRecoveredDirectCall_004cfee8   8 bytes / 2 instructions
 * proposed : levelRuntimePackageInstallHookNoOp  == metropolisRecoveredDirectCall_00461778 0x461778
 *            levelSceneTransitionHookNoOp       == metropolisRecoveredDirectCall_004cfee8 0x4cfee8
 * evidence : the name of the sole caller in each case, and nothing else -- the bodies are empty,
 *            so there is no behaviour to name. These are slot names, not behaviour names.
 * contract : 0x461778 (void *a, void *b) -> void ; 0x4cfee8 (void) -> void
 * confidence: medium -- the emptiness is certain, the naming is by position only
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : if these are ever filled in by a later overlay revision the names become wrong
 *
 * ## TWO MORE `jr $31; nop` BODIES, AND THE ARGUMENTS ARE THE ONLY EVIDENCE
 *
 * Both are `jr $31` + `nop`. They join the eight-plus empty functions already catalogued in
 * Task 13 (`effect109dFunctionMapUpdateNoOp`, `effect1a1bFunctionMapUpdateNoOp`, ...). As there,
 * do **not** collapse them into one symbol: two addresses, two call sites, two functions.
 *
 * The only thing separating them is what the caller marshals:
 *
 *   - `0x461778` is called from `levelLoadInstallRuntimePackage` with **two** real arguments
 *     computed immediately before the `jal` -- `$4 = base + base[+0x24]` and `$5 = base[+0x20]`.
 *     Somebody bothered to compute a relocated pointer and a length for a function that discards
 *     both. That is the signature of a hook whose body was removed, not of a function that never
 *     had one.
 *   - `0x4cfee8` is called from `levelPrepareSceneTransition` with a bare `nop` in the delay slot
 *     and no argument setup at all, sandwiched between two other calls.
 *
 * Recording the argument marshalling is the whole value here: it is the only surviving evidence
 * of what the removed body used to receive.
 */
void levelRuntimePackageInstallHookNoOp_Metropolis(void *relocatedBase, void *length)
{
}

void levelSceneTransitionHookNoOp_Metropolis(void)
{
}

/* metropolisRecoveredDirectCall_0045d030  44 bytes / 11 instructions
 * proposed : hudTextureHeapWordsRemaining  == metropolisRecoveredDirectCall_0045d030 0x45d030
 * evidence : sole caller is `levelLoadCopyHudTexturePayloads`, called with no arguments right
 *            after `hudTextureApplyGroupBase` and `levelLoadReleaseHudTextureGroup`; it returns
 *            free space below a fixed ceiling.
 * contract : (void) -> unsigned int   (count of 32-bit words, not bytes)
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `D_001D7420` is read as a byte high-water mark because the arithmetic only works that
 *            way; the final-link shelf gate disproved the earlier rebased `0x242cb0` alias
 *
 * ## IT RETURNS WORDS, NOT BYTES -- THE `>> 2` IS EASY TO MISS
 *
 *     used = D_001D7420;
 *     if (used > 0x1cffff) return 0;
 *     return (0x1d0000 - used) >> 2;
 *
 * The shift is the last arithmetic instruction before the return and its result is moved into
 * `$2` in the `jr` delay slot, so it reads at a glance like a byte count. A caller that treats
 * the result as bytes over-copies by 4x. The ceiling is `0x1d0000` = 1,900,544 bytes.
 *
 * ## The saturating zero comes from a delay slot
 *
 *     sltu  $2,$2,$3          ; 0x1cffff < used  (UNSIGNED)
 *     bnez  $2,0x45d054
 *       daddu $4,$0,$0        ; delay slot: result = 0
 *
 * `$4` is zeroed unconditionally and then overwritten on the fall-through, so the "return 0"
 * path costs nothing. Note the comparison is `sltu` against `0x1cffff` rather than `sltiu`
 * against `0x1d0000` -- the constant had to be built with `lui`+`ori` because it does not fit an
 * immediate, and the off-by-one bound is a consequence of that, not a deliberate margin. The
 * boundary case `used == 0x1d0000` returns 0 through the *second* path, computing `0 >> 2`.
 *
 * ## The return value is produced in the `jr` delay slot
 *
 *     jr $31
 *       daddu $2,$4,$0
 *
 * Both paths converge on `$4` and the move to `$2` happens after the return is issued. A
 * reconstruction that assigns to the return register earlier schedules differently.
 */
unsigned int hudTextureHeapWordsRemaining_Metropolis(void)
{
    unsigned int used = D_001D7420;

    if (used > HUD_TEXTURE_HEAP_LIMIT - 1) {
        return 0;
    }
    return (HUD_TEXTURE_HEAP_LIMIT - used) >> 2;
}
