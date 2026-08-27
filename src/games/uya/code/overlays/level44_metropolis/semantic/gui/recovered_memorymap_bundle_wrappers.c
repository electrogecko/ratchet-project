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
unsigned int guiPlayerHudBundleGetPrimaryAlpha_Metropolis(void *bundle)
{
    unsigned int *color = guiBehaviorGetColorPtr_Metropolis((char *)bundle + 700);

    return *color & 0xff000000u;
}

/* guiMemoryMapUpdatePlayerHudBundle_Metropolis  0x4cb970  40 bytes / 10 instructions
 * guiMemoryMapRenderPlayerHudBundle_Metropolis  0x4cb998  40 bytes / 10 instructions
 * name     : TSV names retained.
 * contract : (void *map, int player) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * Ten instructions each, byte-identical except for the `jal` target -- update calls
 * `guiTextBracketWidgetUpdate`, render calls `guiTextBracketWidgetRenderScaled`. Both
 * index `map + 17888 + player * 560`, with the `mult` issued before the frame is even
 * set up and the final `addu` in the `jal` delay slot.
 *
 * `mult $5,$5,$2` is the R5900 three-operand form: `$5 = $5 * 560`. Not a HI/LO pair.
 *
 * Two functions rather than one parameterised by a callback. Written out separately.
 */
void guiMemoryMapUpdatePlayerHudBundle_Metropolis(void *map, int player)
{
    guiTextBracketWidgetUpdate_Metropolis(
        (char *)map + player * MM_WIDGET_STRIDE + MM_WIDGET_BASE);
}

void guiMemoryMapRenderPlayerHudBundle_Metropolis(void *map, int player)
{
    guiTextBracketWidgetRenderScaled_Metropolis(
        (char *)map + player * MM_WIDGET_STRIDE + MM_WIDGET_BASE);
}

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

/* guiHudTextBehaviorMeasureTextWidth_Metropolis  0x4c6230  44 bytes / 11 instructions
 * name     : TSV name retained -- with a caveat, see below.
 * contract : (void *behaviour) -> int
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the callee's contract is not read here, so the three arguments are named
 *            by what they are loaded from.
 *
 * ## IT MEASURES BY CALLING SOMETHING THE TSV CALLS A *PRINT* ROUTINE
 *
 *     jal 0x4561d0             ; fontPrintUnitScale_Metropolis
 *     lw  $4,56($4)            ; delay slot: the text pointer, overwriting $4
 *
 * Two TSV names in tension: a "MeasureTextWidth" that tail-calls a "Print". One of
 * them is wrong, or the callee both draws and returns a width. Recorded, not resolved
 * -- `fontPrintUnitScale` is 28 bytes and outside this task's scope.
 *
 * ## THE TEXT POINTER LOAD MUST STAY LAST BECAUSE IT DESTROYS ITS OWN BASE
 *
 * `lw $4,56($4)` overwrites the behaviour pointer with the field read from it, so the
 * other two loads (`4($4)` and `40($4)`) and the `lwc1` through the first of them are
 * all issued before it. Reordering the C so the text is fetched first changes which
 * register holds the base and cannot match.
 *
 * The scale is `*(float *)behaviour->+0x04` -- a dereference of the channel pointer,
 * not a field -- and reaches the callee in `$f12`.
 */
int guiHudTextBehaviorMeasureTextWidth_Metropolis(void *behaviour)
{
    char *b = (char *)behaviour;
    float scale = **(float **)(b + 4);
    int arg = *(int *)(b + 40);

    (void)scale;   /* $f12 */
    return fontPrintUnitScale_Metropolis(*(void **)(b + 56), -1, arg);
}

/* guiMemoryMapUpdatePlayerHudBundles_Metropolis  0x4cb8d8  148 bytes / 37 instructions
 * name     : TSV name retained.
 * contract : (void *map) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the `== 39` gate's global is not read elsewhere in this batch.
 *
 * ## TWO PARALLEL ARRAYS, ONE COUNTER, TWO DIFFERENT STRIDES
 *
 *     addiu $17,$18,6304       ; bundle array, advanced by 2896 per iteration
 *     ... jal 0x4ca4a0 (bundle, i) ...
 *     addiu $17,$17,2896
 *     ... jal 0x4cb970 (map, i)  -- which indexes map + 17888 + i * 560
 *
 * The loop walks the bundle array by pointer and the widget array by index, and the
 * two strides are unrelated. Collapsing them into one indexed array would put every
 * widget past the first at the wrong address.
 *
 * ## THE PLAYER COUNT IS A DOUBLE INDIRECTION, RE-READ EVERY ITERATION
 *
 *     lui $3,0x24 / lw $3,4768($3) / lw $2,0($3)
 *
 * Both loads reissued at the bottom of the loop, so a callee that changed either the
 * pointer or the count would be observed. `guiPlayerHudBundleUpdateMissionDef` is
 * 2472 bytes and is a plausible mutator -- the reload is not obviously dead.
 *
 * ## THE LOOP-BACK IS BRANCH-LIKELY AND CARRIES THE NEXT ITERATION'S ARGUMENT
 *
 *     bnezl $2,0x4cb920
 *     daddu $4,$17,$0          ; annulled on exit
 *
 * so `$4` is set up for the next call inside the branch that decides whether there
 * will be one. The first iteration's copy of the same move sits above the loop head.
 */
void guiMemoryMapUpdatePlayerHudBundles_Metropolis(void *map)
{
    char *bundle;
    int i;

    if (g_guiMissionDefModeGate == 39) {
        return;
    }
    if (*g_playerCountPtr <= 0) {
        return;
    }
    bundle = (char *)map + MM_BUNDLE_BASE;
    for (i = 0; i < *g_playerCountPtr; i++) {
        guiPlayerHudBundleUpdateMissionDef_Metropolis(bundle, i);
        bundle += MM_BUNDLE_STRIDE;
        guiMemoryMapUpdatePlayerHudBundle_Metropolis(map, i);
    }
}

/* guiMemoryMapRenderMissionDefOverlay_Metropolis  0x4cb9c0  108 bytes / 27 instructions
 * name     : TSV name retained.
 * contract : (void) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `renderRefreshProjectionScalars` is 1876 bytes and outside this batch, so
 *            "it reads the global" is inferred from the save/set/restore bracket
 *            rather than read. The two zeroed words are unidentified.
 *
 * ## A SAVE / OVERRIDE / RESTORE BRACKET, BOTH HALVES IN `jal` DELAY SLOTS
 *
 *     lwc1 $f20,176($16)       ; save
 *     jal  0x448e00
 *     swc1 $f0,176($16)        ; delay slot: install 0.62f -- BEFORE the call runs
 *     ...
 *     jal  0x448e00
 *     swc1 $f20,176($16)       ; delay slot: restore -- BEFORE the second call runs
 *
 * Both stores precede their call, so the first refresh sees `0.62f` and the second
 * sees the original value. Reading the second store as "restore after the call" gets
 * the second refresh's input wrong. `$f20` is callee-saved and is spilled to the frame
 * around the whole thing.
 *
 * `0x3f1eb852` is `0.62f` exactly, top bit clear, `lui`/`ori`.
 *
 * ## THE TWO CLEARED WORDS ARE REACHED THROUGH A CONSTANT `+0x20000` BIAS
 *
 *     lui  $3,0x24 / lw $3,11216($3)   ; *0x242bd0
 *     lui  $2,0x2                      ; 0x20000
 *     addu $3,$3,$2
 *     sw   $0,19880($3)
 *     sw   $0,19876($3)
 *
 * Total displacement `0x20000 + 19876/19880` from a loaded pointer, built as a
 * register add rather than folded into the store displacements -- which it could not
 * be, since 0x20000 exceeds the 16-bit signed range. The higher word is cleared first.
 *
 * `vaGetMissionDef` is called between the two, on `*0x241298`. The hand-off records
 * that this function is mislabelled -- it returns a *player* at
 * `0x2f77c0 + i * 17664`, not a mission definition -- and its result is discarded
 * here, so the call is made purely for its side effects, or the result is genuinely
 * unused. Either way the call must be emitted.
 */
void guiMemoryMapRenderMissionDefOverlay_Metropolis(void)
{
    float saved = g_renderProjectionScalar;

    g_renderProjectionScalar = 0.62f;
    renderRefreshProjectionScalars_Metropolis();

    vaGetMissionDef_Metropolis(g_guiMissionDefContext);   /* result discarded */

    *(int *)(g_guiMissionDefBlock + 0x20000 + 19880) = 0;
    *(int *)(g_guiMissionDefBlock + 0x20000 + 19876) = 0;

    g_renderProjectionScalar = saved;
    renderRefreshProjectionScalars_Metropolis();
}
