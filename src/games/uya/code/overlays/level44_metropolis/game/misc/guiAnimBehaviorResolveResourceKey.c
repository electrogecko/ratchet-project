/* shelf-compile-profile: opt_stack */
/* Subsystem: misc | Shelf: guiAnimBehaviorResolveResourceKey */

/* Recovered GUI widget anim-resource lookup and load-time pointer fixup (Task 18,
 * gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define W_RES_COUNT  0x18   /* widget: number of {key,value} pairs */
#define W_RES_TABLE  0x1c   /* widget: the pairs themselves, 8-byte stride */

#define R_SCALE      0x0c   /* resource: float, rescaled at fixup */
#define R_ENTRYCOUNT 0x06   /* resource: signed halfword */
#define R_PTR_10     0x10   /* five offset-to-pointer slots */
#define R_PTR_14     0x14
#define R_PTR_18     0x18   /* the 16-byte entry table */
#define R_PTR_1C     0x1c
#define R_PTR_20     0x20   /* optional: only relocated when nonzero */

extern int g_guiAnimResourceFixupCount;   /* 0x242bdc -- gp-21860 AND absolute */
extern unsigned char g_guiFixupScopeA[];  /* 0x245420 */
extern unsigned char g_guiFixupScopeB[];  /* 0x245460 */
extern unsigned char g_guiFixupScopeC[];  /* 0x245490 */

extern void debugScopeMarker(const void *label, ...);            /* 0x128bf0 */
extern void *guiFixupAnimResourcePointers_Metropolis(void *res); /* 0x4c43b0 */
extern int guiFindWidgetAnimResource_Metropolis(void *widget, int key); /* 0x4c6578 */

/* guiFindWidgetAnimResource_Metropolis  0x4c6578  80 bytes / 20 instructions
 * name     : TSV name retained.
 * contract : (void *widget, int key) -> int      (0 when absent)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * A linear scan of 8-byte `{key, value}` pairs at `widget + 0x1c`, count at
 * `widget + 0x18`. Absent and "present with value 0" are indistinguishable to the
 * caller -- `$7` is zeroed in the `blez`'s delay slot and returned unchanged.
 *
 * ## ENTRY 0 IS PEELED OUT OF THE LOOP AND USES A DIFFERENT ADDRESSING FORM
 *
 *     lw   $2,28($4)           ; widget + 0x1c, direct displacement
 *     bne  $2,$5,loop
 *     addiu $6,$6,1
 *     beqz $0,done
 *     lw   $7,4($9)            ; $9 = widget + 28, so value is 4($9)
 *   loop: ... sll $2,$6,0x3 / addu $2,$2,$9 / lw $3,0($2) ...
 *
 * The peeled test reads the key at `28($4)` and the value at `4($9)` -- two different
 * base registers for two words of the same entry.
 *
 * ## THE INDEX IS INCREMENTED IN THE MATCH TEST'S DELAY SLOT
 *
 *     bne  $3,$5,loop
 *     addiu $6,$6,1            ; ordinary bne: runs on the match too
 *     lw   $7,4($2)
 *
 * So on a hit the index is already one past, and the value is read through `$2`,
 * which still points at the matching entry. The index is never returned, so this is
 * only a hazard for anyone rewriting the loop to return it.
 */

/* guiAnimBehaviorResolveResourceKey_Metropolis  0x4c5b60  48 bytes / 12 instructions
 * name     : TSV name retained.
 * contract : (void *behaviour, void *widget, int key) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * `behaviour->+0x34 = guiFindWidgetAnimResource(widget, key)`. The two arguments are
 * shuffled down a register each -- `$5`->`$4`, `$6`->`$5` -- with the second move in
 * the `jal` delay slot, and `$16` carries the behaviour across the call purely to
 * reach the store.
 */
void guiAnimBehaviorResolveResourceKey_Metropolis(void *behaviour, void *widget, int key)
{
    *(int *)((char *)behaviour + 0x34) =
        guiFindWidgetAnimResource_Metropolis(widget, key);
}