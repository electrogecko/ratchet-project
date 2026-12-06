/* shelf-compile-profile: opt_stack */
/* Subsystem: misc | Shelf: guiTextWidgetHasVisibleAlpha */

/* Recovered GUI memory-map bundle wrappers, alpha queries and the mission-def
 * overlay pass (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

/* Two parallel per-player arrays inside the memory map, indexed by the same counter
 * and with DIFFERENT strides. See guiMemoryMapUpdatePlayerHudBundles. */
#define MM_WIDGET_BASE    17888   /* stride 560 */
#define MM_WIDGET_ALPHA   17892   /* the same array, +4 */
#define MM_BUNDLE_BASE     6304   /* stride 2896 */
#define MM_WIDGET_STRIDE    560
#define MM_BUNDLE_STRIDE   2896

extern int *g_playerCountPtr;             /* **0x2412a0 */
extern int g_guiMissionDefModeGate;       /* 0x24145c -- compared against 39 */
extern void *g_guiMissionDefContext;      /* 0x241298 -- gp-28328 */
extern unsigned char *g_guiMissionDefBlock; /* 0x242bd0 */
extern float g_renderProjectionScalar;    /* 0x259a30 = 0x259980 + 176 */

extern unsigned int *guiBehaviorGetColorPtr_Metropolis(void *behaviour);   /* 0x4c55a8 */
extern int fontPrintUnitScale_Metropolis(void *text, int slot, int arg);   /* 0x4561d0 */
extern void renderRefreshProjectionScalars_Metropolis(void);               /* 0x448e00 */
extern void *vaGetMissionDef_Metropolis(void *context);                    /* 0x4dfbe8 */
extern void guiTextBracketWidgetUpdate_Metropolis(void *widget);           /* 0x4c7b88 */
extern void guiTextBracketWidgetRenderScaled_Metropolis(void *widget);     /* 0x4c8330 */
extern void guiPlayerHudBundleUpdateMissionDef_Metropolis(void *bundle, int player);
extern void guiMemoryMapUpdatePlayerHudBundle_Metropolis(void *map, int player);

/* guiPlayerHudBundleGetPrimaryAlpha_Metropolis  0x4c9df8  40 bytes / 10 instructions
 * name     : TSV name retained.
 * contract : (void *bundle) -> unsigned int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * ## THE RESULT IS MASKED, NOT SHIFTED DOWN
 *
 *     lui $2,0xff00
 *     and $2,$3,$2
 *
 * The return value is `0x00000000 .. 0xff000000`, still in the top byte. A caller
 * that treats it as `0..255` is out by 24 bits. `lui` alone builds `0xff000000`, so
 * no `ori` half and no sign-extension question.
 *
 * The sub-object is at `bundle + 700`, computed in the `jal`'s delay slot, and
 * `guiBehaviorGetColorPtr` (0x4c55a8, eight bytes) hands back the colour cell whose
 * first word this reads -- so "primary alpha" is the alpha lane of colour word 0.
 * That cell is the `+0x0c` channel the progress-bar setters write.
 */

/* guiTextWidgetHasVisibleAlpha_Metropolis  0x4c77a0  52 bytes / 13 instructions
 * name     : TSV name retained.
 * contract : (void *map, int player) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the field is called alpha because the TSV name does; what is read is the
 *            first float of the cell at `widget + 4`.
 *
 * ## `c.lt.s` IS ORDERED, SO NaN READS AS "NOT VISIBLE"
 *
 *     mtc1 $0,$f1              ; $f1 = 0.0f, issued second instruction
 *     c.lt.s $f1,$f0           ; 0.0 < value
 *     bc1t  true
 *     addiu $3,$0,1            ; delay slot -- runs on BOTH arms
 *     daddu $3,$0,$0           ; fall-through overwrites it with 0
 *
 * An unordered comparison leaves the FP condition false, so a NaN alpha returns 0.
 * That is the opposite of what `!(alpha <= 0)` would give and it matches the
 * shield-predicate hazard already recorded in the effect cluster -- except inverted,
 * because that one used `c.le.s` and let NaN through.
 *
 * The `1` is materialised in the branch's delay slot and then unconditionally
 * overwritten on the fall-through. Two instructions for what a `slt` would do in one.
 *
 * The zero comes from `mtc1 $0,$f1`, not from a memory constant -- unlike
 * `guiTweenTrackInit`, which builds its zero by storing and reloading. Both idioms
 * appear in this cluster; they are not interchangeable.
 */
int guiTextWidgetHasVisibleAlpha_Metropolis(void *map, int player)
{
    float *alpha = *(float **)((char *)map + player * MM_WIDGET_STRIDE + MM_WIDGET_ALPHA);

    return (0.0f < *alpha) ? 1 : 0;
}