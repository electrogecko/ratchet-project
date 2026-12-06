/* Timed level-message selection and drawing (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *g_renderTimedMessageTable_Metropolis;              /* 0x2591cc */
extern int g_renderTimedMessageFrame_Metropolis;                         /* 0x2591b4 */
extern unsigned char g_renderLanguageId_Metropolis;                      /* 0x1a5a47 */
extern unsigned char g_renderAllowPlainLevelMessages_Metropolis;         /* 0x1a5996 */
extern unsigned char g_renderWideLayoutEnabled_Metropolis;               /* 0x1a5a3d */
extern int g_renderViewportHeight_Metropolis;                            /* 0x240484 */
extern void fontSetWindow_Metropolis(void *window, int x0, int x1, int y0, int y1,
                                     int centerX, int centerY, int scale, int flags); /* 0x456738 */
extern void font1PrintWindow_Metropolis(void *window, unsigned int color,
                                        const void *text, int length);    /* 0x456780 */
extern void font1PrintCentered_Metropolis(int x, int y, unsigned int color,
                                          const void *text, int length); /* 0x456398 */
extern void font1PrintLeftAligned_Metropolis(int x, int y, unsigned int color,
                                             const void *text, int length); /* 0x4565f8 */
extern unsigned int func_0x00120884(const void *text);                   /* 0x120884 */
extern void renderDrawMessageBoxBorder_Metropolis(
    int top, int bottom, int left, int right, unsigned int alpha, unsigned int rgb); /* 0x44dea8 */

/* renderDrawTimedLevelMessage  972 bytes / 243 instructions
 * contract : () -> void; selects language text from active timed records and draws star or boxed message forms
 * confidence: high -- language mapping, record stride, inclusive frame tests, markers, fades, hidden font/border args, and early returns are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : table offsets and record-end pointer are trusted; malformed data can walk or address outside the table
 *
 * Records are 18 bytes: signed start/end frames followed by language-relative signed offsets. The
 * language slot maps 2->1, 3->2, 5->3, 4->4, and everything else->0. End-of-record storage is the
 * table base plus the signed halfword at base+4. Frame bounds are inclusive.
 *
 * ## SINGLE-STAR Y CALCULATION IS DEAD; DOUBLE-STAR USES IT
 *
 * A `**` message is left aligned at X=32 and Y=64, or Y=24 in wide layout. A single-star message is
 * centered using the independent running row Y (initially 208); retail nevertheless computes
 * viewportHeight-200 first and then discards it. Centered star rows advance by 20, double-star rows do not.
 *
 * Plain messages require the global allow byte. Their fade is 128 except within eight inclusive
 * ticks of either boundary, where it is `(distance+1)*16`. Font intensity is 1.5 times fade; border
 * alpha is 0.75 times fade. The hidden font-window centerY lane receives the record's unsigned end
 * frame, and the border's hidden fifth/sixth arguments are restored.
 */
void renderDrawTimedLevelMessage_Metropolis(void)
{
    unsigned char *table = g_renderTimedMessageTable_Metropolis;
    unsigned char *record;
    unsigned char *end;
    int languageSlot = 0;
    int rowY = 208;

    if (table == 0) {
        return;
    }
    if (g_renderLanguageId_Metropolis == 5) {
        languageSlot = 3;
    } else if (g_renderLanguageId_Metropolis == 4) {
        languageSlot = 4;
    } else if ((unsigned int)(g_renderLanguageId_Metropolis - 2) < 4) {
        languageSlot = g_renderLanguageId_Metropolis - 1;
    }

    record = table;
    end = table + *(short *)(table + 4);
    while (record < end) {
        short startFrame = *(short *)(record + 0);
        short endFrame = *(short *)(record + 2);

        if (g_renderTimedMessageFrame_Metropolis >= startFrame &&
            g_renderTimedMessageFrame_Metropolis <= endFrame) {
            short textOffset = *(short *)(record + 4 + languageSlot * 2);
            unsigned char *text = table + textOffset;

            if (g_renderAllowPlainLevelMessages_Metropolis != 0 || text[0] == '*') {
                if (text[0] == '*') {
                    unsigned int alpha = 0xB0000000;
                    int deadOrDoubleStarY = 64;

                    if (text[1] == '*') {
                        if (g_renderWideLayoutEnabled_Metropolis != 0) {
                            deadOrDoubleStarY = 24;
                        }
                    } else {
                        deadOrDoubleStarY = g_renderViewportHeight_Metropolis - 200;
                    }
                    if (endFrame - g_renderTimedMessageFrame_Metropolis < 18) {
                        alpha = (endFrame - g_renderTimedMessageFrame_Metropolis + 1) << 27;
                    } else if (g_renderTimedMessageFrame_Metropolis - startFrame < 18) {
                        alpha = (g_renderTimedMessageFrame_Metropolis - startFrame + 1) << 27;
                    }

                    if (text[1] == '*') {
                        font1PrintLeftAligned_Metropolis(
                            32, deadOrDoubleStarY, alpha | 0xE0E0E0, text + 2, -1);
                    } else {
                        font1PrintCentered_Metropolis(
                            256, rowY, alpha | 0xE0E0E0, text + 1, -1);
                        rowY += 20;
                    }
                } else {
                    unsigned char window[32];
                    int fade = 128;
                    int remaining = endFrame - g_renderTimedMessageFrame_Metropolis;
                    int elapsed = g_renderTimedMessageFrame_Metropolis - startFrame;
                    int intensity;
                    unsigned int color;
                    int halfTextWidth;
                    int halfTextHeight;
                    int centerOffset;

                    if (remaining < 8) {
                        fade = (remaining + 1) * 16;
                    } else if (elapsed < 8) {
                        fade = (elapsed + 1) * 16;
                    }
                    fontSetWindow_Metropolis(
                        window, 200, 420, 40, 472, 256, (unsigned short)endFrame, 18, 7);
                    intensity = fade + (fade >> 1);
                    color = intensity | (intensity << 8) | (intensity << 16) | (fade << 24);
                    font1PrintWindow_Metropolis(window, color, text, -1);

                    *(unsigned short *)(window + 10) -= 4;
                    centerOffset = ((short)*(unsigned short *)(window + 14) >> 1) + 5;
                    halfTextWidth = (short)*(unsigned short *)(window + 12) >> 1;
                    if (g_renderViewportHeight_Metropolis - 20 <
                        (short)*(unsigned short *)(window + 10) + centerOffset) {
                        *(unsigned short *)(window + 10) =
                            g_renderViewportHeight_Metropolis -
                            (((short)*(unsigned short *)(window + 14) >> 1) + 25);
                    }
                    *(unsigned short *)(window + 18) &= 0xFFFB;
                    if (func_0x00120884(text) >= 150) {
                        return;
                    }
                    halfTextHeight = fade >> 1;
                    renderDrawMessageBoxBorder_Metropolis(
                        (short)*(unsigned short *)(window + 10) - centerOffset,
                        (short)*(unsigned short *)(window + 10) + centerOffset,
                        256 - (halfTextWidth + 10),
                        halfTextWidth + 266,
                        halfTextHeight + (fade >> 2),
                        0x040404);
                    font1PrintWindow_Metropolis(window, color, text, -1);
                    return;
                }
            }
        }
        record += 18;
    }
}
