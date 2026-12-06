/* Recovered pulsed colour lerp and the formatted-text widget entry point (Task 18,
 * gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define MM_WIDGET_BASE  17888
#define MM_TEXT_BASE    18024
#define MM_STRIDE         560

extern int g_guiPulseTick[];     /* 0x248688 -- per-slot tick counter */
extern int g_guiPulseStamp[];    /* 0x248690 -- per-slot frame stamp; see the overlap */
extern int g_guiFrameCounter;    /* 0x2481c4 */
extern int *g_playerCountPtr;    /* **0x2412a0 */
extern float g_guiViewWidthTable[];  /* 0x2412c0 */
extern float g_guiViewHeightTable[]; /* 0x2412d0 */

extern float vaFastCosf_Metropolis(float x);                               /* 0x4524a8 */
extern unsigned int vaColorLerpFunc_Metropolis(unsigned int a, unsigned int b,
                                               float t);                   /* 0x453028 */
extern void *vaUiMsgStringFunc_Metropolis(int messageId);                  /* 0x45b988 */
extern int sprintfLike(char *dst, const char *format, ...);                /* 0x120048 */
extern void guiTextBracketWidgetSetText_Metropolis(void *widget, int mode,
                                                   int maxWidth, float x, float y);

/* guiBuildPulsedLerpColor_Metropolis  0x474a70  336 bytes / 84 instructions
 * name     : TSV name retained.
 * contract : (unsigned int colorA, unsigned int colorB, int period, int slot,
 *             int reset, int mode) -> unsigned int
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : "slot" is named from the index scaling; the two arrays it indexes have
 *            no other writer, so nothing establishes how many slots exist beyond the
 *            overlap below.
 *
 * ## THE TWO PER-SLOT ARRAYS ARE ONLY EIGHT BYTES APART AT A STRIDE OF FOUR
 *
 *     addiu $2,$2,-31088       ; 0x248690  stamp[slot]
 *     addiu $3,$3,-31096       ; 0x248688  tick[slot]
 *
 * So `tick[2]` **is** `stamp[0]`. Only slots 0 and 1 are non-overlapping. The one
 * caller in this task's backlog (`guiPlayerHudBundleSetSpecialIcon`) passes 0 both
 * times. Read as written; do not assume a larger array.
 *
 * ## THE TICK ADVANCES ONCE PER FRAME, GUARDED BY A STAMP COMPARISON
 *
 *     lw  $2,0($10)            ; stamp[slot]
 *     lw  $7,-32316($7)        ; the frame counter
 *     beq $2,$7,skip
 *     lw  $2,0($3) / sw $7,0($10) / addiu $2,$2,1 / sw $2,0($3)
 *
 * The stamp is written **before** the increment is computed, in the middle of the
 * read-modify-write of the tick. Two globals interleaved in four instructions.
 *
 * ## THE RESET IS A BRANCH-LIKELY WHOSE DELAY SLOT IS THE ENTIRE BODY
 *
 *     bnezl $8,0x474acc
 *     sw    $0,0($3)           ; runs only when reset is nonzero
 *
 * The branch target is the next instruction, so the `bnezl` exists purely to
 * conditionalise its own delay slot. Written as an `if`, it is one instruction.
 *
 * ## THREE MODES, AND MODE 1'S COUNTER LOAD LIVES IN THE DISPATCH'S DELAY SLOT
 *
 *   | mode | t |
 *   |---|---|
 *   | 0 | triangle: `tick % (2*period)`, rising then falling over `period` |
 *   | 1 | `cos(pi * (tick % period) / period) ^ 4` |
 *   | other | `0.5f` |
 *
 *     beql $9,$2,sine
 *     lw   $3,0($3)            ; the tick, annulled unless mode == 1
 *
 * The triangle path reloads the same word itself at 0x474ae4.
 *
 * ## THE FOURTH POWER IS TWO SQUARINGS, THE SECOND IN A DELAY SLOT
 *
 *     jal   0x4524a8           ; vaFastCosf
 *     mul.s $f12,$f12,$f1      ; delay slot: t * pi
 *     mul.s $f12,$f0,$f0       ; cos^2
 *     beqz  $0,join
 *     mul.s $f12,$f12,$f12     ; delay slot: cos^4
 *
 * `0x40490fda` is `pi`, not `2*pi`, so the sine mode sweeps a half period. Raising to
 * the fourth power sharpens the pulse and, incidentally, makes it non-negative -- the
 * lerp parameter never goes below zero even though `cos` does.
 *
 * ## THE TRIANGLE'S FALLING ARM SUBTRACTS *BEFORE* DIVIDING
 *
 *     slt  $3,$2,$6            ; phase < period -> rising
 *     bnez $3,rising
 *     subu $2,$2,$6            ; delay slot: runs on BOTH arms
 *     ... 1.0f - (float)(phase - period) / period
 *   rising: (float)phase / period      <- uses the UNSUBTRACTED $2? No:
 *
 * `$2` has already been decremented by `period` in the delay slot when the rising arm
 * runs. The rising arm converts `$2` at 0x474b30 -- which is `phase - period`, a
 * negative number for a phase below `period`. Reproduce the subtraction on both arms;
 * moving it inside the falling branch changes the rising arm's value.
 *
 * ## THE LERP ARGUMENTS ARE SWAPPED RELATIVE TO THIS FUNCTION'S OWN
 *
 *     daddu $4,$16,$0          ; $16 = this function's SECOND argument
 *     jal   0x453028
 *     daddu $5,$17,$0          ; $17 = the FIRST
 *
 * so `guiBuildPulsedLerpColor(a, b, ...)` calls `vaColorLerpFunc(b, a, t)`. At `t = 0`
 * the result is `b`, not `a`.
 */
unsigned int guiBuildPulsedLerpColor_Metropolis(unsigned int colorA, unsigned int colorB,
                                                int period, int slot, int reset, int mode)
{
    float t;

    if (g_guiPulseStamp[slot] != g_guiFrameCounter) {
        g_guiPulseStamp[slot] = g_guiFrameCounter;
        g_guiPulseTick[slot] = g_guiPulseTick[slot] + 1;
    }
    if (reset != 0) {
        g_guiPulseTick[slot] = 0;
    }

    if (mode == 0) {
        int phase = g_guiPulseTick[slot] % (period * 2);
        int shifted = phase - period;          /* computed on both arms */

        if (phase < period) {
            t = (float)shifted / (float)period;
        } else {
            t = 1.0f - (float)shifted / (float)period;
        }
    } else if (mode == 1) {
        float c = vaFastCosf_Metropolis(
            (float)(g_guiPulseTick[slot] % period) / (float)period * 3.14159274f);

        t = (c * c) * (c * c);
    } else {
        t = 0.5f;
    }
    return vaColorLerpFunc_Metropolis(colorB, colorA, t);   /* swapped */
}

/* guiTextWidgetFormatString_Metropolis  0x4c7640  352 bytes / 88 instructions
 * name     : TSV name retained.
 * contract : (void *map, int player, int messageId, int arg, int maxWidth) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x120048` is below the overlay base and named for its call shape.
 *
 * ## IT IS `guiTextWidgetCopyString` WITH THREE DIFFERENCES
 *
 *   | | CopyString 0x4c77d8 | FormatString 0x4c7640 |
 *   |---|---|---|
 *   | text source | `strncpyLike(dst, src, 254)` | `sprintfLike(dst, msgString, arg)` |
 *   | default width | 180 | **120** |
 *   | tail call | `SetMultilineText` | `SetText` |
 *
 * Everything else -- the `nor`/`movn` sentinel test, the `player * 560` computed twice,
 * the split-screen scaling, the `trunc`/`cvt` round trip, the mode flip -- is the same
 * code. Two near-identical 300-plus-byte functions; written out separately, per the
 * house rule.
 *
 * **The `sprintf` has no length bound at all.** `CopyString` at least caps at 254;
 * this one formats straight into the widget's inline buffer.
 *
 * ## IT PINS `guiTextBracketWidgetSetText`'s TWO OPAQUE ARGUMENTS
 *
 *     daddu $5,$20,$0          ; mode: 1 single-player, 0 split
 *     daddu $6,$18,$0          ; the resolved max width
 *
 * So `SetText`'s `mode` selects the *font*: 1 takes the `fontGetTextWidth*` path and
 * 0 takes `font1GetTextWidthUnitScale`. Single-player uses one font, split-screen the
 * other. And `SetText`'s `+0x198` is the layout width, defaulting to 120 here and 180
 * through `CopyString`.
 *
 * ## THE MODE IS SET TO 1 IN A `jal` DELAY SLOT, THIRTY INSTRUCTIONS EARLY
 *
 *     jal   0x45b988
 *     addiu $20,$0,1
 *
 * and cleared to 0 only inside the split-screen block. `$20` survives two calls in a
 * callee-saved register to reach the tail.
 */
void guiTextWidgetFormatString_Metropolis(void *map, int player, int messageId,
                                          int arg, int maxWidth)
{
    char *m = (char *)map;
    int width = (maxWidth == -1) ? 120 : maxWidth;   /* movn */
    float x = 255.0f;
    float y = 135.0f;
    int mode = 1;
    void *format;
    int n;

    format = vaUiMsgStringFunc_Metropolis(messageId);
    sprintfLike(m + player * MM_STRIDE + MM_TEXT_BASE, (const char *)format, arg);

    n = *g_playerCountPtr;
    if (n >= 2) {
        x = (float)(int)((255.0f / g_guiViewWidthTable[0]) * g_guiViewWidthTable[n - 1]);
        y = (float)(int)((135.0f / g_guiViewHeightTable[0]) * g_guiViewHeightTable[n - 1]);
        mode = 0;
    }

    guiTextBracketWidgetSetText_Metropolis(m + player * MM_STRIDE + MM_WIDGET_BASE,
                                           mode, width, x, y);
}
