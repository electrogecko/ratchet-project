/* Recovered progress-bar render leaf and the memory-map resource binding pass
 * (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define B_CH_POSITION 0x00
#define B_CH_SCALE    0x04
#define B_CH_COLOR    0x0c
#define B_CH_VISIBLE  0x10
#define B_MAXWIDTH    0x30   /* unsigned; guiProgressBarBehaviorInit writes 22 here */
#define B_BGCOLOR     0x38   /* 0x80000000 from Init */

extern int g_guiRectStyle;                /* 0x245398 -- gp-11688 */
extern int g_guiMissionDefModeGate;       /* 0x24145c */
extern unsigned char *g_guiMissionDefBlock; /* 0x242bd0 -- the map, published by Init */
extern unsigned char g_guiProgressBarDef[]; /* 0x245848 -- passed as the ctor's +0x1c */

extern void renderDrawScreenRectOutline_Metropolis(int x0, int y0, int x1, int y1,
                                                   int style, unsigned int *colors);
extern int guiFindWidgetAnimResource_Metropolis(void *widget, int key);   /* 0x4c6578 */
extern void guiProgressBarBehaviorInit_Metropolis(void *b, int word30, int byte28,
                                                  const void *def, void *arena);
extern void guiProgressBarSetWord34_0x4c6380(void *b, int v);            /* 0x4c6380 */
extern void guiProgressBarBehaviorSetCurrentValue_Metropolis(void *b, unsigned int v);
extern void guiProgressBarBehaviorSetStartVector_Metropolis(void *b, unsigned int a,
                                                            unsigned int c);
extern void guiProgressBarBehaviorSetEndVector_Metropolis(void *b, unsigned int a,
                                                          unsigned int c);
extern void guiProgressBarSetByte_0x4c64b8(void *b, int v);              /* 0x4c64b8 */
extern void guiProgressBarSetWord_0x4c64d0(void *b, unsigned int v);     /* 0x4c64d0 */
extern void guiProgressBarSetFlag_0x4c64b0(void *b, int v);              /* 0x4c64b0 */
extern void guiPlayerHudBundleBind_0x4c8a88(void *bundle, void *map, void *arena);
extern void guiTextBracketWidgetCtor_Metropolis(void *widget, void *arena); /* 0x4c68a0 */

/* guiProgressBarBehaviorRender_Metropolis  0x4c5d18  456 bytes / 114 instructions
 * name     : TSV name retained.
 * contract : (void *behaviour) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `renderDrawScreenRectOutline`'s fifth argument is forwarded from a global
 *            without being inspected.
 *
 * ## THE FILL WIDTH IS CLAMPED IN PLACE, INTO THE SCALE CHANNEL
 *
 *     lwc1  $f0,0($5)          ; scale.x
 *     c.lt.s $f1,$f0           ; maxWidth < scale.x
 *     bc1fl  join
 *     ...
 *     swc1  $f0,0($5)          ; scale.x = (float)maxWidth
 *
 * The behaviour's own scale channel is overwritten, not a local. A bar driven past its
 * maximum stays clamped afterwards, because the next frame reads the clamped value.
 *
 * ## THE SAME UNSIGNED FIELD IS CONVERTED THREE TIMES
 *
 * `+0x30` gets its own `bltz` / `srl 1` / `andi 1` / `or` / `cvt.s.w` / `add.s` slow
 * path at 0x4c5d78, 0x4c5dc4 and 0x4c5e24 -- three full copies of GCC's
 * unsigned-to-float sequence for one field, reloaded from memory each time. Same
 * treatment as `guiProgressBarBehaviorSetCurrentValue`, which converts its maximum
 * twice; between the two functions the field is unambiguously `unsigned int`.
 *
 * ## TWO RECTANGLES, AND ONLY THE SECOND USES THE COLOUR CHANNEL
 *
 *   | call | right edge | colours |
 *   |---|---|---|
 *   | first | `x + maxWidth` | `+0x38` in **both** stack slots |
 *   | second | `x + scale.x` | `colorCell[0]`, `colorCell[1]` |
 *
 * `+0x38` is the `0x80000000` `guiProgressBarBehaviorInit` writes, duplicated across
 * both slots by two stores of one register. The fill uses the **start** pair from
 * `guiProgressBarBehaviorSetStartVector`; the end pair at `+8`/`+12` of the same cell
 * is never read here.
 *
 * Both calls share `$7` -- the bottom edge, computed once as `(int)(y + scale.y)` and
 * held in `$16` across the first call.
 *
 * ## `c.eq.s` AGAINST ZERO AGAIN, SO A NaN ALPHA DRAWS
 *
 * Third visibility test in this cluster, third time with this polarity. The `bc1t`'s
 * delay slot carries `ld $16,16($29)`, so the epilogue starts inside the test.
 */
void guiProgressBarBehaviorRender_Metropolis(void *behaviour)
{
    char *b = (char *)behaviour;
    unsigned int colors[2];
    float *pos, *scale;
    unsigned int maxWidth;
    int style, bottom;

    if (**(float **)(b + B_CH_VISIBLE) == 0.0f) {
        return;
    }
    pos = *(float **)(b + B_CH_POSITION);
    scale = *(float **)(b + B_CH_SCALE);
    maxWidth = *(unsigned int *)(b + B_MAXWIDTH);
    style = g_guiRectStyle;

    if ((float)maxWidth < scale[0]) {
        scale[0] = (float)maxWidth;          /* clamped in place */
    }

    scale = *(float **)(b + B_CH_SCALE);
    colors[0] = *(unsigned int *)(b + B_BGCOLOR);
    colors[1] = *(unsigned int *)(b + B_BGCOLOR);
    bottom = (int)(pos[1] + scale[1]);
    renderDrawScreenRectOutline_Metropolis(
        (int)pos[0], (int)pos[1],
        (int)(pos[0] + (float)*(unsigned int *)(b + B_MAXWIDTH)), bottom,
        style, colors);

    colors[0] = (*(unsigned int **)(b + B_CH_COLOR))[0];
    colors[1] = (*(unsigned int **)(b + B_CH_COLOR))[1];
    renderDrawScreenRectOutline_Metropolis(
        (int)pos[0], (int)pos[1],
        (int)(pos[0] + scale[0]), bottom,
        style, colors);
}

/* guiMemoryMapBindHudResources_Metropolis  0x4cb3e8  440 bytes / 110 instructions
 * name     : TSV name retained.
 * contract : (void *objects, void *map, void *arena) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : four of the per-bar setters are eight-to-twenty-byte helpers outside the
 *            backlog and are named by offset.
 *
 * ## THE FIRST LOOP LOOKS UP THE SAME TWO RESOURCES FOUR TIMES AND STORES EIGHT COPIES
 *
 *     lui $4,0x24 / lw $4,11216($4) / addiu $4,$4,28816
 *     jal 0x4c6578 with $5 = 12 ... sw $2,-16($16)
 *     ... same again with $5 = 13 ... sw $2,0($16)
 *     bgez $17,top / addiu $16,$16,4
 *
 * Keys 12 and 13, identical arguments, four iterations. The results land at
 * `objects + 20688 + i*4` and `objects + 20704 + i*4` -- eight words holding two
 * distinct values. The lookup is a linear scan (`guiFindWidgetAnimResource`), so this
 * is eight scans where two would do, and the map pointer is re-read from `0x242bd0`
 * on every one of the eight.
 *
 * ## 4 x 26 PROGRESS BARS, MATCHING guiMemoryMapCtor's 104 EXACTLY
 *
 * `mult $2,$19,$2` with 1560 for the player stride and `addiu $16,$16,60` for the bar,
 * bounded by `sltiu $2,$17,26`. `4 * 26 * 60 == 6240` -- the same region
 * `guiMemoryMapCtor` constructs. Two functions, two independent loop shapes, one
 * layout.
 *
 * Note the bound is `sltiu` here and a countdown-to-`-1` in the constructor; the
 * source wrote them differently.
 *
 * ## EACH BAR TAKES EIGHT CALLS, AND TWO OF THE CONSTANTS ARE THE SHARED PALETTE
 *
 *     Init(bar, 22, 1, 0x245848, arena)
 *     0x4c64b8(bar, 5) / 0x4c6380(bar, 100) / SetCurrentValue(bar, 0)
 *     SetStartVector(bar, 0x706ec8ff, 0x706ec8ff)
 *     SetEndVector(bar, 0x80808080, 0x80808080)
 *     0x4c64d0(bar, 0x80000000) / 0x4c64b0(bar, 1)
 *
 * `0x706ec8ff` is the same word `guiPlayerHudBundleSetSpecialIcon` builds, and both
 * colour setters receive their two arguments **identical** -- the pair mechanism
 * exists but is never used asymmetrically here.
 *
 * `Init`'s fourth argument is `0x245848`, a **data pointer**, which settles that
 * `guiAnimBehaviorCtor`'s `+0x1c` word is a pointer and not an integer.
 *
 * `0x4c6380(bar, 100)` sets `+0x34` to the same 100 `Init` already defaults it to.
 *
 * ## THE MODE GATE SKIPS EVERYTHING BUT THE LAST STORE
 *
 *     lw  $3,5212($3) / addiu $2,$0,39
 *     beq $3,$2,tail
 *     daddu $19,$0,$0
 *   tail: sw $18,6300($20)
 *
 * Gate 39 -- the same value `guiMemoryMapUpdatePlayerHudBundles` tests -- skips all
 * 104 bar initialisations, all four bundle binds and all four widget constructions,
 * and still publishes the arena pointer at `objects + 6300`. That word sits four bytes
 * below the bundle array at `+6304`.
 */
void guiMemoryMapBindHudResources_Metropolis(void *objects, void *map, void *arena)
{
    char *o = (char *)objects;
    int i, player, bar;

    for (i = 0; i < 4; i++) {
        *(int *)(o + 20688 + i * 4) =
            guiFindWidgetAnimResource_Metropolis(g_guiMissionDefBlock + 28816, 12);
        *(int *)(o + 20704 + i * 4) =
            guiFindWidgetAnimResource_Metropolis(g_guiMissionDefBlock + 28816, 13);
    }

    if (g_guiMissionDefModeGate == 39) {
        *(void **)(o + 6300) = arena;
        return;
    }

    for (player = 0; player < 4; player++) {
        char *b = o + player * 1560;

        for (bar = 0; bar < 26; bar++) {
            guiProgressBarBehaviorInit_Metropolis(b, 22, 1, g_guiProgressBarDef, arena);
            guiProgressBarSetByte_0x4c64b8(b, 5);
            guiProgressBarSetWord34_0x4c6380(b, 100);
            guiProgressBarBehaviorSetCurrentValue_Metropolis(b, 0);
            guiProgressBarBehaviorSetStartVector_Metropolis(b, 0x706ec8ffu, 0x706ec8ffu);
            guiProgressBarBehaviorSetEndVector_Metropolis(b, 0x80808080u, 0x80808080u);
            guiProgressBarSetWord_0x4c64d0(b, 0x80000000u);
            guiProgressBarSetFlag_0x4c64b0(b, 1);
            b += 60;
        }
        guiPlayerHudBundleBind_0x4c8a88(o + player * 2896 + 6304, map, arena);
        guiTextBracketWidgetCtor_Metropolis(o + player * 560 + 17888, arena);
    }

    *(void **)(o + 6300) = arena;
}
