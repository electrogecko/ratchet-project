/* Recovered GUI blend-weight computation, RGBA lerp, target-anim swap and the
 * progress-bar initialiser (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

extern unsigned char g_guiAssertFile2[];    /* 0x245290 */
extern unsigned char g_guiAssertBlendMsg[]; /* 0x2452a8 */

extern void assertFail(const void *file, int line, const void *message);   /* 0x118e98 */
extern unsigned int vaColorLerpFunc_Metropolis(unsigned int a, unsigned int b,
                                               float t);                   /* 0x453028 */
extern void guiArenaFreeBlock_Metropolis(void *arena, void *block);        /* 0x4c66e8 */
extern void guiAnimBehaviorCtor_Metropolis(void *o, int word1c, void *arena);

/* guiComputeBehaviorBlendWeights_Metropolis  0x4c5028  116 bytes / 29 instructions
 * name     : TSV name retained.
 * contract : (float t, float *out) -> void      (writes out[0..3])
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * ## THE NULL ASSERT DOES NOT PREVENT THE NULL DEREFERENCE
 *
 *     bnez $16,ok
 *     mov.s $f20,$f12          ; delay slot
 *     ... jal 0x118e98 with line 61 ...
 *   ok: ... swc1 $f20,0($16)
 *
 * Execution falls out of the assert straight into four stores through the pointer it
 * just complained about. Same shape as `guiInitLinearFreeListArena`'s size assert --
 * whatever `0x118e98` does, this code assumes it returns.
 *
 * ## THE FOUR WEIGHTS ARE `t`, `t/2`, `1-t`, `(1-t)/2`, STORED OUT OF ORDER
 *
 *     swc1 $f20,0($16)         ; out[0] = t
 *     swc1 $f0,8($16)          ; out[2] = 1 - t
 *     swc1 $f2,4($16)          ; out[1] = t * 0.5
 *     swc1 $f1,12($16)         ; out[3] = (1 - t) * 0.5
 *
 * Index order 0, 2, 1, 3 -- the same shuffle as `guiAnimBehaviorDtor`'s frees and
 * `guiAnimBehaviorCtor`'s allocations. It recurs often enough in this cluster to be
 * worth expecting; it is a scheduling artefact, not a structural one.
 *
 * The halving uses `mul.s` by `0x3f000000` (`0.5f`), not a `div.s`, and both `1.0f`
 * and `0.5f` are built with `lui` alone -- no `ori` half.
 *
 * `$f20` is callee-saved and holds `t` across the assert call; it is spilled to the
 * frame and restored **before** the last two stores, which read `$f0`/`$f1`/`$f2`.
 */
void guiComputeBehaviorBlendWeights_Metropolis(float t, float *out)
{
    float inv;

    if (out == 0) {
        assertFail(g_guiAssertFile2, 61, g_guiAssertBlendMsg);  /* falls through */
    }
    inv = 1.0f - t;
    out[0] = t;
    out[2] = inv;
    out[1] = t * 0.5f;
    out[3] = inv * 0.5f;
}

/* guiLerpRgbaVector_Metropolis  0x4c5308  144 bytes / 36 instructions
 * name     : TSV name retained.
 * contract : (float t, unsigned int *out, unsigned int *a, unsigned int *b) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * Four calls to `vaColorLerpFunc(a[i], b[i], t)`, results stored to `out[i]`. The
 * "vector" is four packed colour words, not four floats -- the components arrive in
 * `$4`/`$5` and only `t` is a float.
 *
 * ## `t` IS RE-INSTALLED IN `$f12` BEFORE EVERY CALL FROM A CALLEE-SAVED COPY
 *
 *     mov.s $f20,$f12          ; once, on entry
 *     ... jal ... ; mov.s $f12,$f20 ; jal ... ; mov.s $f12,$f20 ...
 *
 * Three `mov.s $f12,$f20` between the four calls (the first uses the incoming
 * register directly), plus the `swc1 $f20,32($29)` spill and its reload. That is the
 * float-argument ABI made visible: `$f12` is caller-saved, so a float argument reused
 * across calls costs a callee-saved register and a frame slot.
 *
 * ## THE THREE POINTERS ARE SHUFFLED INTO CALLEE-SAVED REGISTERS IN A DIFFERENT ORDER
 *
 *     daddu $16,$6,$0          ; a
 *     daddu $17,$7,$0          ; b
 *     daddu $18,$5,$0          ; out
 *
 * `out` -- the second argument -- lands in the *third* saved register, interleaved
 * with the `sd` spills. Reading `$16` as "the first pointer argument" is wrong.
 *
 * Each iteration's second operand load sits in the `jal` delay slot; the first is
 * issued above it. Four copies, written out.
 */
void guiLerpRgbaVector_Metropolis(float t, unsigned int *out, unsigned int *a,
                                  unsigned int *b)
{
    out[0] = vaColorLerpFunc_Metropolis(a[0], b[0], t);
    out[1] = vaColorLerpFunc_Metropolis(a[1], b[1], t);
    out[2] = vaColorLerpFunc_Metropolis(a[2], b[2], t);
    out[3] = vaColorLerpFunc_Metropolis(a[3], b[3], t);
}

/* guiBehaviorSetTargetAnim_Metropolis  0x4c5610  100 bytes / 25 instructions
 * name     : TSV name retained.
 * contract : (void *behaviour, void *anim) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none -- the guard byte's sense is confirmed against
 *            `guiAnimBehaviorDtor`, which reads the same byte.
 *
 * ## IT RETURNS THE OLD ANIM TO THE ARENA AND THEN MARKS THE SLOT NOT-OURS
 *
 *     lw    $5,4($16)          ; the CURRENT anim -- loaded before anything else
 *     beql  $17,$5,return      ; same anim: nothing to do
 *     ...
 *     lw    $4,32($16)         ; the arena
 *     jal   0x4c66e8           ; guiArenaFreeBlock(arena, old anim)
 *     ...
 *     addiu $2,$0,1
 *     sb    $2,21($16)         ; guard byte +0x15 = 1
 *     sw    $17,4($16)
 *
 * `$5` still holds the old pointer at the `jal`, twelve instructions after it was
 * loaded -- the free's second argument was fetched before the early-out was even
 * tested. Reloading it inside the `if` is semantically identical and does not match.
 *
 * Setting `+0x15` to **1** after the free is consistent with `guiAnimBehaviorDtor`,
 * where a **nonzero** guard means "do not free `+0x04`". The slot has already been
 * returned once; the destructor must not return it again. The two functions agree,
 * which is the cross-check that the guard sense is right.
 *
 * ## THREE EXITS, AND THE STORE IS DUPLICATED ON ALL THREE
 *
 *     beqzl $4,L660 / sw $17,4($16)      ; no arena
 *     bnezl $2,L660 / sw $17,4($16)      ; already not-ours
 *     ...            sw $17,4($16)       ; after the free
 *
 * Two of the three copies live in branch-likely delay slots and are annulled on
 * fall-through, so exactly one executes. A single store after the `if` chain reads the
 * same and emits one instruction instead of three.
 *
 * The early-out `beql $17,$5` carries the `$16` restore in its delay slot -- the
 * epilogue begins inside the test.
 */
void guiBehaviorSetTargetAnim_Metropolis(void *behaviour, void *anim)
{
    char *b = (char *)behaviour;
    void *current = *(void **)(b + 4);
    void *arena;

    if (anim == current) {
        return;
    }
    arena = *(void **)(b + 0x20);
    if (arena == 0) {
        *(void **)(b + 4) = anim;
        return;
    }
    if (b[0x15] != 0) {
        *(void **)(b + 4) = anim;
        return;
    }
    guiArenaFreeBlock_Metropolis(arena, current);
    b[0x15] = 1;
    *(void **)(b + 4) = anim;
}

/* guiProgressBarBehaviorInit_Metropolis  0x4c5bd8  92 bytes / 23 instructions
 * name     : TSV name retained.
 * contract : (void *behaviour, int word30, int byte28, int ctorWord1c, void *arena)
 *            -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two stored fields are named by offset; nothing in this batch reads
 *            them. `0x80000000` at `+0x38` is transcribed, not interpreted.
 *
 * ## THE LAST TWO ARGUMENTS ARE SHIFTED DOWN TWO REGISTERS FOR THE BASE CALL
 *
 *     daddu $5,$7,$0
 *     jal   0x4c5728           ; guiAnimBehaviorCtor(behaviour, $7, $8)
 *     daddu $6,$8,$0           ; delay slot
 *
 * so this function's fourth and fifth integer arguments become the base
 * constructor's second and third. `$8` is the fifth argument register on the EE, past
 * where Ghidra stops counting -- the export shows three parameters here, not five.
 *
 * The first three are parked in `$16`/`$17`/`$18` before the call and stored after it,
 * which is what makes the shuffle safe.
 *
 * ## FOUR STORES, FOUR WIDTHS, OUT OF ADDRESS ORDER
 *
 *     sw $17,48($16)           ; +0x30, word
 *     sb $18,40($16)           ; +0x28, BYTE -- truncates the third argument
 *     sw $2,56($16)            ; +0x38 = 0x80000000
 *     sw $3,52($16)            ; +0x34 = 100
 *
 * `+0x38` before `+0x34`. The `sb` means the third argument is stored truncated: 256
 * writes zero. `0x80000000` is built by `lui` alone.
 */
void guiProgressBarBehaviorInit_Metropolis(void *behaviour, int word30, int byte28,
                                           int ctorWord1c, void *arena)
{
    char *b = (char *)behaviour;

    guiAnimBehaviorCtor_Metropolis(behaviour, ctorWord1c, arena);
    *(int *)(b + 0x30) = word30;
    *(unsigned char *)(b + 0x28) = (unsigned char)byte28;
    *(unsigned int *)(b + 0x38) = 0x80000000u;
    *(int *)(b + 0x34) = 100;
}
