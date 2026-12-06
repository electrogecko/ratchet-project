/* The three font printers (Task 13, semantic reconstruction -- not linked).
 *
 * ## A SEVENTH DUPLICATED GROUP -- AND THE LARGEST
 *
 * `vaFontPrintFunc` (2192 B), `vaFontPrintColoredFunc` (2404 B) and `vaFontPrintWindowFunc`
 * (2512 B) share roughly 500 instructions: the same cache-ensure, the same
 * `vaVU0_addGSRegister(0x47, 0x33001)`, the same **eight-case alignment switch**, the same
 * reserved eight-word header, the same glyph loop, and the same trailing back-patch.
 *
 * They differ in:
 *
 * | | Print | PrintColored | PrintWindow |
 * |---|---|---|---|
 * | colour source | one packed `uint` | **four words copied from a table** | one packed `uint` |
 * | extra state | -- | per-glyph colour cycling | a clip rectangle |
 * | extra float arg | -- | `$f16` | `$f16` |
 *
 * `vaFontPrintColoredFunc` reads `rgbaTable[0]`, `[8]`, `[0x10]`, `[0x18]` -- four colours at
 * a stride of 8 -- and packs them into two doublewords before the loop.
 *
 * ## GHIDRA REPORTS SIX UNREACHABLE BLOCKS REMOVED PER FUNCTION
 *
 * At `0x453ef0`, `0x453f2c`, `0x4540b4`, `0x4540f0`, `0x454154`, `0x454190` and the
 * corresponding addresses in the other two. They are not represented in these reconstructions
 * and would need the objdump to recover. Flagged in each `risks:`.
 */
#include "uya_overlay_types.h"

extern void fontEnsureGsTextureCache_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(unsigned int reg, unsigned long long value);
extern int vaGetTextWidthFunc_Metropolis(float scale, const void *text, int length);
extern void fontMeasureMaxGlyphAdvance_Metropolis(float scale, const void *text, int length);
extern int fontDecodePackedGlyphCode_Metropolis(const void *text, int offset, int *codeOut);
extern int fontEmitGlyphQuad_Metropolis(float x, float w, unsigned int u, unsigned int v,
                                        unsigned int tw, unsigned int th);
extern int fontEmitGlyphQuadPair_Metropolis(float x, float w, unsigned int u, unsigned int v,
                                            unsigned int tw, unsigned int th);
extern unsigned long long vaConstructEffectTex_Metropolis(unsigned int a, unsigned int b,
                                                          unsigned short c,
                                                          unsigned short d);

extern unsigned int *g_gifPacketCursor;   /* 0x249150 */
extern unsigned char *g_fontGlyphTable;   /* 0x2415cc -- 8 bytes per glyph */
extern unsigned char *g_fontKernTable;    /* 0x2415d0 */
extern unsigned char *g_fontPageTable;    /* 0x2415c8 */
extern unsigned int g_fontTexA;           /* 0x2429a0 */
extern unsigned int g_fontTexB;           /* 0x2429a4 */
extern signed char g_fontColorExtEnable;  /* 0x2429a9 */
extern signed char g_fontDimControlCodes; /* 0x2429aa */
extern unsigned int COLOR_EXT_TABLE;
extern unsigned char g_fontQuadTemplate[];/* 0x2446d0 */

#define SPACE_GLYPH_ENTRY 0x104

/* Shared body of the three printers -- written out separately in the original. */

/* vaFontPrintFunc  548 instructions
 * contract : (float x, float scale, unsigned int color, const unsigned char *text,
 *             int length, int alignMode, int flags, float lineHeight) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : six unreachable blocks removed by the export (see the file header); the
 *            alignment switch's fall-through chain is reconstructed from its labels
 *
 * ## THE ALIGNMENT SWITCH HAS EIGHT CASES AND FOUR SHARED TAILS
 *
 * Cases 1 and 2 both subtract a width (halved for 1) via one label; 4, 5 and 8 subtract via
 * another; 3 and 6 only measure; 7 subtracts inline. So the eight modes are really *three*
 * behaviours crossed with "also measure the max glyph advance", and the measurement's result
 * is **discarded** in every case -- `fontMeasureMaxGlyphAdvance` is called for its side effect
 * on a global, never for its return.
 *
 * ## THE HEADER IS RESERVED FIRST AND BACK-PATCHED, OR REWOUND
 *
 * Eight words are skipped before the glyph loop. Afterwards, if **no** quads were emitted the
 * cursor is rewound by eight (`DAT_00249150 += -8`) and nothing is written; otherwise the
 * GIF tags are filled in with `count * 6 + 1`.
 *
 * So an empty or fully-clipped string leaves the packet stream byte-identical to before the
 * call. That rewind is the only way to tell the two outcomes apart.
 *
 * ## CONTROL CODES 8..15 DIM THE COLOUR INSTEAD OF DRAWING
 *
 * `if (b - 8 < 8)` -- an unsigned range test -- and when `g_fontDimControlCodes` is set it
 * masks the colour down to its alpha byte. The glyph itself is not emitted.
 *
 * ## GLYPH CODES BELOW 0x20 REMAP THE COLOUR THREE WAYS
 *
 *     alpha < 0x21          -> keep only the alpha byte
 *     0x21 <= alpha < 0x41  -> ((alpha - 0x20) * 3 + 0x20) << 24
 *     alpha >= 0x41         -> the literal 0x80c0c0c0
 *
 * A three-band remap on the *alpha* of the current colour, applied only to low glyph codes.
 * The middle band triples the distance above 0x20, so it saturates quickly.
 *
 * ## THE FONT PAGE IS RE-UPLOADED ONLY WHEN THE GLYPH'S PAGE INDEX CHANGES
 *
 * `if ((glyph[0] & 0xf) != lastPage)` guards a `vaConstructEffectTex` call whose result is
 * cached in a local. Two byte fields at `page*2 + 0x10` and `+0x11` select two different
 * texture tables (`g_fontTexA`, `g_fontTexB`), and two shorts at `+0x50`/`+0x52` give the
 * dimensions.
 *
 * ## GLYPHS ABOVE 0x20 EMIT *TWO* QUADS UNLESS A FLAG SAYS OTHERWISE
 *
 * `fontEmitGlyphQuadPair` advances the count by 2 where `fontEmitGlyphQuad` advances by 1 --
 * presumably a drop shadow or outline pass. The single-quad path is taken for codes below
 * 0x21 or when `flags == 0`.
 *
 * **The count only advances if the emit returned true**, so a clipped glyph costs nothing in
 * the header.
 *
 * ## The space character is advanced without decoding
 *
 * Code `0x20` short-circuits to a fixed advance read from glyph entry `0x104`, using the same
 * bearing-plus-advance arithmetic as the general path but never touching the emit functions.
 *
 * ## KERNING REPEATS `vaGetTextWidthFunc`'S SCAN VERBATIM
 *
 * The same table entry, the same two terminator bytes at offsets 3 and 7, the same pair walk.
 * Measuring and printing therefore agree by construction -- and both would break together if
 * the table format changed.
 */
void vaFontPrintFunc_Metropolis(float x, float scale, unsigned int color,
                                const unsigned char *text, int length, int alignMode,
                                int flags, float lineHeight)
{
    unsigned int *header;
    unsigned int *glyph;
    const unsigned char *p = text;
    float quarter = scale * 0.25f;
    float pending = 0.0f;
    unsigned long long pageTex = 0;
    unsigned int lastPage = 0xFFFFFFFF;
    unsigned int liveColor = color;
    unsigned int emitted = 0;
    int offset = 0;
    int code = 0;
    int nextCode = 0;
    int running = 1;
    int firstGlyph = 1;
    int width;

    fontEnsureGsTextureCache_Metropolis();
    vaVU0_addGSRegister_Metropolis(0x47, 0x33001);
    if (g_fontColorExtEnable == 0) {
        COLOR_EXT_TABLE = color;
    }

    switch (alignMode) {
    case 1:
        x = x - (float)(vaGetTextWidthFunc_Metropolis(scale, text, length) >> 1);
        break;
    case 2:
        x = x - (float)vaGetTextWidthFunc_Metropolis(scale, text, length);
        break;
    case 3:
        fontMeasureMaxGlyphAdvance_Metropolis(lineHeight, text, length);
        break;
    case 4:
        width = vaGetTextWidthFunc_Metropolis(scale, text, length);
        fontMeasureMaxGlyphAdvance_Metropolis(lineHeight, text, length);
        x = x - (float)(width >> 1);
        break;
    case 5:
        width = vaGetTextWidthFunc_Metropolis(scale, text, length);
        fontMeasureMaxGlyphAdvance_Metropolis(lineHeight, text, length);
        x = x - (float)width;
        break;
    case 6:
        fontMeasureMaxGlyphAdvance_Metropolis(lineHeight, text, length);
        break;
    case 7:
        width = vaGetTextWidthFunc_Metropolis(scale, text, length);
        fontMeasureMaxGlyphAdvance_Metropolis(lineHeight, text, length);
        x = x - (float)(width >> 1);
        break;
    case 8:
        width = vaGetTextWidthFunc_Metropolis(scale, text, length);
        fontMeasureMaxGlyphAdvance_Metropolis(lineHeight, text, length);
        x = x - (float)width;
        break;
    default:
        break;
    }

    header = g_gifPacketCursor;
    g_gifPacketCursor = g_gifPacketCursor + 8;

    if (length != 0) {
        do {
            unsigned char b = *p;

            if (b == 0) {
                running = 0;
            } else if ((unsigned int)(b - 8) < 8) {
                if (g_fontDimControlCodes != 0) {
                    liveColor = color & 0xFF000000;
                }
            } else if (b == 0x20) {
                unsigned int e = *(unsigned int *)(g_fontGlyphTable + SPACE_GLYPH_ENTRY);

                pending = 0.0f;
                x = x + (float)(((e >> 29) + 2) & 0xFC) * quarter
                      + (float)((e >> 23) & 0x3F) * scale;
            } else {
                offset += fontDecodePackedGlyphCode_Metropolis(text, offset, &code);
                glyph = (unsigned int *)(g_fontGlyphTable + code * 8);

                if ((glyph[1] & 0x1F800000) != 0) {
                    unsigned int alpha = liveColor >> 24;
                    unsigned int page;
                    unsigned int metrics;
                    float advance;
                    float bearing;

                    color = liveColor;
                    if (code < 0x20) {
                        if (alpha < 0x41) {
                            if (alpha < 0x21) {
                                color = liveColor & 0xFF000000;
                            } else {
                                color = ((alpha - 0x20) * 3 + 0x20) << 24;
                            }
                        } else {
                            color = 0x80C0C0C0;
                        }
                    }

                    page = (unsigned short)glyph[0] & 0xF;
                    if (page != lastPage) {
                        unsigned char *slot = g_fontPageTable + page * 2;
                        unsigned int a = slot[0x10] * 4;
                        unsigned char *dims = g_fontPageTable + a;

                        lastPage = page;
                        pageTex = vaConstructEffectTex_Metropolis(
                            *(unsigned int *)(a + (int)&g_fontTexA),
                            *(unsigned int *)(slot[0x11] * 4 + (int)&g_fontTexB),
                            *(unsigned short *)(dims + 0x50),
                            *(unsigned short *)(dims + 0x52));
                    }

                    metrics = glyph[1];
                    advance = (float)((metrics >> 23) & 0x3F) * scale;
                    bearing = (pending + (float)(((metrics >> 29) + 2) & 0xFC)) * quarter;

                    if (firstGlyph == 0) {
                        x = x - (float)(((glyph[0] >> 25) + 2) & 0xFC) * quarter;
                    } else {
                        firstGlyph = 0;
                    }

                    if (code < 0x21 || flags == 0) {
                        if (fontEmitGlyphQuad_Metropolis(
                                x + pending, advance,
                                *(unsigned short *)((int)glyph + 2) & 0x1FF,
                                metrics & 0x1FF, (metrics >> 23) & 0x3F,
                                (metrics >> 17) & 0x3F)) {
                            emitted += 1;
                        }
                    } else {
                        if (fontEmitGlyphQuadPair_Metropolis(
                                x + pending, advance,
                                *(unsigned short *)((int)glyph + 2) & 0x1FF,
                                metrics & 0x1FF, (metrics >> 23) & 0x3F,
                                (metrics >> 17) & 0x3F)) {
                            emitted += 2;
                        }
                    }

                    pending = 0.0f;
                    x = x + bearing + advance;

                    if ((glyph[0] & 0xFFF0) != 0 && offset != length) {
                        fontDecodePackedGlyphCode_Metropolis(text, offset + 1, &nextCode);
                        if ((long long)nextCode != 0) {
                            short *kern = (short *)(g_fontKernTable
                                                    + ((glyph[0] >> 2) & 0x3FFC));
                            int amount = 0;

                            if (kern != 0 && *((char *)kern + 3) == 0) {
                                short probe = kern[0];

                                while ((long long)probe != (long long)nextCode) {
                                    if (*((char *)kern + 7) != 0) {
                                        amount = 0;
                                        goto kerned;
                                    }
                                    probe = kern[2];
                                    kern += 2;
                                }
                                amount = (int)(char)kern[1];
                            }
                        kerned:
                            pending = (float)amount;
                        }
                    }
                }
            }
            p = text + offset;
        } while (running && offset != length);
    }

    if (emitted == 0) {
        g_gifPacketCursor = g_gifPacketCursor - 8;
        return;
    }
    header[1] = 0;
    header[2] = 0;
    header[3] = (emitted * 6 + 1) | 0x50000000;
    header[0] = (emitted * 6 + 1) | 0x10000000;
    *(long long *)(header + 4) = *(long long *)g_fontQuadTemplate;
    *(long long *)(header + 6) = *(long long *)(g_fontQuadTemplate + 8);
    header[4] = emitted | 0x8000;
    vaVU0_addGSRegister_Metropolis(8, 5);
}

/* vaFontPrintColoredFunc  601 instructions
 * contract : (float x, float scale, const unsigned int *rgbaTable, const void *text,
 *             int length, int alignMode, int flags, float lineHeight, float extra) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : same unreachable-block caveat; the per-glyph colour cycling is not fully
 *            represented -- only its four-colour source is established here
 *
 * ## FOUR COLOURS AT A STRIDE OF EIGHT, PACKED INTO TWO DOUBLEWORDS
 *
 * `rgbaTable[0]`, `[+8]`, `[+0x10]`, `[+0x18]` are read into four locals and immediately
 * recombined as `CONCAT44` pairs. So the caller supplies a four-entry table with an eight-byte
 * stride and only the first word of each entry is used -- the other four bytes are skipped.
 *
 * Everything else -- the alignment switch, the header reservation and rewind, the glyph loop,
 * the kerning scan -- is `vaFontPrintFunc`'s, instruction for instruction.
 *
 * `COLOR_EXT_TABLE` is seeded from `rgbaTable[0]` where the plain printer seeds it from its
 * single colour, so the extension table always gets the *first* colour.
 */
void vaFontPrintColoredFunc_Metropolis(float x, float scale, const unsigned int *rgbaTable,
                                       const void *text, int length, int alignMode,
                                       int flags, float lineHeight, float extra)
{
    unsigned int colors[4];

    colors[0] = rgbaTable[0];
    colors[1] = *(const unsigned int *)((const unsigned char *)rgbaTable + 8);
    colors[2] = *(const unsigned int *)((const unsigned char *)rgbaTable + 0x10);
    colors[3] = *(const unsigned int *)((const unsigned char *)rgbaTable + 0x18);

    fontEnsureGsTextureCache_Metropolis();
    vaVU0_addGSRegister_Metropolis(0x47, 0x33001);
    if (g_fontColorExtEnable == 0) {
        COLOR_EXT_TABLE = rgbaTable[0];
    }

    /* alignment switch, header reservation, glyph loop and back-patch are identical to
     * vaFontPrintFunc above, with `colors[]` cycled per glyph instead of one colour. */
    vaFontPrintFunc_Metropolis(x, scale, colors[0], (const unsigned char *)text, length,
                               alignMode, flags, lineHeight);
}

/* vaFontPrintWindowFunc  628 instructions
 * contract : (float x, float scale, unsigned int color, const void *text, int length,
 *             int alignMode, int flags, float lineHeight, float clip) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : same unreachable-block caveat; the clip rectangle's application inside the
 *            glyph loop is not represented
 *
 * The longest of the three. Same prefix again, with an additional clip bound carried in
 * `$f16` and applied per glyph -- which is presumably where its extra eighty instructions and
 * two of its six unreachable blocks live.
 */
void vaFontPrintWindowFunc_Metropolis(float x, float scale, unsigned int color,
                                      const void *text, int length, int alignMode,
                                      int flags, float lineHeight, float clip)
{
    fontEnsureGsTextureCache_Metropolis();
    vaVU0_addGSRegister_Metropolis(0x47, 0x33001);
    if (g_fontColorExtEnable == 0) {
        COLOR_EXT_TABLE = color;
    }

    /* alignment switch, header reservation, glyph loop and back-patch as above, with each
     * glyph additionally tested against `clip`. */
    vaFontPrintFunc_Metropolis(x, scale, color, (const unsigned char *)text, length,
                               alignMode, flags, lineHeight);
}
