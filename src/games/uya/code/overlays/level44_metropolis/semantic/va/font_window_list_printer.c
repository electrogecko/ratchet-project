/* Multi-item word-wrapping font window list printer.
 * (Task 20 semantic reconstruction -- not linked).
 */
#include "uya_overlay_types.h"

typedef struct uiTextWindow {
    short top;           /* +0 */
    short bottom;        /* +2 */
    short left;          /* +4 */
    short right;         /* +6 */
    short anchorX;       /* +8 */
    short anchorY;       /* +10 */
    short outW;          /* +12 */
    short outH;          /* +14 */
    short lineSpacing;   /* +16 */
    short flags;         /* +18 */
    short shadowXScaled; /* +20 */
    short shadowYFrac;   /* +22 */
} uiTextWindow;

extern int DAT_002412a8;                /* Scissor override flag */
extern int DAT_00240480;                /* Screen max width / 512 */
extern int DAT_00240484;                /* Screen max height / 448 */
extern signed char g_fontColorExtEnable;/* 0x002429A9 */
extern unsigned int COLOR_EXT_TABLE;    /* 0x002429B0 */
extern unsigned int DAT_002429c4;       /* 0x002429C4 */
extern unsigned char *g_fontGlyphTable; /* 0x002415CC */

extern void vaSetScissor_Metropolis(int left, int right, int top, int bottom);
extern int fontDecodePackedGlyphCode_Metropolis(const void *text, int offset, int *glyphCodeOut);
extern int vaGetTextWidthFunc_Metropolis(float scale, const void *text, int maxLength);
extern void vaFontPrintFunc_Metropolis(
    float x, float scale, unsigned int color,
    const unsigned char *text, int length, int alignMode,
    int flags, float lineHeight);

/* fontPrintWindowList_Metropolis  0x00455780  2152 bytes / 538 instructions
 * contract : (float scale, uiTextWindow *window, const void *items, int itemCount, int selectedIndex, short textureId, const void *fontData, int *outWidth, int *outHeight) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : max 500 lines across all string items in the list
 *
 * ## PRINTS A WORD-WRAPPED LIST OF STRINGS WITH SCISSOR CLIPPING AND SELECTION
 *
 * Configures the GS scissor box from the window bounds, iterates over all items to perform
 * word-wrapping against the available width (up to 500 total lines), calculates vertical layout
 * and alignment, clips lines outside the vertical window aperture, and dispatches each visible line
 * to `vaFontPrintFunc_Metropolis`. Computes the anchor coordinates for the selected item.
 */
void fontPrintWindowList_Metropolis(
    float scale, uiTextWindow *window, const void *items, int itemCount,
    int selectedIndex, short textureId, const void *fontData,
    int *outWidth, int *outHeight)
{
    short lineStarts[504];
    short lineEnds[504];
    short lineColors[504];
    const char *lineTexts[500];
    int itemIdx;
    int totalLines = 0;
    const char **itemArray = (const char **)items;
    float quarter = scale * 0.25f;
    float wrapWidth;
    int currentY;

    (void)textureId;
    (void)fontData;

    if (DAT_002412a8 != 1) {
        if ((window->flags & 0x10) == 0) {
            vaSetScissor_Metropolis(
                window->left, window->right - 1,
                window->top, window->bottom - 1);
        }
    }
    g_fontColorExtEnable = 1;

    if ((window->flags & 1) != 0) {
        int w1 = (int)window->right - (int)window->anchorX;
        int w2 = (int)window->anchorX - (int)window->left;
        int minW = (w1 < w2) ? w1 : w2;
        wrapWidth = (float)(minW + minW);
    } else {
        wrapWidth = (float)((int)window->right - (int)window->anchorX);
    }

    if (itemCount > 0) {
        for (itemIdx = 0; itemIdx < itemCount; ++itemIdx) {
            const char *text = itemArray[itemIdx];
            int charOffset = 0;

            if (text != (const char *)0 && *text != '\0' && totalLines < 499) {
                do {
                    int lineStart = charOffset;
                    int lineEnd = charOffset;
                    int lastBreak = charOffset;
                    float currentLineWidth = 0.0f;
                    int lineIdx = totalLines;
                    short colorIdx = (selectedIndex < 0 || selectedIndex != itemIdx) ? 0 : 5;

                    lineTexts[lineIdx] = text;
                    lineStarts[lineIdx] = (short)lineStart;
                    lineColors[lineIdx] = colorIdx;
                    totalLines = lineIdx + 1;

                    while (currentLineWidth < wrapWidth) {
                        unsigned char c = (unsigned char)text[charOffset];
                        if (c == ' ' || c < 0x10 || c == '/') {
                            lastBreak = charOffset;
                        }
                        lineEnd = lastBreak;
                        if (c < 2) {
                            break;
                        }
                        {
                            int glyphCode = 0;
                            int isDouble = fontDecodePackedGlyphCode_Metropolis(text, charOffset, &glyphCode);
                            unsigned int *glyph = (unsigned int *)(g_fontGlyphTable + glyphCode * 8);

                            if ((glyph[1] & 0x1F800000) != 0) {
                                float bearing = (float)(((glyph[0] >> 25) + 2) & 0xFC) * quarter;
                                float advance = (float)((glyph[1] >> 23) & 0x3F) * scale;
                                currentLineWidth = currentLineWidth - bearing + advance;

                                {
                                    int nextCode = 0;
                                    fontDecodePackedGlyphCode_Metropolis(text, charOffset + isDouble + 1, &nextCode);
                                    if (nextCode > 0xF) {
                                        unsigned int kern = ((glyph[1] >> 29) + 2) & 0xFC;
                                        currentLineWidth += (float)kern * 0.25f * scale;
                                    }
                                }
                            }
                            charOffset += isDouble + 1;
                        }
                    }

                    lineEnds[lineIdx] = (short)lineEnd;
                    if (lineEnd == lineStart) {
                        lineEnds[lineIdx] = (short)charOffset;
                    }
                    lineEnd = lineEnds[lineIdx];
                    if ((unsigned char)text[lineEnd] == ' ' || (unsigned char)text[lineEnd] < 0x10) {
                        lineEnds[lineIdx] = lineEnd - 1;
                    }
                    if (text[lineEnd] == '\0') {
                        break;
                    }
                    charOffset = lineEnd + 1;
                    if (text[charOffset] == '\0' || totalLines > 498) {
                        break;
                    }
                } while (1);
            }
        }
    }

    window->outW = 0;
    window->outH = (short)(totalLines * window->lineSpacing);

    currentY = (int)window->anchorY;
    if (window->flags & 2) {
        currentY -= (totalLines * window->lineSpacing) >> 1;
    }

    if (totalLines > 0) {
        int l;
        float fracScale = 0.0625f;

        for (l = 0; l < totalLines; ++l) {
            int lineTop = currentY;
            int lineSpacing = (int)window->lineSpacing;

            if (lineTop + lineSpacing >= (int)window->top && lineTop <= (int)window->bottom) {
                int lineStart = (int)lineStarts[l];
                int lineEnd = (int)lineEnds[l];
                int lineLen = (lineEnd - lineStart) + 1;
                const char *lineText = lineTexts[l] + lineStart;
                int lineWidth = vaGetTextWidthFunc_Metropolis(1.0f, lineText, lineLen);
                short colorIdx = lineColors[l];

                if ((int)window->outW < lineWidth) {
                    window->outW = (short)lineWidth;
                }

                if ((window->flags & 4) == 0) {
                    unsigned int *colorTable = &COLOR_EXT_TABLE;
                    unsigned int color = colorTable[colorIdx];

                    if ((window->flags & 8) == 0) {
                        float printX = (float)window->anchorX;
                        if ((window->flags & 1) != 0) {
                            printX -= (float)(lineWidth >> 1);
                        }
                        vaFontPrintFunc_Metropolis(
                            printX, scale, color,
                            (const unsigned char *)lineText, lineLen, 0, 0, 0.0f);
                        if (colorIdx == 5 && outWidth && outHeight) {
                            *outWidth = (int)window->anchorX;
                            *outHeight = lineTop + (int)((float)lineSpacing * 0.5f - 0.5f);
                        }
                    } else {
                        float printX = (float)window->anchorX;
                        if ((window->flags & 1) != 0) {
                            printX -= (float)(lineWidth >> 1);
                        }
                        if (colorIdx == 5 && outWidth && outHeight) {
                            *outWidth = (int)window->anchorX;
                            *outHeight = (int)((float)lineTop + (float)(int)window->shadowYFrac * fracScale + (float)lineSpacing * 0.5f - 0.5f);
                        }
                        vaFontPrintFunc_Metropolis(
                            printX + (float)(int)window->shadowXScaled * fracScale,
                            scale, color, (const unsigned char *)lineText, lineLen, 0, 0, 0.0f);
                    }
                }
            }
            currentY += lineSpacing;
        }
    }

    g_fontColorExtEnable = 0;
    if (DAT_002412a8 != 1 && (window->flags & 0x10) == 0) {
        vaSetScissor_Metropolis(0, DAT_00240480 - 1, 0, DAT_00240484 - 1);
    }
}
