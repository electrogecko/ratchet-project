/* shelf-compile-profile: opt_stack */
/* Subsystem: misc | Shelf: guiTextBracketWidgetImagePairCtor */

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