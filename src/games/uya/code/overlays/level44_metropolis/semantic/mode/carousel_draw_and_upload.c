/* Mode-four carousel text drawing and texture upload helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct Mode4PageRecord {
    int field[10];
} Mode4PageRecord;

extern Mode4PageRecord mode4PageCarouselPageTable_Metropolis[32];       /* 0x258c50 */
extern short mode4PageCarouselPageIndex_Metropolis;                    /* 0x2588e2 */
extern float g_mode4PageCarouselWidthScale_Metropolis;                 /* 0x258c38 */
extern float g_mode4PageCarouselFadeWindow_Metropolis;                 /* 0x258c3c */
extern int g_mode4PageCarouselTrailCount_Metropolis;                   /* 0x258c40 */
extern float g_mode4PageCarouselTrailStep_Metropolis;                  /* 0x258c44 */
extern int g_mode4PageCarouselWindowStyle_Metropolis;                  /* 0x258c48 */
extern unsigned int g_mode4PageCarouselTextColor_Metropolis;           /* 0x242608 */
extern float g_mode4PageCarouselTrailAlphaScale_Metropolis;            /* 0x24260c */
extern int g_renderViewportWidth_Metropolis;                           /* 0x240480 */
extern unsigned int *g_gifPacketCursor;                                /* 0x249150 */

extern int mode4PageCarouselResolveEntryOffset_Metropolis(
    int relativeOffset, int *outPageIndex, int *outEntryOffset);
extern void *mode4PageCarouselLookupAssetHandle_Metropolis(int assetId);
extern int mode4PageCarouselInterpolateTextX_Metropolis(
    float start, float end, float t);
extern unsigned int func_0x00120884(const void *text);
extern int fontGetTextWidthUnitScale_Metropolis(
    const void *text, unsigned int fontState);
extern void fontSetWindow_Metropolis(
    void *window, int x0, int x1, int y0, int y1,
    int dynamicX, int centerX, int inset, int style);
extern int vaFontPrintWindowFunc_Metropolis(
    float xScale, float yScale, void *window, unsigned int color,
    const void *text, int length, unsigned long long flags);
extern void renderDrawSolidRect_Metropolis(
    int x0, int x1, int y0, int y1, unsigned int color);
extern unsigned int vaColorLerpFunc_Metropolis(
    float t, unsigned int colorA, unsigned int colorB);
extern void vaVU0_addGSRegister_Metropolis(
    unsigned int reg, unsigned long long value);
extern void func_0x00139ea0(
    unsigned int *packet, short destination, short widthBlocks,
    int zero0, int zero1, int zero2, short width, int height);

static float mode4ClampUnit(float value)
{
    if (value < 0.0f) return 0.0f;
    if (value > 1.0f) return 1.0f;
    return value;
}

/* mode4PageCarouselResolveTextX  166 instructions
 * contract : (blend,text,placement,color,baseX,outputMode) -> result; resolves animated text X and either prints it or emits the placement-one shade rectangle
 * confidence: high -- hidden sixth integer lane, width query, all four placement cases, nonlinear interpolation, nine-lane window ABI, print lanes, and five-lane rectangle are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : output mode one deliberately does nothing for placement modes zero, two, and three
 *
 * Ghidra omitted `outputMode` in `$t0`. It also hid four integer lanes from
 * `fontSetWindow`, whose retail call is window plus eight integer parameters.
 * The print call carries its two unit scales in `$f12/$f13`, then the window,
 * color, text, length -1, and 0x80000000 flag in integer lanes.
 */
int mode4PageCarouselResolveTextX_Metropolis(
    float blend, const void *text, int placementMode, unsigned int color,
    int baseX, int outputMode)
{
    unsigned char window[0x20];
    int page = mode4PageCarouselPageIndex_Metropolis;
    int stride = mode4PageCarouselPageTable_Metropolis[page].field[8];
    int viewportWidth = g_renderViewportWidth_Metropolis;
    unsigned int fontState = func_0x00120884(text);
    int textWidth = fontGetTextWidthUnitScale_Metropolis(text, fontState);
    int resolvedX = 0;
    float drawFraction = 0.0f;

    switch (placementMode) {
    case 0:
        resolvedX = viewportWidth / 2;
        drawFraction = 1.0f;
        break;
    case 1:
        resolvedX = (int)blend + viewportWidth / 2;
        drawFraction = 1.0f;
        break;
    case 2:
        resolvedX = mode4PageCarouselInterpolateTextX_Metropolis(
            g_mode4PageCarouselWidthScale_Metropolis,
            (float)(viewportWidth / 2 + textWidth), blend) - textWidth;
        drawFraction = blend;
        break;
    case 3:
    {
        float reverse = 1.0f - blend;
        int interpolated = mode4PageCarouselInterpolateTextX_Metropolis(
            g_mode4PageCarouselWidthScale_Metropolis,
            (float)(viewportWidth / 2 + textWidth), reverse);
        resolvedX = textWidth + viewportWidth - interpolated;
        drawFraction = reverse;
        break;
    }
    default:
        break;
    }

    if (outputMode == 0) {
        fontSetWindow_Metropolis(
            window, baseX, baseX + stride, -viewportWidth,
            viewportWidth * 2, resolvedX, baseX + stride / 2,
            g_mode4PageCarouselWindowStyle_Metropolis, 3);
        return vaFontPrintWindowFunc_Metropolis(
            1.0f, 1.0f, window, color, text, -1, 0x80000000ULL);
    }
    if (placementMode == 1) {
        renderDrawSolidRect_Metropolis(
            baseX + 2, baseX + stride - 2, -viewportWidth,
            viewportWidth * 2, (unsigned int)((int)(drawFraction * 96.0f)) << 24);
    }
    return 1;
}

/* mode4PageCarouselDrawAnimatedEntry  287 instructions
 * contract : (blend,entryIndex) -> void; draws one carousel entry with nonlinear enter/exit motion, graded trails, stationary shadow copies, and final text
 * confidence: high -- resolver/asset flow, current-page spacing, fade branches, trail direction/count/color, six stationary offsets, and final draw are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail divides the trail fraction by the configured trail count, including when that count is zero
 *
 * Calls using output mode one with placement two/three are intentional no-ops;
 * they retain retail's position/width work. In the stationary branch the six
 * placement-one calls print shadows at X offsets -2 and +2 with blend offsets
 * -2.2, 0, and +2.2 before the final centered text.
 */
void mode4PageCarouselDrawAnimatedEntry_Metropolis(float blend, int entryIndex)
{
    int resolvedPage;
    int resolvedEntry;
    const void *text;
    int baseX;
    float fade = g_mode4PageCarouselFadeWindow_Metropolis;
    int trailCount = g_mode4PageCarouselTrailCount_Metropolis;
    float step = g_mode4PageCarouselTrailStep_Metropolis;
    unsigned int textColor = g_mode4PageCarouselTextColor_Metropolis;

    if (!mode4PageCarouselResolveEntryOffset_Metropolis(
            entryIndex, &resolvedPage, &resolvedEntry))
        return;
    text = mode4PageCarouselLookupAssetHandle_Metropolis(
        mode4PageCarouselPageTable_Metropolis[resolvedPage].field[1] + resolvedEntry);
    baseX = mode4PageCarouselPageTable_Metropolis[
        mode4PageCarouselPageIndex_Metropolis].field[5] +
        entryIndex * mode4PageCarouselPageTable_Metropolis[
            mode4PageCarouselPageIndex_Metropolis].field[8];

    if (blend > 1.0f - fade) {
        float phase = mode4ClampUnit((blend - 1.0f + fade) / fade);
        int i;
        mode4PageCarouselResolveTextX_Metropolis(
            phase, text, 3, textColor, baseX, 1);
        if (trailCount >= 0) {
            for (i = trailCount; i >= 0; --i) {
                float alphaF = g_mode4PageCarouselTrailAlphaScale_Metropolis *
                    ((float)(trailCount - i) / (float)trailCount);
                float trailPhase = mode4ClampUnit(phase + (float)i * step);
                int alpha = (int)alphaF;
                unsigned int trailColor = 0x80000000u | (unsigned int)alpha |
                    ((unsigned int)alpha << 8) | ((unsigned int)alpha << 16);
                mode4PageCarouselResolveTextX_Metropolis(
                    trailPhase, text, 3, trailColor, baseX, 0);
            }
        }
    } else if (blend < fade) {
        float phase = mode4ClampUnit(blend / fade);
        int i;
        mode4PageCarouselResolveTextX_Metropolis(
            phase, text, 2, textColor, baseX, 1);
        if (trailCount >= 0) {
            for (i = trailCount; i >= 0; --i) {
                float alphaF = g_mode4PageCarouselTrailAlphaScale_Metropolis *
                    ((float)(trailCount - i) / (float)trailCount);
                float trailPhase = mode4ClampUnit(phase - (float)i * step);
                int alpha = (int)alphaF;
                unsigned int trailColor = 0x80000000u | (unsigned int)alpha |
                    ((unsigned int)alpha << 8) | ((unsigned int)alpha << 16);
                mode4PageCarouselResolveTextX_Metropolis(
                    trailPhase, text, 2, trailColor, baseX, 0);
            }
        }
    } else {
        mode4PageCarouselResolveTextX_Metropolis(
            1.0f, text, 0, textColor, baseX, 1);
        mode4PageCarouselResolveTextX_Metropolis(
            -2.2f, text, 1, 0x80000000, baseX - 2, 0);
        mode4PageCarouselResolveTextX_Metropolis(
            0.0f, text, 1, 0x80000000, baseX - 2, 0);
        mode4PageCarouselResolveTextX_Metropolis(
            2.2f, text, 1, 0x80000000, baseX - 2, 0);
        mode4PageCarouselResolveTextX_Metropolis(
            -2.2f, text, 1, 0x80000000, baseX + 2, 0);
        mode4PageCarouselResolveTextX_Metropolis(
            0.0f, text, 1, 0x80000000, baseX + 2, 0);
        mode4PageCarouselResolveTextX_Metropolis(
            2.2f, text, 1, 0x80000000, baseX + 2, 0);
        mode4PageCarouselResolveTextX_Metropolis(
            1.0f, text, 0, textColor, baseX, 0);
    }
}

/* mode4PageCarouselDrawTextEntry  145 instructions
 * contract : (blend,lineIndex) -> void; resolves one entry, lays out its cell, draws a blend-scaled shade, and prints two color/window passes
 * confidence: high -- actual two-argument ABI, resolver/asset flow, GS register, five-lane rectangle, both nine-lane windows, and three-lane color lerps are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Ghidra invented an `entryOffset` integer argument that retail never reads.
 */
void mode4PageCarouselDrawTextEntry_Metropolis(float blend, int lineIndex)
{
    unsigned char window[0x20];
    int resolvedPage;
    int resolvedEntry;
    int currentPage = mode4PageCarouselPageIndex_Metropolis;
    int stride;
    int x;
    const void *text;

    if (!mode4PageCarouselResolveEntryOffset_Metropolis(
            lineIndex, &resolvedPage, &resolvedEntry))
        return;
    text = mode4PageCarouselLookupAssetHandle_Metropolis(
        mode4PageCarouselPageTable_Metropolis[resolvedPage].field[1] + resolvedEntry);
    vaVU0_addGSRegister_Metropolis(0x47, 0x33001);
    stride = mode4PageCarouselPageTable_Metropolis[currentPage].field[8];
    x = mode4PageCarouselPageTable_Metropolis[currentPage].field[5] +
        lineIndex * stride;

    renderDrawSolidRect_Metropolis(
        x + 2, x + stride - 2, 0, g_renderViewportWidth_Metropolis,
        (unsigned int)((int)(blend * 96.0f)) << 24);
    fontSetWindow_Metropolis(
        window, x, x + stride, 0, g_renderViewportWidth_Metropolis,
        g_renderViewportWidth_Metropolis / 2 + 2, x + stride / 2 + 1,
        g_mode4PageCarouselWindowStyle_Metropolis, 3);
    vaFontPrintWindowFunc_Metropolis(
        1.0f, 1.0f, window,
        vaColorLerpFunc_Metropolis(blend, 0, 0x80000000),
        text, -1, 0x80000000ULL);

    fontSetWindow_Metropolis(
        window, x, x + stride, 0, g_renderViewportWidth_Metropolis,
        g_renderViewportWidth_Metropolis / 2, x + stride / 2,
        g_mode4PageCarouselWindowStyle_Metropolis, 3);
    vaFontPrintWindowFunc_Metropolis(
        1.0f, 1.0f, window,
        vaColorLerpFunc_Metropolis(
            blend, g_mode4PageCarouselTextColor_Metropolis & 0xFFFFFF,
            g_mode4PageCarouselTextColor_Metropolis),
        text, -1, 0x80000000ULL);
}

/* mode4PageCarouselDrawCurrentHeader  123 instructions
 * contract : () -> void; prints the current page header, draws six nested shade strips, then repeats the same header print
 * confidence: high -- header asset, nine-lane window, duplicated print, six rectangles, width recurrence, color, and signed division are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
void mode4PageCarouselDrawCurrentHeader_Metropolis(void)
{
    unsigned char window[0x20];
    Mode4PageRecord *page = &mode4PageCarouselPageTable_Metropolis[
        mode4PageCarouselPageIndex_Metropolis];
    const void *text = mode4PageCarouselLookupAssetHandle_Metropolis(page->field[0]);
    int right = page->field[5] - 2;
    int width = page->field[5] - 4;
    int i;

    fontSetWindow_Metropolis(
        window, 0, page->field[5], 0, g_renderViewportWidth_Metropolis,
        g_renderViewportWidth_Metropolis / 2, page->field[4], 18, 1);
    vaFontPrintWindowFunc_Metropolis(
        1.0f, 1.0f, window, g_mode4PageCarouselTextColor_Metropolis,
        text, -1, 0x80000000ULL);

    for (i = 5; i >= 0; --i) {
        renderDrawSolidRect_Metropolis(
            right - width, right, -g_renderViewportWidth_Metropolis,
            g_renderViewportWidth_Metropolis * 2, 0x18000000);
        width = (width * 5) / 6;
    }

    fontSetWindow_Metropolis(
        window, 0, page->field[5], 0, g_renderViewportWidth_Metropolis,
        g_renderViewportWidth_Metropolis / 2, page->field[4], 18, 1);
    vaFontPrintWindowFunc_Metropolis(
        1.0f, 1.0f, window, g_mode4PageCarouselTextColor_Metropolis,
        text, -1, 0x80000000ULL);
}

static int mode4CeilLog2Positive(unsigned int value)
{
    int result = 31 - __builtin_clz(value);
    if ((value & (value - 1)) != 0) ++result;
    return result;
}

/* mode4PageCarouselUploadTextureRect  132 instructions
 * contract : (source,destination,width,height) -> descriptor; emits row DMA/upload packets and packs the GS texture descriptor
 * confidence: high -- four argument lanes, both plzcw-derived exponents, row/byte arithmetic, tag words, eight-lane upload helper, cursor reservation, loop, and descriptor fields are proven
 * matchable: NO -- retail uses MMI `plzcw` for both texture dimensions
 * risks    : width and height are expected positive; zero reaches retail's undefined exponent path, and row/address fields are intentionally narrowed to signed halfwords
 *
 * `func_0x00139ea0` receives eight integer lanes. It owns the 0x60-byte packet
 * body represented by the 24-word cursor advance between the two explicit tags.
 */
unsigned long long mode4PageCarouselUploadTextureRect_Metropolis(
    unsigned int sourceAddress, unsigned int destinationAddress,
    int width, int height)
{
    int widthLog2 = mode4CeilLog2Positive((unsigned int)width);
    int heightLog2 = mode4CeilLog2Positive((unsigned int)height);
    int rowBytes = width * 128;
    int totalBytes = width * height * 4;
    int remaining = (totalBytes - 1 + rowBytes) & -rowBytes;
    int copied = 0;

    while (remaining > 0) {
        unsigned int *packet = g_gifPacketCursor;
        packet[0] = 0x10000006;
        packet[1] = 0;
        packet[2] = 0;
        packet[3] = 0x50000006;
        g_gifPacketCursor = packet + 4;

        func_0x00139ea0(
            g_gifPacketCursor,
            (short)((destinationAddress + (unsigned int)copied) >> 8),
            (short)(width >> 6), 0, 0, 0, (short)width, 32);
        g_gifPacketCursor += 24;

        packet = g_gifPacketCursor;
        packet[0] = (unsigned int)(rowBytes >> 4) | 0x30000000;
        packet[1] = sourceAddress + (unsigned int)copied;
        packet[2] = 0;
        packet[3] = (unsigned int)(rowBytes >> 4) | 0x50000000;
        g_gifPacketCursor = packet + 4;

        remaining -= rowBytes;
        copied += rowBytes;
    }

    return (unsigned long long)(destinationAddress >> 8) |
        ((unsigned long long)(width >> 6) << 14) |
        ((unsigned long long)widthLog2 << 26) |
        ((unsigned long long)heightLog2 << 30) |
        0x400000000ULL;
}
