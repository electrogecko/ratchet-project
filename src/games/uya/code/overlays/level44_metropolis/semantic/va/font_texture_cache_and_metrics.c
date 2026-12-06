/* Font GS texture cache loader and glyph size measurement routines.
 * (Task 20 semantic reconstruction -- not linked).
 */
#include "uya_overlay_types.h"

extern int vaGSFrame_Metropolis;        /* 0x00248048 / -32696($gp) */
extern int g_fontCachedFrame;           /* 0x0024299C */
extern int g_fontForceReload;           /* 0x00242998 */
extern unsigned int g_fontTexA;         /* 0x002429A0 */
extern unsigned int g_fontTexB;         /* 0x002429A4 */
extern unsigned char *g_fontPageTable;  /* 0x002415C8 */
extern unsigned char *g_fontGlyphTable; /* 0x002415CC */
extern unsigned char *g_fontKernTable;  /* 0x002415D0 */
extern int g_fontCurrentIndex;          /* 0x002415F0 */
extern void *g_fontDescriptors[2];      /* 0x002415D8 */

extern unsigned int vaLoadPalToGs_Metropolis(void *paletteData, unsigned int format);
extern unsigned int vaLoadTexToGs_Metropolis(void *textureData, short width, short height, unsigned int format);
extern void vaFontSet_Metropolis(int fontIndex);
extern int fontGetGlyphCount_Metropolis(void);
extern int fontDecodePackedGlyphCode_Metropolis(const void *text, int offset, int *glyphCodeOut);

/* fontEnsureGsTextureCache_Metropolis  0x004532b0  468 bytes / 117 instructions
 * contract : () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : global font descriptors and GS texture slots at 0x3a1100/0x3a1180 are trusted
 *
 * ## ENSURES FONT PALETTES AND TEXTURE PAGES ARE RESIDENT IN GS MEMORY
 *
 * Checks if the cached frame matches the current GS frame counter. If reload is needed,
 * iterates over font index 0 and 1, uploading CLUT palettes and texture pages to GS memory,
 * caching their texture descriptors into global lookup tables, and restoring the active font.
 */
void fontEnsureGsTextureCache_Metropolis(void)
{
    if (g_fontCachedFrame != vaGSFrame_Metropolis || g_fontTexA == 0 || g_fontTexB == 0 || g_fontForceReload != 0) {
        int fontIdx;

        g_fontCachedFrame = vaGSFrame_Metropolis;
        g_fontForceReload = 0;

        for (fontIdx = 0; fontIdx < 2; ++fontIdx) {
            unsigned char *desc = (unsigned char *)g_fontDescriptors[fontIdx];
            if (desc != (unsigned char *)0) {
                int numPals = desc[0];
                int numTex = desc[1];
                int i;

                if (numPals != 0) {
                    unsigned int *palCache = (unsigned int *)(0x3a1180 + fontIdx * 0x40);
                    for (i = 0; i < numPals; ++i) {
                        unsigned int format = (desc[0x30 + i] == 0x14) ? 0x14 : 0x13;
                        int palOffset = *(int *)(desc + 0x90 + i * 4);
                        palCache[i] = vaLoadPalToGs_Metropolis(desc + palOffset, format);
                    }
                }

                if (numTex != 0) {
                    unsigned int *texCache = (unsigned int *)(0x3a1100 + fontIdx * 0x40);
                    for (i = 0; i < numTex; ++i) {
                        unsigned int format = (desc[0x40 + i] == 0x14) ? 0x14 : 0x13;
                        int texOffset = *(int *)(desc + 0xd0 + i * 4);
                        short w = *(short *)(desc + 0x50 + i * 4);
                        short h = *(short *)(desc + 0x52 + i * 4);
                        texCache[i] = vaLoadTexToGs_Metropolis(desc + texOffset, w, h, format);
                    }
                }
            }
        }
        vaFontSet_Metropolis(g_fontCurrentIndex);
    }
}

/* fontGetMaxGlyphSize_Metropolis  0x00453580  468 bytes / 117 instructions
 * contract : (float *outMaxWidth, float *outMaxHeight, int useFallbackGlyph) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : fallback glyph is read from hardcoded offset 0x20c in the glyph table
 *
 * ## COMPUTES MAXIMUM GLYPH BOUNDS ACROSS FONT TABLE OR FROM FALLBACK
 *
 * When useFallbackGlyph is zero, scans all glyphs in the active table and returns the maximum
 * glyph width and scaled height. When non-zero, returns the metrics of fallback glyph 0x20c.
 */
int fontGetMaxGlyphSize_Metropolis(
    float *outMaxWidth, float *outMaxHeight, int useFallbackGlyph)
{
    *outMaxWidth = 0.0f;
    *outMaxHeight = 0.0f;

    if (g_fontGlyphTable == (unsigned char *)0) {
        return 0;
    }

    if (useFallbackGlyph == 0) {
        int count = fontGetGlyphCount_Metropolis();
        int maxW = 0;
        int i;

        if (count <= 0) {
            return 0;
        }

        for (i = 0; i < count; ++i) {
            unsigned int metrics = *(unsigned int *)(g_fontGlyphTable + i * 8 + 4);
            unsigned int glyphW = (metrics >> 17) & 0x3F;
            if ((unsigned int)maxW < glyphW) {
                *outMaxHeight = (float)((metrics >> 9) & 0xFF) * 0.25f;
                maxW = glyphW;
            }
        }
        *outMaxWidth = (float)maxW;
        return 1;
    } else {
        unsigned int fallbackMetrics = *(unsigned int *)(g_fontGlyphTable + 0x20c);
        *outMaxWidth = (float)((fallbackMetrics >> 17) & 0x3F);
        *outMaxHeight = (float)((fallbackMetrics >> 9) & 0xFF) * 0.25f;
        return 1;
    }
}

/* fontMeasureMaxGlyphAdvance_Metropolis  0x00453760  380 bytes / 95 instructions
 * contract : (float scale, const void *text, int maxLength) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : double-byte glyph decoding advances text offset by 1 extra byte
 *
 * ## MEASURES MAXIMUM GLYPH ADVANCE ACROSS A STRING
 *
 * Iterates through the input string, decoding packed glyph codes, computing each glyph's
 * total advance (width * scale + bearing * scale * 0.25f), and returning the maximum advance.
 */
int fontMeasureMaxGlyphAdvance_Metropolis(
    float scale, const void *text, int maxLength)
{
    int offset = 0;
    int isDouble;
    int glyphCode = 0;
    float maxAdvance = 0.0f;
    const unsigned char *p = (const unsigned char *)text;

    if (maxLength != 0) {
        do {
            if (*p == 0) {
                break;
            }
            isDouble = fontDecodePackedGlyphCode_Metropolis(text, offset, &glyphCode);
            offset += isDouble;
            {
                unsigned int metrics = *(unsigned int *)(g_fontGlyphTable + glyphCode * 8 + 4);
                float advance = (float)((metrics >> 17) & 0x3F) * scale
                              + (float)((metrics >> 9) & 0xFF) * scale * 0.25f;
                if (maxAdvance < advance) {
                    maxAdvance = advance;
                }
            }
            offset += 1;
            p = (const unsigned char *)text + offset;
        } while (offset != maxLength);
    }

    return (int)maxAdvance;
}
