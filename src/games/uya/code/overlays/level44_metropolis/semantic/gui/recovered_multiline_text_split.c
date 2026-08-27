/* Recovered text-bracket widget multi-line split and measure (Task 18,
 * gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define W_CH_POSITION 0x000
#define W_CH_SCALE    0x004
#define W_TEXT        0x088   /* 136 -- the inline buffer, DESTROYED by this function */
#define W_BYTE187     0x187   /* 391 */
#define W_LINECOUNT   0x190   /* 400 */
#define W_MAXWIDTH    0x198   /* 408 */
#define W_MODE        0x1a4   /* 420 */
#define W_TEXTWIDTH   0x1b4   /* 436 */
#define W_LINES       0x1b8   /* 440 -- 30 pointers, 120 bytes */

#define LINE_SEPARATOR 1
#define SCAN_LIMIT     255

extern int *g_playerCountPtr;         /* **0x2412a0 */
extern float g_guiViewHeightTable[];  /* 0x2412d0 */

extern void memFillLike(void *dst, int value, int size);                    /* 0x11d534 */
extern int fontGetTextWidthUnitScale_Metropolis(const void *t, int slot);   /* 0x4560e0 */
extern int font1GetTextWidthUnitScale_Metropolis(const void *t, int slot);  /* 0x456128 */
extern int fontGetTextWidthScaled_Metropolis(const void *t, int slot, float s);

/* guiTextBracketWidgetSetMultilineText_Metropolis  0x4c6b98  784 bytes / 196 instructions
 * name     : TSV name retained.
 * contract : (void *widget, int mode, int maxWidth, float x, float y) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0x187` and `+0x198` are written and not read here; their meaning comes
 *            from `guiTextBracketWidgetSetText`, which writes the same two fields.
 *
 * ## IT DESTROYS THE SOURCE TEXT IN PLACE
 *
 *     sb $0,0($4)              ; the separator byte in widget->+0x88, overwritten
 *
 * Every separator (byte value **1**) in the widget's own inline buffer is replaced with
 * a NUL, and the line-pointer array at `+0x1b8` is filled with pointers *into* that
 * buffer. So after this call the buffer is a run of NUL-terminated lines and the
 * original string is unrecoverable. Calling it twice on the same widget finds no
 * separators the second time.
 *
 * `guiTextWidgetCopyString` (batch 18) writes that buffer with a 254-byte `strncpy`
 * immediately before calling here, which is why the destruction is safe in practice --
 * and why the scan limit below is 255.
 *
 * ## THE MEASURED STRING IS A STACK COPY, NOT THE LINE ITSELF
 *
 *     addu $2,$29,$20 / sb $3,0($2)      ; every non-separator byte
 *     addu $2,$29,$20 / sb $0,0($2)      ; NUL when a separator arrives
 *
 * A 256-byte scratch buffer at the top of the frame accumulates the current line and is
 * what gets passed to the font measurement. `$20` is the write cursor and is reset to 0
 * at 0x4c6d08 -- **on the join path, not in the separator arm** -- so a mode that skips
 * measuring still resets the cursor.
 *
 * ## THE THREE-WAY FONT DISPATCH APPEARS THREE TIMES, WRITTEN OUT IN FULL
 *
 *   | mode | width via |
 *   |---|---|
 *   | 0 | `font1GetTextWidthUnitScale` |
 *   | 1, 1 player | `fontGetTextWidthUnitScale` |
 *   | 1, 2+ players | `fontGetTextWidthScaled(.., viewHeight[n-1] / viewHeight[0])` |
 *   | >= 2, or < 0 | no measurement at all |
 *
 * The identical ~20-instruction block occurs at 0x4c6cac, 0x4c6d80 and 0x4c6e0c --
 * once per separator inside the loop, once for the no-separator case, once for the
 * trailing segment. Three copies, not a helper. This is the same dispatch
 * `guiTextBracketWidgetSetText` carries as a fourth copy.
 *
 * ## THE TWO TAIL PATHS DIFFER IN WHETHER THEY MAX OR OVERWRITE
 *
 *     beqz $21,trailing        ; $21 == 0 means at least one separator was seen
 *   no_separator: ... sw $2,436($17)          ; STORES the measured width
 *   trailing:     ... movn $2,$18,$3 / sw $2,436($17)   ; MAXES it in
 *
 * `$21` starts at 1 and is cleared in the separator arm, so it is a "never split" flag.
 * When the text has no separator the measured width is written directly; when it does,
 * the trailing segment after the last separator is folded in with a maximum. The two
 * paths are otherwise the same code, written out twice.
 *
 * ## BOTH MAXIMA ARE `movn`, THE OPPOSITE POLARITY TO EVERY `movz` IN THIS CLUSTER
 *
 *     slt  $2,$3,$18
 *     movn $3,$18,$2           ; writes when `current < candidate` is TRUE
 *
 * At 0x4c6d10 and 0x4c6e6c. `movn` writes on **nonzero**, so these really are maxima --
 * unlike the five `movz` clamps elsewhere in this cluster, which write when the compare
 * fails. Check which instruction you are looking at before assigning a sense.
 *
 * ## THE FIRST LINE POINTER IS PLACED BEFORE THE EMPTY-TEXT TEST
 *
 *     lw    $3,400($17) / addiu $3,$3,-1 / sll $3,$3,0x2 / addu $16,$16,$3
 *     addiu $4,$17,136 / sw $4,0($16)
 *     lbu   $2,136($17) / beqz $2,tail
 *
 * `+0x190` is 1 at that point, so the index is 0 and the store lands at `+0x1b8`. An
 * empty string still gets a line count of 1 and a valid pointer to its own NUL.
 *
 * ## THE SCAN BOUND IS 255 AND THE LINE ARRAY HOLDS 30
 *
 * `slti $2,$19,255` bounds the character scan, and `memFillLike(widget + 440, 0, 120)`
 * clears exactly 30 pointers. **Nothing bounds the line count against 30.** A string of
 * 255 alternating separators would write 127 pointers, 97 of them past the array.
 * Reproduce it.
 *
 * ## THE ALPHA IS FORCED TO 1.0f BY THE SECOND-TO-LAST INSTRUCTION
 *
 *     lw   $2,4($17)
 *     lui  $1,0x3f80 / mtc1 $1,$f0
 *     ... seven `ld` restores ...
 *     swc1 $f0,0($2)
 *
 * The channel pointer is loaded before the restores and the store issued after them,
 * with only the `jr` delay slot behind it. Two of the tail branches carry that same
 * `lw $2,4($17)` in their own delay slots (`beqzl`/`bnezl` at 0x4c6d5c and 0x4c6d64),
 * so it is issued from three different instructions depending on the path.
 */
void guiTextBracketWidgetSetMultilineText_Metropolis(void *widget, int mode,
                                                     int maxWidth, float x, float y)
{
    char *w = (char *)widget;
    char scratch[256];
    char *next;
    int cursor = 0;
    int i = 0;
    int neverSplit = 1;
    int width = 1;

    (*(float **)(w + W_CH_POSITION))[0] = x;
    (*(float **)(w + W_CH_POSITION))[1] = y;
    *(int *)(w + W_MAXWIDTH) = maxWidth;
    *(int *)(w + W_MODE) = mode;
    w[W_BYTE187] = 0;
    *(int *)(w + W_LINECOUNT) = 1;
    memFillLike(scratch, 0, 256);
    memFillLike(w + W_LINES, 0, 120);
    *(int *)(w + W_TEXTWIDTH) = 0;

    *(char **)(w + W_LINES + (*(int *)(w + W_LINECOUNT) - 1) * 4) = w + W_TEXT;

    next = w + W_TEXT + 1;
    if (w[W_TEXT] != 0) {
        do {
            char *p = w + W_TEXT + i;
            unsigned char c = (unsigned char)*p;

            if (c == LINE_SEPARATOR) {
                scratch[cursor] = 0;
                *p = 0;                        /* the source is destroyed here */
                neverSplit = 0;
                *(char **)(w + W_LINES + *(int *)(w + W_LINECOUNT) * 4) = next;
                *(int *)(w + W_LINECOUNT) = *(int *)(w + W_LINECOUNT) + 1;

                if (mode == 1) {
                    if (*g_playerCountPtr < 2) {
                        width = fontGetTextWidthUnitScale_Metropolis(scratch, -1);
                    } else {
                        width = fontGetTextWidthScaled_Metropolis(scratch, -1,
                            g_guiViewHeightTable[*g_playerCountPtr - 1]
                                / g_guiViewHeightTable[0]);
                    }
                } else if (mode == 0) {
                    width = font1GetTextWidthUnitScale_Metropolis(scratch, -1);
                }
                cursor = 0;
                if (*(int *)(w + W_TEXTWIDTH) < width) {
                    *(int *)(w + W_TEXTWIDTH) = width;      /* movn */
                }
            } else {
                scratch[cursor] = (char)c;
                cursor++;
            }
            i++;
            next++;
        } while (i < SCAN_LIMIT && w[W_TEXT + i] != 0);
    }

    if (neverSplit) {
        if (mode == 1) {
            if (*g_playerCountPtr < 2) {
                *(int *)(w + W_TEXTWIDTH) =
                    fontGetTextWidthUnitScale_Metropolis(scratch, -1);
            } else {
                *(int *)(w + W_TEXTWIDTH) = fontGetTextWidthScaled_Metropolis(
                    scratch, -1, g_guiViewHeightTable[*g_playerCountPtr - 1]
                                     / g_guiViewHeightTable[0]);
            }
        } else if (mode == 0) {
            *(int *)(w + W_TEXTWIDTH) =
                font1GetTextWidthUnitScale_Metropolis(scratch, -1);
        }
    } else {
        if (mode == 1) {
            if (*g_playerCountPtr < 2) {
                width = fontGetTextWidthUnitScale_Metropolis(scratch, -1);
            } else {
                width = fontGetTextWidthScaled_Metropolis(scratch, -1,
                    g_guiViewHeightTable[*g_playerCountPtr - 1]
                        / g_guiViewHeightTable[0]);
            }
        } else if (mode == 0) {
            width = font1GetTextWidthUnitScale_Metropolis(scratch, -1);
        }
        if (*(int *)(w + W_TEXTWIDTH) < width) {
            *(int *)(w + W_TEXTWIDTH) = width;              /* movn */
        }
    }

    **(float **)(w + W_CH_SCALE) = 1.0f;
}
