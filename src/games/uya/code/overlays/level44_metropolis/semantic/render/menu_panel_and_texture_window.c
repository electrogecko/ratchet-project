/* Menu-panel animation and texture-window packet construction (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct RenderPacketQword {
    unsigned long long lo;
    unsigned long long hi;
} RenderPacketQword;

extern unsigned int *g_renderGifPacketCursor_Metropolis;                 /* 0x249150 */
extern int g_renderMenuPanelRequested_Metropolis;                        /* 0x24805c */
extern int g_renderMenuPanelStep_Metropolis;                             /* 0x248060 */
extern unsigned char g_renderWideLayoutEnabled_Metropolis;               /* 0x1a5a3d */
extern RenderPacketQword g_renderSolidRectTemplateA_Metropolis;           /* 0x2445a0 */
extern RenderPacketQword g_renderSolidRectTemplateB_Metropolis;           /* 0x2445b0 */
extern int g_renderScreenXMinPacked_Metropolis;                          /* 0x240490 */
extern int g_renderScreenYMinPacked_Metropolis;                          /* 0x240494 */
extern int g_renderScreenXMaxPacked_Metropolis;                          /* 0x240498 */
extern int g_renderScreenYMaxPacked_Metropolis;                          /* 0x24049c */

extern unsigned long long g_renderTextureWindowTex0_Metropolis;          /* 0x240500 */
extern short g_renderTextureWindowWidth_Metropolis;                      /* 0x228860 */
extern short g_renderTextureWindowHeight_Metropolis;                     /* 0x228862 */
extern short g_renderTextureWindowFormat_Metropolis;                     /* 0x228864 */
extern short g_renderTextureWindowBasePage_Metropolis;                   /* 0x228866 */
extern unsigned short g_renderTextureWindowUpperBits_Metropolis;         /* 0x22886c */
extern short g_renderTextureWindowDefaultBase_Metropolis;                /* 0x22886e */
extern void memClearBlock16_Metropolis(void *dst, int bytes);            /* 0x451cb8 */
extern void func_0x00139b38(void *dst, int format, int width, int height);/* 0x139b38 */

#define MENU_PANEL_DEPTH 0x00FFFFF300000000ULL

/* renderTickMenuFadePanel  628 bytes / 157 instructions
 * contract : () -> void; moves a panel step toward 52 or below zero and conditionally emits its four-edge packet
 * confidence: high -- asymmetric step update, wide-layout suppression, templates, eight vertices, and cursor stages are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : negative steps keep decreasing when unrequested; packed coordinates are unmasked
 *
 * ## THE IDLE PATH DOES NOT CLAMP AT ZERO
 *
 * A requested panel increments only while step < 52. An unrequested step returns immediately only
 * when it is exactly zero; every other value is decremented, including negative values. Wide layout
 * suppresses packet output but does not suppress this state update.
 *
 * The eight vertices form four inward-moving edge strips. The step is multiplied by sixteen because
 * these screen bounds are already in GS subpixel coordinates.
 */
void renderTickMenuFadePanel_Metropolis(void)
{
    int step;
    unsigned int *packet;
    RenderPacketQword templateA;
    RenderPacketQword templateB;
    unsigned long long *vertices;

    if (g_renderMenuPanelRequested_Metropolis != 0) {
        step = g_renderMenuPanelStep_Metropolis;
        if (step < 52) {
            g_renderMenuPanelStep_Metropolis = step + 1;
        }
    } else {
        step = g_renderMenuPanelStep_Metropolis;
        if (step == 0) {
            return;
        }
        g_renderMenuPanelStep_Metropolis = step - 1;
    }

    step = g_renderMenuPanelStep_Metropolis;
    if (step == 0 || g_renderWideLayoutEnabled_Metropolis != 0) {
        return;
    }

    packet = g_renderGifPacketCursor_Metropolis;
    packet[0] = 0x10000007;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = 0x50000007;
    templateA = g_renderSolidRectTemplateA_Metropolis;
    templateA.lo = (templateA.lo & ~0xFFFFULL) | 0x8001;
    *(RenderPacketQword *)(packet + 4) = templateA;
    *(unsigned long long *)(packet + 8) = 0x104;
    *(unsigned long long *)(packet + 10) = 0x80000000;
    templateB = g_renderSolidRectTemplateB_Metropolis;
    templateB.lo = (templateB.lo & ~0xFFFFULL) | 0x8008;
    *(RenderPacketQword *)(packet + 12) = templateB;

    vertices = (unsigned long long *)(packet + 16);
    vertices[0] = (long long)g_renderScreenXMinPacked_Metropolis |
                  ((long long)g_renderScreenYMinPacked_Metropolis << 16) | MENU_PANEL_DEPTH;
    vertices[1] = (long long)g_renderScreenXMinPacked_Metropolis |
                  ((long long)(g_renderScreenYMinPacked_Metropolis + step * 16) << 16) | MENU_PANEL_DEPTH;
    vertices[2] = (long long)g_renderScreenXMaxPacked_Metropolis |
                  ((long long)g_renderScreenYMinPacked_Metropolis << 16) | MENU_PANEL_DEPTH;
    vertices[3] = (long long)g_renderScreenXMaxPacked_Metropolis |
                  ((long long)(g_renderScreenYMinPacked_Metropolis + step * 16) << 16) | MENU_PANEL_DEPTH;
    vertices[4] = (long long)g_renderScreenXMaxPacked_Metropolis |
                  ((long long)g_renderScreenYMaxPacked_Metropolis << 16) | MENU_PANEL_DEPTH;
    vertices[5] = (long long)g_renderScreenXMaxPacked_Metropolis |
                  ((long long)(g_renderScreenYMaxPacked_Metropolis - step * 16) << 16) | MENU_PANEL_DEPTH;
    vertices[6] = (long long)g_renderScreenXMinPacked_Metropolis |
                  ((long long)g_renderScreenYMaxPacked_Metropolis << 16) | MENU_PANEL_DEPTH;
    vertices[7] = (long long)g_renderScreenXMinPacked_Metropolis |
                  ((long long)(g_renderScreenYMaxPacked_Metropolis - step * 16) << 16) | MENU_PANEL_DEPTH;
    g_renderGifPacketCursor_Metropolis = packet + 32;
}
/* renderBuildTextureWindowPacket  680 bytes / 170 instructions
 * contract : (widthPow2,heightPow2,basePointer,rightJustify) -> void; configures texture dimensions and emits a 0xf0-byte sampling packet
 * confidence: high -- TEX0 expression, halfword side effects, helper patch, alternate base formula, packet span, and corners are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : variable shifts use the low five bits; negative/oversized exponents and arithmetic overflow are accepted
 *
 * Width exponent minus six is clamped to a minimum of one for the TEX0 width field, but the stored
 * pixel width still uses `1 << widthPow2`. Right justification subtracts four times the texture byte
 * footprint, with width+height capped only above at sixteen, then converts the result to 8 KiB pages.
 *
 * Retail clears all 0xf0 output bytes before writing. It publishes the cursor at intermediate
 * +0x10, +0x20, and +0xa0 positions around the helper-built block before the final +0xf0 position.
 */
void renderBuildTextureWindowPacket_Metropolis(
    int widthPow2, int heightPow2, int basePointer, int rightJustify)
{
    unsigned int *packet = g_renderGifPacketCursor_Metropolis;
    unsigned char *base = (unsigned char *)packet;
    unsigned long long *words;
    int texWidthField = widthPow2 - 6;
    int footprintShift;
    unsigned long long textureBase;

    if (texWidthField < 1) {
        texWidthField = 1;
    }
    g_renderTextureWindowTex0_Metropolis =
        (long long)(basePointer >> 8) |
        ((long long)(1 << (texWidthField & 31)) << 14) |
        ((long long)widthPow2 << 26) |
        ((long long)heightPow2 << 30) |
        0x400000000ULL;
    g_renderTextureWindowBasePage_Metropolis = (short)(basePointer >> 13);
    g_renderTextureWindowWidth_Metropolis = (short)(1 << (widthPow2 & 31));
    g_renderTextureWindowHeight_Metropolis = (short)(1 << (heightPow2 & 31));

    memClearBlock16_Metropolis(packet, 0xF0);
    packet[0] = 0x1000000E;
    packet[1] = 0;
    packet[2] = 0;
    packet[3] = 0x5000000E;
    words = (unsigned long long *)(base + 0x10);
    words[0] = 0x1000000000000008ULL;
    words[1] = 0xE;
    g_renderGifPacketCursor_Metropolis = (unsigned int *)(base + 0x20);

    func_0x00139b38(
        base + 0x20,
        g_renderTextureWindowFormat_Metropolis,
        g_renderTextureWindowWidth_Metropolis,
        g_renderTextureWindowHeight_Metropolis);
    *(unsigned long long *)(base + 0x20) =
        (*(unsigned long long *)(base + 0x20) & 0xFFFFFFFFFFFFFE00ULL) |
        ((unsigned short)g_renderTextureWindowBasePage_Metropolis & 0x1FF);

    if (rightJustify == 0) {
        textureBase = (long long)g_renderTextureWindowDefaultBase_Metropolis |
                      ((unsigned long long)(g_renderTextureWindowUpperBits_Metropolis & 0xF) << 24);
    } else {
        footprintShift = widthPow2 + heightPow2;
        if (footprintShift > 16) {
            footprintShift = 16;
        }
        textureBase = (long long)((basePointer - (4 << (footprintShift & 31))) >> 13) |
                      ((unsigned long long)(g_renderTextureWindowUpperBits_Metropolis & 0xF) << 24);
    }
    *(unsigned long long *)(base + 0x30) = textureBase;

    g_renderGifPacketCursor_Metropolis = (unsigned int *)(base + 0xA0);
    words = (unsigned long long *)(base + 0xA0);
    words[0] = 0x1000000000000001ULL;
    words[1] = 0xE;
    words[2] = 0x30003;
    words[3] = 0x47;
    words[4] = 0x4400000000008001ULL;
    words[5] = 0x4410;
    words[6] = 0x106;
    words[7] = 0;
    words[8] = (long long)(0x8000 - g_renderTextureWindowWidth_Metropolis * 8) |
               ((long long)(0x8000 - g_renderTextureWindowHeight_Metropolis * 8) << 16);
    words[9] = (long long)(0x8000 + g_renderTextureWindowWidth_Metropolis * 8) |
               ((long long)(0x7FF0 + g_renderTextureWindowHeight_Metropolis * 8) << 16);
    g_renderGifPacketCursor_Metropolis = (unsigned int *)(base + 0xF0);
}
