/* Recovered GUI behaviour constructors, destructors and the arena free-list push
 * (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

/* Vtable constants, all built `lui 0x24` + `addiu`. Every one has bit 15 clear in the
 * low half, so no `+0x10000` correction applies -- check that again for any future
 * member of this family whose displacement exceeds 0x7fff. */
#define VT_HEADER_BASE   0x245358   /* +0x00 */
#define VT_HEADER_E0     0x2452e0   /* +0x00, via $gp-11872 */
#define VT_HEADER_F8     0x2452f8   /* +0x00, via $gp-11848 */
#define VT_BEHAVIOR_04   0x245370   /* +0x04 */
#define VT_ANIM_BASE     0x245408   /* +0x24 */
#define VT_PROGRESS_BAR  0x2453a8   /* +0x24 */
#define VT_HUD_TEXT      0x2453c0   /* +0x24 */
#define VT_HUD_ICON      0x2453d8   /* +0x24 */
#define VT_ANIM_IMAGE    0x2453f0   /* +0x24 */

#define A_COUNT      0x10   /* arena: live block count */
#define A_FREE_LIST  0x14   /* arena: free-list head */
#define B_ARENA      0x20   /* behaviour: owning arena, 0 when it has none */
#define B_OWNED      0x14   /* behaviour: four guard bytes at +0x14..+0x17 */

extern void cppOperatorDeleteNoop_Metropolis(void *p);            /* 0x4dfb40 */
extern void *guiAnimBehaviorBaseCtor_Metropolis(void *o);         /* 0x4c5710 */
extern void guiArenaFreeBlock_Metropolis(void *arena, void *block);
extern void *guiBehaviorHeaderDestroy_Metropolis(void *o, int flags);
extern void *guiAnimBehaviorDtor_Metropolis(void *o, int flags);
extern void *guiAnimImageBehaviorCtor_Metropolis(void *o);        /* 0x4c5908 */

/* guiArenaFreeBlock_Metropolis  0x4c66e8  28 bytes / 7 instructions
 * name     : TSV name retained.
 * contract : (void *arena, void *block) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * A free-list push, in seven instructions and no branches:
 *
 *     block->next = arena->free;  arena->free = block;  arena->count--;
 *
 * The count decrement is split around the store: `lw $2,16($4)` is issued *after* the
 * head is updated, and the `sw` lands in the `jr` delay slot. No null check on either
 * argument, and no check that `block` came from this arena.
 */
void guiArenaFreeBlock_Metropolis(void *arena, void *block)
{
    *(void **)block = *(void **)((char *)arena + A_FREE_LIST);
    *(void **)((char *)arena + A_FREE_LIST) = block;
    *(int *)((char *)arena + A_COUNT) = *(int *)((char *)arena + A_COUNT) - 1;
}

/* guiBehaviorHeaderDestroy_Metropolis  0x4c5268  48 bytes / 12 instructions
 * name     : TSV name retained.
 * contract : (void *object, int flags) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * The canonical shape for every destructor in this file:
 *
 *     lui $2,0x24 / addiu $2,$2,21336
 *     andi $5,$5,0x1
 *     beqz $5,skip
 *     sw   $2,0($4)            <- delay slot: the vtable store ALWAYS happens
 *     jal  0x4dfb40            <- `$4` is untouched, so `this` is the argument
 *
 * `flags & 1` is the deleting-destructor bit of the old GNU C++ ABI. `operator delete`
 * here is `cppOperatorDeleteNoop` (0x4dfb40, eight bytes, `jr $31` + `nop`) -- so the
 * delete arm is a call to nothing. Preserve the call.
 */
void *guiBehaviorHeaderDestroy_Metropolis(void *object, int flags)
{
    *(unsigned int *)object = VT_HEADER_BASE;
    if (flags & 1) {
        cppOperatorDeleteNoop_Metropolis(object);
    }
    return object;
}

/* guiBehaviorHeaderDestroyTypeE0_Metropolis  0x4c5528  32 bytes / 8 instructions
 * guiBehaviorHeaderDestroyTypeF8_Metropolis  0x4c5508  32 bytes / 8 instructions
 * name     : TSV names retained. The `E0`/`F8` suffixes are the low byte of the
 *            vtable each installs (`0x2452e0`, `0x2452f8`) -- an address-derived
 *            name, not a semantic one, and nothing here improves on it.
 * contract : (void *object, int flags) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * ## THE VTABLE THEY INSTALL IS OVERWRITTEN BY THE VERY NEXT INSTRUCTION EXECUTED
 *
 *     addiu $2,$28,-11872
 *     jal   0x4c5268
 *     sw    $2,0($4)           ; delay slot: object->vtbl = 0x2452e0
 *   ... and 0x4c5268's first store is `sw $2,0($4)` = 0x245358
 *
 * This is textbook C++ destructor codegen: a derived destructor re-points the vtable
 * so that any virtual call made *during* destruction resolves to the derived class,
 * then delegates to the base, which re-points it again. Here there are no virtual
 * calls in between, so the store is observably dead -- and it still has to be emitted.
 *
 * Note also that these two build their constant `$gp`-relative (`addiu $2,$28,...`)
 * while every other vtable in this file is built `lui 0x24` + `addiu`. Same section,
 * two addressing modes, chosen per function.
 *
 * `$5` is passed through untouched, so the deleting bit reaches the base destructor.
 */
void *guiBehaviorHeaderDestroyTypeE0_Metropolis(void *object, int flags)
{
    *(unsigned int *)object = VT_HEADER_E0;      /* clobbered by the callee */
    return guiBehaviorHeaderDestroy_Metropolis(object, flags);
}

void *guiBehaviorHeaderDestroyTypeF8_Metropolis(void *object, int flags)
{
    *(unsigned int *)object = VT_HEADER_F8;      /* clobbered by the callee */
    return guiBehaviorHeaderDestroy_Metropolis(object, flags);
}

/* guiBehaviorDestroy_Metropolis  0x4c4ff8  48 bytes / 12 instructions
 * name     : TSV name retained.
 * contract : (void *object, int flags) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * Identical to `guiBehaviorHeaderDestroy` except that the vtable goes to **`+0x04`**
 * rather than `+0x00`, and the constant is `0x245370`. Same twelve instructions, same
 * registers, same delay-slot placement. A second vtable slot at `+0x04` is the tell
 * for multiple inheritance -- and it is a different object from the one at `+0x24`
 * that the anim family uses.
 */
void *guiBehaviorDestroy_Metropolis(void *object, int flags)
{
    *(unsigned int *)((char *)object + 4) = VT_BEHAVIOR_04;
    if (flags & 1) {
        cppOperatorDeleteNoop_Metropolis(object);
    }
    return object;
}

/* guiAnimBehaviorDtor_Metropolis  0x4c5858  176 bytes / 44 instructions
 * name     : TSV name retained.
 * contract : (void *object, int flags) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the four guard bytes are read as "this pointer is borrowed"; that is the
 *            only reading consistent with a nonzero byte *skipping* the free, but no
 *            writer of those bytes is in this batch.
 *
 * ## FOUR OPTIONAL FREES, AND A NONZERO GUARD MEANS *DON'T*
 *
 *     lbu   $2,20($16)
 *     bnezl $2,skip            ; nonzero -> skip the free
 *     lbu   $2,22($16)         ; annulled unless taken
 *     jal   0x4c66e8
 *     lw    $5,0($16)
 *
 * The mapping is regular -- `byte[0x14 + i]` guards the pointer at `+4*i` -- but the
 * **processing order is 0, 2, 1, 3**, not 0, 1, 2, 3:
 *
 *   | guard | pointer |
 *   |---|---|
 *   | `+0x14` | `+0x00` |
 *   | `+0x16` | `+0x08` |
 *   | `+0x15` | `+0x04` |
 *   | `+0x17` | `+0x0c` |
 *
 * Writing them in index order is semantically identical and reorders four calls.
 *
 * ## EACH BRANCH-LIKELY PRELOADS THE *NEXT* GUARD, AND THE FALL-THROUGH RELOADS IT
 *
 * The `bnezl` delay slot loads the next guard byte when taken; the free arm ends by
 * loading the same byte again. So every guard except the first is loaded from two
 * different instructions depending on the path taken. Four `lbu`s in the source for
 * three guards.
 *
 * ## THE ARENA IS RELOADED FOR EVERY FREE EXCEPT THE FIRST
 *
 * `lw $4,32($16)` before frees two, three and four; the first reuses the register
 * loaded for the null test at 0x4c5878. An object with no arena (`+0x20 == 0`) skips
 * all four frees and falls straight to the delete test.
 *
 * ## THE DELETE TEST IS REACHED BY TWO PATHS THAT EACH COMPUTE IT
 *
 *     bnez  $2,0x4c58e4        ; from the last guard
 *     andi  $2,$17,0x1         ; delay slot
 *   0x4c58e0: andi $2,$17,0x1  ; the no-arena path recomputes it
 *
 * Two copies of the same `andi`, one per path, and the `beqzl` that follows carries
 * the `$16` restore in its delay slot -- duplicated again on the other arm.
 */
void *guiAnimBehaviorDtor_Metropolis(void *object, int flags)
{
    char *o = (char *)object;
    void *arena = *(void **)(o + B_ARENA);

    *(unsigned int *)(o + 0x24) = VT_ANIM_BASE;

    if (arena != 0) {
        if (o[B_OWNED + 0] == 0) {
            guiArenaFreeBlock_Metropolis(arena, *(void **)(o + 0x00));
        }
        if (o[B_OWNED + 2] == 0) {
            guiArenaFreeBlock_Metropolis(*(void **)(o + B_ARENA), *(void **)(o + 0x08));
        }
        if (o[B_OWNED + 1] == 0) {
            guiArenaFreeBlock_Metropolis(*(void **)(o + B_ARENA), *(void **)(o + 0x04));
        }
        if (o[B_OWNED + 3] == 0) {
            guiArenaFreeBlock_Metropolis(*(void **)(o + B_ARENA), *(void **)(o + 0x0c));
        }
    }
    if (flags & 1) {
        cppOperatorDeleteNoop_Metropolis(object);
    }
    return object;
}

/* guiHudTextBehaviorDtor_Metropolis  0x4c61f8  36 bytes / 9 instructions
 * name     : TSV name retained.
 * contract : (void *object, int flags) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * The same install-then-delegate shape as the two `Type` destructors, one level down:
 * it writes `0x2453c0` to `+0x24` and calls `guiAnimBehaviorDtor`, whose first store
 * puts `0x245408` there instead. Dead store, emitted anyway.
 */
void *guiHudTextBehaviorDtor_Metropolis(void *object, int flags)
{
    *(unsigned int *)((char *)object + 0x24) = VT_HUD_TEXT;   /* clobbered by the callee */
    return guiAnimBehaviorDtor_Metropolis(object, flags);
}

/* The four leaf constructors  0x4c5908 / 0x4c5ba0 / 0x4c5ee0 / 0x4c6158
 * name     : TSV names retained.
 * contract : (void *object) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * Thirteen instructions each, byte-identical except for one `addiu` immediate:
 *
 *   | function | vtable at `+0x24` |
 *   |---|---|
 *   | `guiAnimImageBehaviorCtor` 0x4c5908 | `0x2453f0` |
 *   | `guiProgressBarBehaviorCtor` 0x4c5ba0 | `0x2453a8` |
 *   | `guiHudIconBehaviorCtor` 0x4c5ee0 | `0x2453d8` |
 *   | `guiHudTextBehaviorCtor` 0x4c6158 | `0x2453c0` |
 *
 * Each calls `guiAnimBehaviorBaseCtor` first, with `daddu $16,$4,$0` in the `jal`
 * delay slot preserving `this` across the call, then overwrites the vtable the base
 * just installed and returns `this` via `daddu $2,$16,$0`.
 *
 * `guiHudTextBehaviorCtor`'s constant is the same `0x2453c0` that
 * `guiHudTextBehaviorDtor` installs -- which is the cross-check that the destructor's
 * store really is the derived vtable and not something else.
 *
 * Four near-identical bodies, written out four times rather than parameterised.
 */
void *guiAnimImageBehaviorCtor_Metropolis(void *object)
{
    guiAnimBehaviorBaseCtor_Metropolis(object);
    *(unsigned int *)((char *)object + 0x24) = VT_ANIM_IMAGE;
    return object;
}

void *guiProgressBarBehaviorCtor_Metropolis(void *object)
{
    guiAnimBehaviorBaseCtor_Metropolis(object);
    *(unsigned int *)((char *)object + 0x24) = VT_PROGRESS_BAR;
    return object;
}

void *guiHudIconBehaviorCtor_Metropolis(void *object)
{
    guiAnimBehaviorBaseCtor_Metropolis(object);
    *(unsigned int *)((char *)object + 0x24) = VT_HUD_ICON;
    return object;
}

void *guiHudTextBehaviorCtor_Metropolis(void *object)
{
    guiAnimBehaviorBaseCtor_Metropolis(object);
    *(unsigned int *)((char *)object + 0x24) = VT_HUD_TEXT;
    return object;
}

/* guiTextBracketWidgetImagePairCtor_Metropolis  0x4c6868  52 bytes / 13 instructions
 * name     : TSV name retained.
 * contract : (void *widget) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * Two `guiAnimImageBehaviorCtor` calls on sub-objects at `widget + 16` and
 * `widget + 76`, so the anim-image sub-object stride here is **60 bytes** -- which is
 * a fact about this widget's layout, not about the sub-object's size.
 *
 * The second `jal` has `addiu $4,$16,76` in its delay slot, i.e. the argument for the
 * call being made; the first has `addiu $4,$16,16`. `$16` carries `this` across both.
 */
void *guiTextBracketWidgetImagePairCtor_Metropolis(void *widget)
{
    guiAnimImageBehaviorCtor_Metropolis((char *)widget + 16);
    guiAnimImageBehaviorCtor_Metropolis((char *)widget + 76);
    return widget;
}
