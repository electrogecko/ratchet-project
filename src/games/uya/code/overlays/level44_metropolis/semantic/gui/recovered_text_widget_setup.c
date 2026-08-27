/* Recovered text-bracket widget text assignment and the string-copy entry point
 * (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define W_CH_POSITION 0x000
#define W_CH_ALPHA    0x004
#define W_TEXT        0x088   /* 136 -- the inline text buffer */
#define W_BYTE187     0x187   /* 391 */
#define W_FLAG190     0x190   /* 400 */
#define W_WORD198     0x198   /* 408 */
#define W_MODE        0x1a4   /* 420 */
#define W_TEXTWIDTH   0x1b4   /* 436 */
#define W_TEXTPTR     0x1b8   /* 440 -- always set to W_TEXT */

#define MM_WIDGET_BASE  17888
#define MM_TEXT_BASE    18024   /* == MM_WIDGET_BASE + W_TEXT */
#define MM_STRIDE         560

extern int *g_playerCountPtr;        /* **0x2412a0 */
extern float g_guiViewWidthTable[];  /* 0x2412c0 -- indexed by playerCount-1 */
extern float g_guiViewHeightTable[]; /* 0x2412d0 -- likewise */

extern int fontGetTextWidthUnitScale_Metropolis(const void *text, int slot);   /* 0x4560e0 */
extern int font1GetTextWidthUnitScale_Metropolis(const void *text, int slot);  /* 0x456128 */
extern int fontGetTextWidthScaled_Metropolis(const void *text, int slot,
                                             float scale);                    /* 0x456198 */
extern char *strncpyLike(char *dst, const char *src, int max);                /* 0x120d28 */
extern void guiTextBracketWidgetSetMultilineText_Metropolis(void *widget, int mode,
                                                            int maxLen, float x,
                                                            float y);         /* 0x4c6b98 */

/* guiTextBracketWidgetSetText_Metropolis  0x4c6ab0  228 bytes / 57 instructions
 * name     : TSV name retained.
 * contract : (void *widget, int mode, int word198, float x, float y) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0x198` is stored and not read in this batch. The three width helpers
 *            are named from the TSV and their contracts are not read here.
 *
 * ## THE MODE SELECTS ONE OF THREE *DIFFERENT WIDTH FUNCTIONS*
 *
 *   | mode | width via |
 *   |---|---|
 *   | 0 | `font1GetTextWidthUnitScale(text, -1)` |
 *   | 1, 1 player | `fontGetTextWidthUnitScale(text, -1)` |
 *   | 1, 2+ players | `fontGetTextWidthScaled(text, -1, viewHeight[n-1] / viewHeight[0])` |
 *   | >= 2 | none -- `+0x1b4` is left as it was |
 *   | < 0 | none |
 *
 * Three separate callees, not one with a flag. The negative-mode path is reachable
 * only because the dispatch is `== 1`, then `< 2`, then `!= 0` -- which leaves
 * negative modes falling through the `bnezl` to the tail.
 *
 * ## THE MODE IS STORED IN THE FIRST DISPATCH BRANCH'S DELAY SLOT
 *
 *     beq $5,$4,mode1
 *     sw  $5,420($16)          ; ordinary beq -- stored on every path
 *
 * so `+0x1a4` always receives the raw mode, including the modes that do no work.
 *
 * ## THE SPLIT-SCREEN SCALE IS A RATIO OF TWO ENTRIES OF ONE TABLE
 *
 *     lwc1 $f0,4816($1)        ; table[0]
 *     ... addu $2,$2,$3 ; lwc1 $f12,0($2)   ; table[playerCount-1]
 *     div.s $f12,$f12,$f0
 *
 * `table[0]` is loaded through a bare `lui`+`lwc1` pair while `table[n-1]` needs the
 * index arithmetic -- two different addressing forms for the same array in four
 * instructions.
 *
 * ## `+0x190 = 1` AND ALPHA `= 1.0f` HAPPEN ON EVERY PATH INCLUDING THE NO-OP MODES
 *
 * `$3` is set to 1 in the `beqz`'s delay slot at 0x4c6af4 *and* again at 0x4c6b6c, so
 * both dispatch skips arrive at the tail with it already set. The alpha store is the
 * last instruction before the `jr`, through a pointer loaded at 0x4c6b70.
 *
 * ## THE TEXT POINTER FIELD IS SET TO THE WIDGET'S OWN INLINE BUFFER
 *
 * `+0x1b8 = widget + 0x88`, computed once into `$7` at the top and reused as the
 * argument to all three width helpers. `guiTextWidgetCopyString` writes the string
 * into that same buffer through the memory map, at `+18024 = +17888 + 0x88` -- which
 * is the cross-check that `+0x88` is the buffer and not a pointer field.
 */
void guiTextBracketWidgetSetText_Metropolis(void *widget, int mode, int word198,
                                            float x, float y)
{
    char *w = (char *)widget;
    char *text = w + W_TEXT;

    (*(float **)(w + W_CH_POSITION))[0] = x;
    (*(float **)(w + W_CH_POSITION))[1] = y;
    *(int *)(w + W_WORD198) = word198;
    w[W_BYTE187] = 0;
    *(char **)(w + W_TEXTPTR) = text;
    *(int *)(w + W_MODE) = mode;          /* delay slot: stored on every path */

    if (mode == 1) {
        int n = *g_playerCountPtr;

        if (n < 2) {
            *(int *)(w + W_TEXTWIDTH) = fontGetTextWidthUnitScale_Metropolis(text, -1);
        } else {
            *(int *)(w + W_TEXTWIDTH) = fontGetTextWidthScaled_Metropolis(
                text, -1, g_guiViewHeightTable[n - 1] / g_guiViewHeightTable[0]);
        }
    } else if (mode == 0) {
        *(int *)(w + W_TEXTWIDTH) = font1GetTextWidthUnitScale_Metropolis(text, -1);
    }
    /* modes >= 2 and modes < 0 leave +0x1b4 alone */

    *(int *)(w + W_FLAG190) = 1;
    *(*(float **)(w + W_CH_ALPHA)) = 1.0f;
}

/* guiTextWidgetCopyString_Metropolis  0x4c77d8  304 bytes / 76 instructions
 * name     : TSV name retained.
 * contract : (void *map, int player, const char *src, int maxLen) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x120d28` is below the overlay base; it is called `(dst, src, 254)` and
 *            named for that shape. The two float tables have no writer in this batch.
 *
 * ## THE COPY LIMIT AND THE FORWARDED LIMIT ARE DIFFERENT NUMBERS
 *
 *     addiu $6,$0,254          ; the copy's own bound -- a fixed 254
 *     addiu $16,$0,180
 *     nor   $2,$0,$7           ; $2 = ~maxLen
 *     movn  $16,$7,$2          ; WRITES WHEN ~maxLen IS NONZERO, i.e. maxLen != -1
 *
 * The string is always copied with a limit of **254**, regardless of `maxLen`.
 * `maxLen` (or 180 when it is -1) is only forwarded to
 * `guiTextBracketWidgetSetMultilineText` as a *layout* width. Conflating the two
 * either truncates the copy or unbounds it.
 *
 * `nor $2,$0,$7` is `~maxLen`, so the sentinel test is "is it -1" written as "is the
 * complement nonzero" -- and `movn` writes on nonzero, which is the opposite polarity
 * to every `movz` elsewhere in this cluster. Check which one you are looking at.
 *
 * ## THE DESTINATION IS THE WIDGET'S INLINE BUFFER, REACHED THROUGH A DIFFERENT BASE
 *
 *     mult $2,$17,$19          ; player * 560
 *     addu $4,$2,$18
 *     addiu $4,$4,18024        ; the text buffer
 *     ...
 *     mult $4,$17,$19          ; player * 560, AGAIN
 *     addiu $4,$4,17888        ; the widget
 *
 * Two independent `mult` of the same product, one for the buffer and one for the
 * widget, 40 instructions apart -- and `18024 - 17888 = 136`, the widget's `+0x88`
 * inline buffer. The compiler did not common the multiply because `$f20`/`$f21` are
 * clobbered in between.
 *
 * ## THE SCREEN-SCALED POSITION IS TRUNCATED AND CONVERTED STRAIGHT BACK TO FLOAT
 *
 *     trunc.w.s $f0,$f2 / mfc1 $2,$f0 / mtc1 $2,$f20 / cvt.s.w $f20,$f20
 *
 * Both lanes make a round trip through an integer purely to floor them. `trunc.w.s`
 * truncates toward zero, so this is not `floorf` for negative values -- and the value
 * comes back as a float for the call.
 *
 * The constants are `255.0f` and `135.0f`, divided by `table[0]` and multiplied by
 * `table[playerCount-1]`, from **two** parallel tables at `0x2412c0` and `0x2412d0`.
 * `guiTextBracketWidgetSetText` uses only the second of the two.
 *
 * ## WITH ONE PLAYER THE POSITION IS 255.0 / 135.0 AND THE MODE FLIPS
 *
 *     bnez $2,skip
 *     addiu $5,$0,1            ; delay slot: mode 1 for the single-player path
 *   ... split path ... daddu $5,$0,$0     ; mode 0 otherwise
 *
 * `$f20`/`$f21` keep their raw `255.0f`/`135.0f` when the scaling block is skipped, so
 * the single-player case passes the unscaled constants **and** a different mode.
 */
void guiTextWidgetCopyString_Metropolis(void *map, int player, const char *src,
                                        int maxLen)
{
    char *m = (char *)map;
    int layoutWidth = (maxLen == -1) ? 180 : maxLen;   /* movn */
    float x = 255.0f;
    float y = 135.0f;
    int mode = 1;
    int n;

    strncpyLike(m + player * MM_STRIDE + MM_TEXT_BASE, src, 254);

    n = *g_playerCountPtr;
    if (n >= 2) {
        x = (float)(int)((255.0f / g_guiViewWidthTable[0]) * g_guiViewWidthTable[n - 1]);
        y = (float)(int)((135.0f / g_guiViewHeightTable[0]) * g_guiViewHeightTable[n - 1]);
        mode = 0;
    }

    guiTextBracketWidgetSetMultilineText_Metropolis(
        m + player * MM_STRIDE + MM_WIDGET_BASE, mode, layoutWidth, x, y);
}
