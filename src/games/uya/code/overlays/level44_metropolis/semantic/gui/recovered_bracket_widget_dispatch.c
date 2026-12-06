/* Recovered text-bracket widget update/render dispatch and the special-icon setter
 * (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define W_ALPHA_CH   0x04    /* pointer; its first float gates everything */
#define W_MODE       0x1a8   /* 424 */

extern float g_renderProjectionScalar;   /* 0x259a30 = 0x259980 + 176 */
extern unsigned char *g_guiSpecialIconGate; /* 0x2412e4 */

extern void renderRefreshProjectionScalars_Metropolis(void);              /* 0x448e00 */
extern unsigned int guiBuildPulsedLerpColor_Metropolis(unsigned int a, unsigned int b,
                                                       int period, int p3, int p4,
                                                       int p5);           /* 0x474a70 */
extern unsigned int *guiBehaviorGetColorPtr_Metropolis(void *behaviour);  /* 0x4c55a8 */
extern float *guiAnimImageBehaviorGetTintPtr_Metropolis(void *behaviour); /* 0x4c5a80 */
extern void guiBehaviorSetVisibleFloat_Metropolis(void *behaviour, int visible);
extern void guiTextBracketWidgetUpdateFadeLayout_Metropolis(void *w);     /* 0x4c7910 */
extern void guiTextBracketWidgetUpdateState2Noop_Metropolis(void *w);     /* 0x4c7b80 */
extern void guiTextBracketWidgetPostUpdateNoop_Metropolis(void *w);       /* 0x4c7908 */
extern void guiTextBracketWidgetRender_Metropolis(void *w);               /* 0x4c7c00 */
extern void guiTextBracketWidgetRenderAltNoop_Metropolis(void *w);        /* 0x4c8328 */

/* guiTextBracketWidgetUpdate_Metropolis  0x4c7b88  120 bytes / 30 instructions
 * name     : TSV name retained.
 * contract : (void *widget) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none outstanding. This file previously said `0x4c7b80` and `0x4c7908`
 *            "are not in this task's backlog (they are sub-entry labels inside
 *            neighbouring functions)" and used placeholder names. **That was wrong on
 *            both counts** -- see the correction below.
 *
 * ## CORRECTION: ALL THREE ARE REAL ENTRIES, AND ALL THREE ARE NO-OPS
 *
 * `0x4c7b80`, `0x4c7908` and `0x4c8328` are each an eight-byte function:
 *
 *     jr $31
 *     sll $0,$0,0x0
 *
 * They are in `level44_overlay_wrench.elf.functions.tsv` under their own names --
 * `guiTextBracketWidgetUpdateState2Noop`, `guiTextBracketWidgetPostUpdateNoop`,
 * `guiTextBracketWidgetRenderAltNoop` -- and all three are already reconstructed as
 * one-liners in `game/ui/`. They were never interior labels.
 *
 * **Root cause of the original claim:** they are absent from
 * `level44_code_combined.bin.functions.tsv` and present in the `.elf` one. Checking the
 * combined-bin TSV and concluding "not in the TSV" is the same class of error as
 * grepping a displacement without resolving its base register, which this cluster hit
 * twice. The `.elf` TSV is what the backlog generator, `xref.py` and `dump.py` all use;
 * it is the one that decides.
 *
 * ## MODE 1 DOES NOTHING, BUT MODE ANYTHING STILL RUNS THE COMMON TAIL
 *
 *     lw   $3,424($16)
 *     beqz $3,fade             ; mode 0
 *     addiu $2,$0,2
 *     beq  $3,$2,mode2         ; mode 2
 *     ...
 *     beqz $0,common           ; everything else: straight to the tail
 *   fade:  jal 0x4c7910 / beqz $0,common
 *   mode2: jal 0x4c7b80
 *   common: jal 0x4c7908
 *
 * Three-way dispatch with a shared tail. Mode 1 -- and 3, and anything else -- skips
 * the per-mode call entirely and still gets `0x4c7908`. An `if/else if/else` that puts
 * the tail inside the else is wrong.
 *
 * With the three callees resolved, the shape is sharper than it first looked: **only
 * mode 0 does anything.** `0x4c7910` is the real fade-layout pass; the mode-2 call and
 * the shared tail are both `jr $31 / nop`. Thirty instructions of dispatch around one
 * live arm and two stubs. That is worth stating plainly, because a byte-exact attempt
 * will be tempted to fold the empty calls away and the retail code does not.
 *
 * ## THE ALPHA GATE IS `c.eq.s` AGAINST ZERO AGAIN
 *
 * Same polarity as `guiAnimImageBehaviorRender`: only an exact `0.0f` suppresses, so
 * a NaN alpha updates. The `bc1tl` carries the `$16` restore in its delay slot, so the
 * epilogue begins inside the test.
 */
void guiTextBracketWidgetUpdate_Metropolis(void *widget)
{
    char *w = (char *)widget;
    int mode;

    if (**(float **)(w + W_ALPHA_CH) == 0.0f) {
        return;
    }
    mode = *(int *)(w + W_MODE);
    if (mode == 0) {
        guiTextBracketWidgetUpdateFadeLayout_Metropolis(widget);
    } else if (mode == 2) {
        guiTextBracketWidgetUpdateState2Noop_Metropolis(widget);
    }
    guiTextBracketWidgetPostUpdateNoop_Metropolis(widget);
}

/* guiTextBracketWidgetRenderScaled_Metropolis  0x4c8330  176 bytes / 44 instructions
 * name     : TSV name retained.
 * contract : (void *widget) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : as in `guiMemoryMapRenderMissionDefOverlay`, "the refresh reads the
 *            global" is inferred from the bracket rather than read.
 *
 * ## THE SAME 0.62f PROJECTION BRACKET AS `guiMemoryMapRenderMissionDefOverlay`
 *
 * Save `0x259a30`, install `0x3f1eb852` (`0.62f`), call
 * `renderRefreshProjectionScalars`, do the work, restore, call it again -- with both
 * stores in `jal` delay slots, so each call sees the value stored *before* it. Two
 * unrelated functions in this cluster carry the identical five-instruction bracket;
 * it is an idiom, not a coincidence, and both must emit it.
 *
 * ## THE RESTORE'S BASE POINTER IS REBUILT ON ALL THREE DISPATCH PATHS
 *
 *     addiu $2,$17,-26240      ; in the `beq`'s delay slot   (mode 2 path)
 *     addiu $2,$17,-26240      ; in the `beqz $0`'s delay slot (mode 0 path)
 *     addiu $2,$17,-26240      ; on the fall-through          (other modes)
 *
 * Three copies of one address computation, one per arm, because the join needs `$2`
 * live and each arm's delay slot was free. `$17` holds `0x260000` across the whole
 * function purely to make those three one instruction each.
 *
 * The mode dispatch itself is identical in shape to the update above -- mode 0, mode
 * 2, and a do-nothing default -- but there is **no shared tail** here: the default
 * path jumps straight to the restore.
 */
void guiTextBracketWidgetRenderScaled_Metropolis(void *widget)
{
    char *w = (char *)widget;
    float saved;
    int mode;

    if (**(float **)(w + W_ALPHA_CH) == 0.0f) {
        return;
    }
    saved = g_renderProjectionScalar;
    g_renderProjectionScalar = 0.62f;
    renderRefreshProjectionScalars_Metropolis();

    mode = *(int *)(w + W_MODE);
    if (mode == 0) {
        guiTextBracketWidgetRender_Metropolis(widget);
    } else if (mode == 2) {
        guiTextBracketWidgetRenderAltNoop_Metropolis(widget);
    }

    g_renderProjectionScalar = saved;
    renderRefreshProjectionScalars_Metropolis();
}

/* guiPlayerHudBundleSetSpecialIcon_Metropolis  0x4ca3e0  192 bytes / 48 instructions
 * name     : TSV name retained.
 * contract : (void *bundle, int visible, float scalar) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none outstanding. This file called `0x4c5a80`
 *            `guiBehaviorGetScalarPtr_Metropolis` -- an invented name "to match
 *            `guiBehaviorGetColorPtr`" -- and described it as "outside the backlog".
 *            Both wrong: the `.elf` TSV names it
 *            **`guiAnimImageBehaviorGetTintPtr_Metropolis`** and it is already
 *            reconstructed in `game/ui/guiAnimImageBehaviorGetTintPtr.c`. Corrected.
 *            The `_Metropolis` suffix is reserved for names the TSV actually carries;
 *            invented names take a `_0x...` suffix so they cannot be mistaken for one.
 *
 * ## THE FIRST `guiBuildPulsedLerpColor` CALL'S RESULT IS DISCARDED
 *
 *     lw   $2,452($3)
 *     andi $2,$2,0xf000
 *     beqz $2,skip
 *     mov.s $f20,$f12          ; delay slot: the float argument is parked either way
 *     daddu $4,$0,$0 / $5 = 0 / $6 = 1 / $7 = 0 / $8 = 1 / $9 = 0
 *     jal  0x474a70
 *
 * Six integer arguments marshalled, a 336-byte function called, and `$2` is
 * overwritten fourteen instructions later without being read. The call is made
 * entirely for its side effects -- or it is dead code that shipped. Either way it is
 * conditional on `*(0x2412e4 + 452) & 0xf000`, so it is not unreachable.
 *
 * ## SIX INTEGER ARGUMENTS, AND THE EXPORT WILL SHOW FOUR
 *
 * `$8` and `$9` are past where Ghidra stops counting. Both calls fill all six.
 *
 * ## THE SECOND CALL REUSES THE COLOUR CONSTANT FROM THE PROGRESS-BAR SETTERS
 *
 *     lui $5,0x706e / ori $5,$5,0xc8ff     ; 0x706ec8ff -- also in
 *                                          ; guiMemoryMapBindHudResources
 *     lui $4,0x3314 / ori $4,$4,0x65b7     ; 0x331465b7
 *
 * `0x706ec8ff` is the same word `guiProgressBarBehaviorSetStartVector` receives, which
 * is the cross-check that these packed words really are one shared palette. Both have
 * their top bit clear, so `lui`/`ori` is correct.
 *
 * The result of the *second* call is stored through the colour pointer fetched in
 * between -- `sw $2,0($17)` sits in the **next** `jal`'s delay slot, so the colour is
 * published while the scalar getter is already in flight.
 *
 * ## THE SUB-OBJECT IS AT `bundle + 1576` AND ALL THREE TAIL CALLS USE IT
 *
 * `addiu $16,$16,1576` overwrites the bundle pointer with the sub-object address, so
 * nothing after that point can reach the bundle again. The float argument survives in
 * `$f20` from before the first branch to the `swc1` at the very end.
 */
void guiPlayerHudBundleSetSpecialIcon_Metropolis(void *bundle, int visible, float scalar)
{
    char *b;
    unsigned int *color;

    if ((*(int *)(g_guiSpecialIconGate + 452) & 0xf000) != 0) {
        guiBuildPulsedLerpColor_Metropolis(0, 0, 1, 0, 1, 0);   /* result discarded */
    }
    b = (char *)bundle + 1576;
    color = guiBehaviorGetColorPtr_Metropolis(b);
    *color = guiBuildPulsedLerpColor_Metropolis(0x331465b7u, 0x706ec8ffu, 20, 0, 0, 0);
    *guiAnimImageBehaviorGetTintPtr_Metropolis(b) = scalar;
    guiBehaviorSetVisibleFloat_Metropolis(b, visible);
}
