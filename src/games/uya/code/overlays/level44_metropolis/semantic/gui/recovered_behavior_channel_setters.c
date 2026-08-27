/* Recovered GUI behaviour channel setters and the two one-line base constructors
 * (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

/* The object these setters take is NOT the object the constructors take. See
 * "TWO DIFFERENT OBJECTS, AND +0 PROVES IT" below before treating any of this as
 * one struct. */
#define CH_POSITION   0x00   /* -> float[4] */
#define CH_SCALE      0x04   /* -> float[4] */
#define CH_COLOR      0x0c   /* -> uint32[4] */
#define CH_VISIBLE    0x10   /* -> float    */

extern unsigned char guiBehaviorHeaderVtable_Metropolis[]; /* 0x245358 */
extern unsigned char guiAnimBehaviorVtable_Metropolis[];   /* 0x245408 */

/* guiBehaviorHeaderInit_Metropolis  0x4c5250  20 bytes / 5 instructions
 * name     : TSV name retained.
 * contract : (void *header) -> void *      <- returns its argument
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none. Five instructions, all read.
 *
 * ## IT RETURNS `this`, AND THE RETURN IS SET BEFORE ANYTHING ELSE
 *
 *     daddu $2,$4,$0        <- the return value, first instruction
 *     lui   $3,0x24
 *     addiu $3,$3,21336
 *     jr    $31
 *     sw    $3,0($2)        <- delay slot; executes
 *
 * A C++ constructor lowered to C: install a vtable, return `this`. Ghidra types
 * this family `void`; `$2` is written unconditionally, so the return is real.
 *
 * The constant is `0x240000 + 21336 = 0x245358`, built `lui`/`addiu` -- note
 * `addiu` sign-extends, and 21336 (0x5358) has its top bit clear, so no `+0x10000`
 * correction applies here. Check that again for any constant above 0x7fff.
 *
 * Its two call sites are both in `guiPlayerHudBundleCtor` (0x4c8a20, 0x4c8a34), on
 * two different stack-held sub-objects. That function also stores a *third* vtable
 * inline -- `0x240000 + 21240 = 0x245328` at `+2840($16)` -- rather than calling a
 * helper, so this initialiser is not the only way a header gets built.
 */
void *guiBehaviorHeaderInit_Metropolis(void *header)
{
    *(void **)header = guiBehaviorHeaderVtable_Metropolis;
    return header;
}

/* guiBehaviorSetPositionVector_Metropolis  0x4c55c0  36 bytes / 9 instructions
 * name     : TSV name retained.
 * contract : (void *behaviour, float x, float y, float z, float w) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the four lanes are named x/y/z/w by position, not by a reader. 34 of
 *            the 41 call sites pass the same register into `$f14` and `$f15`.
 *
 * ## FOUR FLOAT ARGUMENTS, AND THE GHIDRA EXPORT WILL NOT SHOW THEM
 *
 * `$f12`-`$f15`, assigned independently of `$4`. The hand-off names this exact
 * family as the case that made a uniform ABI look inconsistent: Ghidra attributes
 * `$f12` to the first *declared* parameter and drops the rest. Read the
 * `mov.s`/`lwc1` marshalling before the `jal`, every time. Worked example at
 * `guiTextBracketWidgetRender` 0x4c7dc8:
 *
 *     mov.s $f14,$f20        ; $f20 was zeroed with `mtc1 $0,$f20`
 *     mov.s $f15,$f20
 *     jal   0x4c55c0
 *     daddu $22,$0,$0        ; delay slot, unrelated
 *
 * ## THE CHANNEL POINTER IS RELOADED BEFORE EVERY SINGLE STORE
 *
 *     lw   $2,0($4) / swc1 $f12,0($2)
 *     lw   $3,0($4) / swc1 $f13,4($3)
 *     lw   $2,0($4) / swc1 $f14,8($2)
 *     lw   $3,0($4) / swc1 $f15,12($3)
 *
 * Four loads of the same word, alternating `$2`/`$3`. The compiler cannot prove the
 * float stores do not alias `behaviour[0]`, so it reloads. Hoisting the load into a
 * local emits one `lw` instead of four and cannot match. Preserve the reload.
 */
void guiBehaviorSetPositionVector_Metropolis(void *behaviour, float x, float y,
                                             float z, float w)
{
    *(float *)(*(char **)((char *)behaviour + CH_POSITION) + 0) = x;
    *(float *)(*(char **)((char *)behaviour + CH_POSITION) + 4) = y;
    *(float *)(*(char **)((char *)behaviour + CH_POSITION) + 8) = z;
    *(float *)(*(char **)((char *)behaviour + CH_POSITION) + 12) = w;
}

/* guiBehaviorSetVisibleFloat_Metropolis  0x4c55f0  32 bytes / 8 instructions
 * name     : TSV name retained.
 * contract : (void *behaviour, int visible) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * ## THE POINTER LOAD IS IN THE BRANCH DELAY SLOT, SO BOTH ARMS USE IT
 *
 *     beqz $5,L
 *     lw   $2,16($4)         <- ordinary beqz: the delay slot always executes
 *     ...
 *   L: jr $31
 *     sw   $0,0($2)
 *
 * Both arms store through `$2`, which is only loaded once, in the delay slot of the
 * branch that chooses between them. Written as two independent `if` bodies each
 * doing its own load, this emits two `lw`s.
 *
 * ## THE ZERO IS AN INTEGER STORE, THE ONE IS A FLOAT STORE
 *
 *     visible : lui $1,0x3f80 / mtc1 $1,$f0 / swc1 $f0,0($2)
 *     hidden  : sw $0,0($2)
 *
 * Same 32 bits either way -- `0.0f` is all-zero -- but different instructions.
 * Writing `= visible ? 1.0f : 0.0f` in a form that materialises both constants in
 * the FPU will emit `swc1` on both arms. The zero arm must go through `$0`.
 */
void guiBehaviorSetVisibleFloat_Metropolis(void *behaviour, int visible)
{
    float *slot = *(float **)((char *)behaviour + CH_VISIBLE);

    if (visible) {
        *slot = 1.0f;
    } else {
        *(unsigned int *)slot = 0u;   /* `sw $0`, not `swc1` */
    }
}

/* guiBehaviorSetScaleVector_Metropolis  0x4c56e8  36 bytes / 9 instructions
 * name     : TSV name retained.
 * contract : (void *behaviour, float x, float y, float z, float w) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : same lane-naming caveat as the position setter.
 *
 * ## IDENTICAL TO THE POSITION SETTER EXCEPT FOR ONE IMMEDIATE
 *
 * | | position 0x4c55c0 | scale 0x4c56e8 |
 * |---|---|---|
 * | channel pointer | `lw $2,0($4)` | `lw $2,4($4)` |
 * | everything else | identical | identical |
 *
 * Nine instructions each, same registers, same alternation, same four reloads.
 * Retail duplicated the body rather than parameterising the offset; both are
 * written out here rather than folded into a shared helper, per the house rule.
 * Two near-identical widget emitters (`0x450b28`) already cost this project a
 * wrong reading when they were assumed equivalent.
 */
void guiBehaviorSetScaleVector_Metropolis(void *behaviour, float x, float y,
                                          float z, float w)
{
    *(float *)(*(char **)((char *)behaviour + CH_SCALE) + 0) = x;
    *(float *)(*(char **)((char *)behaviour + CH_SCALE) + 4) = y;
    *(float *)(*(char **)((char *)behaviour + CH_SCALE) + 8) = z;
    *(float *)(*(char **)((char *)behaviour + CH_SCALE) + 12) = w;
}

/* guiAnimBehaviorBaseCtor_Metropolis  0x4c5710  20 bytes / 5 instructions
 * name     : TSV name retained.
 * contract : (void *object) -> void *      <- returns its argument
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * The same shape as `guiBehaviorHeaderInit`, with a different vtable at a different
 * offset: `0x245408` at `+36` rather than `0x245358` at `+0`. It does **not** call
 * the header initialiser -- the two vtables are installed by unrelated one-line
 * functions, and a sub-object at `+0x24` is the only structural reading consistent
 * with that.
 *
 * All four call sites are the first `jal` of another constructor, with
 * `daddu $16,$4,$0` in the delay slot preserving `this` across it -- the C++ base
 * constructor call, lowered.
 */
void *guiAnimBehaviorBaseCtor_Metropolis(void *object)
{
    *(void **)((char *)object + 36) = guiAnimBehaviorVtable_Metropolis;
    return object;
}

/* guiProgressBarBehaviorSetStartVector_Metropolis  0x4c5c68  20 bytes / 5 instructions
 * name     : TSV name retained. The name is WRONG -- see below. Recorded, not
 *            renamed, per the house precedent for mislabelled TSV symbols
 *            (`vecLengthFromPoints`, `vaGetMissionDef`); the TSV and the label
 *            script are a separate pass.
 * contract : (void *behaviour, unsigned int colorA, unsigned int colorB) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : "colour" is read off the constants at the call sites, not off a
 *            consumer. `guiProgressBarBehaviorRender` (0x4c5d18) is still open and
 *            will settle it -- and will also settle which of the two pairs is fill
 *            and which is background.
 *
 * ## THE ARGUMENTS ARE PACKED COLOUR WORDS, NOT VECTOR COMPONENTS
 *
 * They arrive in `$5`/`$6` -- integer registers -- and are stored with `sw`, with no
 * conversion anywhere. `guiMemoryMapBindHudResources` builds them literally:
 *
 *     lui $5,0x706e / ori $5,$5,0xc8ff     ; 0x706ec8ff  -> this function
 *     lui $6,0x706e / ori $6,$6,0xc8ff
 *     lui $5,0x8080 / ori $5,$5,0x8080     ; 0x80808080  -> the End setter
 *     lui $6,0x8080 / ori $6,$6,0x8080
 *
 * `0x80808080` is the neutral-grey idiom and `0x706ec8ff` ends in a full `0xff`
 * lane. Nothing here is a float, and nothing here is a 3- or 4-component vector: the
 * function writes exactly two words. Both constants have their top bit clear, so
 * `lui`/`ori` is correct materialisation -- do not "fix" these to `dli`.
 *
 * The other call site (`guiPlayerHudBundleUpdateMissionDef`, 0x4ca700) passes two
 * adjacent stack words, `16($29)` and `20($29)`, which is consistent but proves
 * nothing about type on its own.
 *
 * ## THE POINTER IS RELOADED BETWEEN THE TWO STORES
 *
 *     lw $2,12($4) / sw $5,0($2)
 *     lw $3,12($4) / sw $6,4($3)
 *
 * Same reload-per-store shape as the vector setters.
 */
void guiProgressBarBehaviorSetStartVector_Metropolis(void *behaviour,
                                                     unsigned int colorA,
                                                     unsigned int colorB)
{
    *(unsigned int *)(*(char **)((char *)behaviour + CH_COLOR) + 0) = colorA;
    *(unsigned int *)(*(char **)((char *)behaviour + CH_COLOR) + 4) = colorB;
}

/* guiProgressBarBehaviorSetEndVector_Metropolis  0x4c5c80  20 bytes / 5 instructions
 * name     : TSV name retained; the same "Vector" mislabel applies.
 * contract : (void *behaviour, unsigned int colorA, unsigned int colorB) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : as above.
 *
 * Identical to the Start setter except that the two stores land at `+8` and `+12`
 * of the same block instead of `+0` and `+4`. So the channel at `behaviour+12`
 * points at **four** packed colour words, written as two pairs by two functions --
 * one 16-byte cell, the same size as the position and scale cells.
 */
void guiProgressBarBehaviorSetEndVector_Metropolis(void *behaviour,
                                                   unsigned int colorA,
                                                   unsigned int colorB)
{
    *(unsigned int *)(*(char **)((char *)behaviour + CH_COLOR) + 8) = colorA;
    *(unsigned int *)(*(char **)((char *)behaviour + CH_COLOR) + 12) = colorB;
}

/* ## TWO DIFFERENT OBJECTS, AND +0 PROVES IT
 *
 * `guiBehaviorHeaderInit` writes a **vtable pointer** at `+0`. The four setters read
 * `+0` as a **channel pointer** and store floats through it. Both readings are from
 * the objdump, so they cannot be the same type.
 *
 * The call sites settle it rather than leaving it as a guess.
 * `guiTextBracketWidgetRender` computes the setter argument as
 *
 *     addiu $16,$18,16        ; widget + 0x10
 *     daddu $4,$16,$0
 *
 * so the setters operate on a sub-object embedded at `widget + 0x10`, while the
 * header initialiser is called on stack-held sub-objects inside
 * `guiPlayerHudBundleCtor`. Do not merge them into one offset map.
 *
 * ## WHAT THE SETTER OBJECT LOOKS LIKE SO FAR
 *
 * Four of its first five words are pointers to 16-byte value cells, one per
 * animatable channel:
 *
 * | offset | points at | written by |
 * |---|---|---|
 * | `+0x00` | `float[4]` | `guiBehaviorSetPositionVector` |
 * | `+0x04` | `float[4]` | `guiBehaviorSetScaleVector` |
 * | `+0x08` | *(not seen yet)* | -- |
 * | `+0x0c` | `uint32[4]` | the two progress-bar colour setters |
 * | `+0x10` | `float` (first word only) | `guiBehaviorSetVisibleFloat` |
 *
 * `+0x08` is inference from the gap, not a reading -- it is listed so the next
 * function that touches it is recognised, not so the layout can be assumed.
 */
