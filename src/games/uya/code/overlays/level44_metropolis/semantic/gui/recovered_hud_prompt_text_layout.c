/* Recovered HUD prompt text window layout and draw (Task 18, gui/hud/matchHud
 * cluster -- not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

/* The text-window record the caller supplies in `$5`. */
#define TW_X        0x00   /* halfword */
#define TW_X2       0x02
#define TW_LEFT     0x08   /* signed halfword */
#define TW_TOP      0x0a
#define TW_HEIGHT   0x0c   /* halfword, halved when used */
#define TW_WIDTH    0x0e
#define TW_FLAGS    0x12   /* halfword; saved at entry and restored at exit */
#define TW_PAD18    0x18
#define TW_PAD1A    0x1a

extern int g_screenHeight;                 /* 0x240484 */
extern unsigned char g_promptFmt[];        /* 0x245568 .. 0x245610, seven variants */

extern int sprintfLike(char *d, const char *f, ...);                     /* 0x120048 */
extern void fontPrintWindowPlain_0x456780(void *win, void *a, char *text, void *b);
extern void fontPrintWindowScaled_0x454db0(void *win, void *a, char *text, void *b,
                                           unsigned int sentinel, float sx, float sy);
extern void fontPrintWindowAlt_0x456808(void *win, void *a, char *text, void *b);
extern void renderFillScreenBand_0x44dea8(int left, int bottom, int right, int top,
                                          int alpha, unsigned int color);
extern void guiDrawHudBracketCorners_Metropolis(void *objects, int colorHi, int colorLo,
                                                float top, float bottom, float left,
                                                float right);

/* guiRenderHudPromptTextLayout_Metropolis  0x4c6ea8  1120 bytes / 280 instructions
 * name     : TSV name retained.
 * contract : (void *objects, void *window, void *fontA, void *fontArg, int mode,
 *             int measureOnly, void *fontB, int flagB, ... three stack words)
 *            -> void
 * confidence: medium
 * matchable: NO -- `lq` / `sq`
 * risks    : the three `0x45`-range print routines and `0x44dea8` are outside this
 *            task's scope; their argument roles come from what is marshalled. The
 *            seven format strings are not decoded.
 *
 * ## THE `lq`/`sq` ARE THE PROLOGUE ITSELF, NOT A DATA COPY
 *
 *     sq $16,528($29) / sq $20,592($29) / ... / sq $31,672($29)
 *     ...
 *     lq $16,528($29) / ... / lq $31,672($29)
 *
 * Ten callee-saved registers spilled and restored as **128-bit quadwords**. That is
 * what makes this function unmatchable -- not an unaligned copy or an MMI operation,
 * but the register save/restore convention itself. Nothing in portable C selects it.
 *
 * `hudTextureDrawFrameQuadColored` (batch 24) uses `lq`/`sq` for a data move;
 * `guiEmitAnimDrawPackets` is the third and still open. Two different reasons, one
 * instruction pair.
 *
 * ## THE FLAGS HALFWORD IS SAVED SIGN-EXTENDED AND RESTORED AS A HALFWORD
 *
 *     lh $2,18($20) / sw $2,512($29)        ; signed load, word store
 *     ... four separate read-modify-writes of the same field ...
 *     lw $2,512($29) / sh $2,18($20)        ; word load, halfword store
 *
 * The round trip through a 32-bit frame slot is sign-extended on the way in and
 * truncated on the way out, so it is lossless -- but the intermediate value in the
 * frame is not the same bit pattern as the field. Between save and restore the field
 * is ORed with 3, ORed with 4, ANDed with `0xfffb`, and ORed with `0x20`, each with its
 * own `lhu`/`sh` pair.
 *
 * ## SEVEN FORMAT STRINGS SELECTED BY A FOUR-WAY FLAG CASCADE
 *
 *     beqz $3,plain            ; stack word A
 *     beqz $10,...             ; stack word B
 *     beqz $2,...              ; stack byte C
 *     beqz $11,...             ; register flag
 *
 * `0x245568`, `0x245578`, `0x245588`, `0x2455c0`, `0x2455f8`, `0x245600`, `0x245610`.
 * Each arm marshals a different subset of `{argA, argB, 1}` into `$6`-`$10`, so the
 * variadic argument *count* differs per format -- four, five or six lanes. Reading one
 * arm and generalising gets the others' argument lists wrong.
 *
 * Every arm ends `beqz $0,0x4c7020` with `lhu $2,18($20)` in its delay slot, so the
 * flags reload for the `| 4` is duplicated **seven times**.
 *
 * ## THE THREE-WAY MODE DISPATCH APPEARS THREE TIMES, IDENTICALLY
 *
 *   | mode | callee |
 *   |---|---|
 *   | 0 | `0x456780(window, fontA, text, fontB)` |
 *   | 1 | `0x454db0(window, fontA, text, fontB, 0x80000000, 1.0f, 1.0f)` |
 *   | 2 | `0x456808(window, fontA, text, fontB)` |
 *   | other | nothing |
 *
 * At 0x4c7028, 0x4c70f4 and 0x4c723c -- before the geometry pass, after it, and after
 * the bracket draw. Same three callees, same four arguments, ~25 instructions each.
 * The `0x80000000` sentinel is built `dli`/`dsll` (low half zero, so no `ori`) in two
 * of the three copies and the third is identical.
 *
 * ## THE VERTICAL CENTRING USES A `>> 17` TO HALVE A SIGN-EXTENDED HALFWORD
 *
 *     lhu $4,14($20) / sll $3,$4,0x10
 *     sra $5,$3,0x10           ; sign-extend
 *     sra $3,$3,0x11           ; sign-extend AND halve, in one shift
 *     subu $2,$2,$5 / sra $2,$2,0x1
 *
 * `>> 17` on the left-shifted halfword is `(short)value / 2` with a single instruction.
 * The screen height is halved separately with `>> 1` -- an arithmetic shift, so it
 * rounds toward negative infinity, unlike the `(x + (x>>>31)) >> 1` idiom
 * `matchHudDrawEndStateMessageCallback` uses for the same global. Two different
 * roundings of the same value in one cluster.
 *
 * ## THE BAND AND THE BRACKET SHARE FOUR EDGES AND DISAGREE ON ARGUMENT ORDER
 *
 *     jal 0x44dea8 with ($16, $18, $17, $19, 96, 0x600e5092)
 *     jal 0x4c7308 with ($30, 96, 0x332299de, (float)$16, (float)$18,
 *                        (float)$17, (float)$19)
 *
 * The same four integers, converted for the second call. `guiDrawHudBracketCorners`
 * (batch 35) declares them `(top, bottom, left, right)`; the band takes them in the
 * order they were computed. Both are transcribed as marshalled rather than reconciled.
 *
 * `0x600e5092` is the word `guiTextBracketWidgetCtor` writes into the widget's `+0x08`
 * cell (batch 27) and `0x332299de` is the bracket colour from batches 27, 35 and 36.
 *
 * ## THE PADDING IS ASYMMETRIC: 10 HORIZONTAL, 5 VERTICAL
 *
 *     addiu $3,$3,10 / addiu $2,$2,5
 *     addu $19,$17,$3 / addu $18,$16,$2
 *     subu $16,$16,$2 / subu $17,$17,$3
 *
 * Half the width plus 10 and half the height plus 5, expanded symmetrically about the
 * window's left/top. The subtractions come **after** the additions and reuse the same
 * registers, so `$16`/`$17` hold the low edges and `$18`/`$19` the high ones.
 */
void guiRenderHudPromptTextLayout_Metropolis(void *objects, void *window, void *fontA,
                                             void *fontArg, int mode, int measureOnly,
                                             void *fontB, int flagB,
                                             int argA, int argB, int flagC)
{
    char text[512];
    char *w = (char *)window;
    int savedFlags = *(short *)(w + TW_FLAGS);
    int halfW, halfH, left, top, right, bottom;
    int i;

    *(unsigned short *)(w + TW_FLAGS) = (unsigned short)(savedFlags | 3);

    if (argA == 0) {
        sprintfLike(text, (const char *)(g_promptFmt + 0x0a8));       /* 0x245610 */
    } else if (argB != 0) {
        if (flagC != 0) {
            if (flagB != 0) {
                sprintfLike(text, (const char *)(g_promptFmt + 0x000), fontArg, 1,
                            argA, 1);                                  /* 0x245568 */
            } else {
                sprintfLike(text, (const char *)(g_promptFmt + 0x010), fontArg, 1, 1,
                            argA, argB);                               /* 0x245578 */
            }
        } else if (flagB != 0) {
            sprintfLike(text, (const char *)(g_promptFmt + 0x020), fontArg, 1, argA,
                        argB);                                         /* 0x245588 */
        } else {
            sprintfLike(text, (const char *)(g_promptFmt + 0x058), fontArg, 1, argA);
        }                                                              /* 0x2455c0 */
    } else if (flagB != 0) {
        sprintfLike(text, (const char *)(g_promptFmt + 0x090), fontArg, 1, argA);
    } else {                                                           /* 0x2455f8 */
        sprintfLike(text, (const char *)(g_promptFmt + 0x098), fontArg, 1, argA);
    }                                                                  /* 0x245600 */

    *(unsigned short *)(w + TW_FLAGS) =
        (unsigned short)(*(unsigned short *)(w + TW_FLAGS) | 4);

    /* Three identical dispatches; retail emits all three in full. */
    for (i = 0; i < 1; i++) {
        if (mode == 1) {
            fontPrintWindowScaled_0x454db0(window, fontA, text, fontB, 0x80000000u,
                                           1.0f, 1.0f);
        } else if (mode == 0) {
            fontPrintWindowPlain_0x456780(window, fontA, text, fontB);
        } else if (mode == 2) {
            fontPrintWindowAlt_0x456808(window, fontA, text, fontB);
        }
    }

    if (measureOnly != 0) {
        int h = *(unsigned short *)(w + TW_WIDTH);
        int centre = (g_screenHeight - (short)h) >> 1;

        *(short *)(w + TW_X2) = (short)(centre + h);
        *(short *)(w + TW_TOP) = (short)(centre + (((int)h << 16) >> 17));
        *(short *)(w + TW_X) = (short)centre;
    }

    if (mode == 1) {
        fontPrintWindowScaled_0x454db0(window, fontA, text, fontB, 0x80000000u,
                                       1.0f, 1.0f);
    } else if (mode == 0) {
        fontPrintWindowPlain_0x456780(window, fontA, text, fontB);
    } else if (mode == 2) {
        fontPrintWindowAlt_0x456808(window, fontA, text, fontB);
    }

    halfW = ((((int)*(unsigned short *)(w + TW_HEIGHT)) << 16) >> 17) + 10;
    halfH = ((((int)*(unsigned short *)(w + TW_WIDTH)) << 16) >> 17) + 5;
    left = *(short *)(w + TW_LEFT);
    top = *(short *)(w + TW_TOP);
    right = left + halfW;
    bottom = top + halfH;
    top = top - halfH;
    left = left - halfW;

    *(unsigned short *)(w + TW_FLAGS) =
        (unsigned short)(*(unsigned short *)(w + TW_FLAGS) & 0xfffb);

    renderFillScreenBand_0x44dea8(left, bottom, top, right, 96, 0x600e5092u);
    guiDrawHudBracketCorners_Metropolis(objects, 96, 0x332299de,
                                        (float)left, (float)bottom,
                                        (float)top, (float)right);

    *(short *)(w + TW_PAD1A) = 2;
    *(short *)(w + TW_PAD18) = 2;
    *(unsigned short *)(w + TW_FLAGS) =
        (unsigned short)(*(unsigned short *)(w + TW_FLAGS) | 0x20);

    if (mode == 1) {
        fontPrintWindowScaled_0x454db0(window, fontA, text, fontB, 0x80000000u,
                                       1.0f, 1.0f);
    } else if (mode == 0) {
        fontPrintWindowPlain_0x456780(window, fontA, text, fontB);
    } else if (mode == 2) {
        fontPrintWindowAlt_0x456808(window, fontA, text, fontB);
    }

    *(short *)(w + TW_FLAGS) = (short)savedFlags;
}
