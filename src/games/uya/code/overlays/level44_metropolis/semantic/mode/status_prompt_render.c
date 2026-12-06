/* Overlay status-prompt text selection and rendering (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct ModePromptWindow {
    short field00;
    short viewportHeight;
    short top;
    short bottom;
    short width;
    short horizontalInset;
    int reserved0C;
    short verticalInset;
    short flags;
    int reserved14;
    int reserved18;
} ModePromptWindow;

extern int g_modeMainState_Metropolis;                                  /* 0x25b740 */
extern int g_modeOverlayMainField44_Metropolis;                         /* 0x25b744 */
extern int g_modeOverlayScratchA_Metropolis[4];                         /* 0x25b75c */
extern unsigned short g_modeOverlayPromptRendered_Metropolis;           /* 0x25b77c */
extern unsigned short g_modeOverlaySuppressBackdrop_Metropolis;         /* 0x25b77e */
extern int g_modeOverlayCurrentStreamState_Metropolis;                  /* 0x242a90 */
extern int g_modeOverlayState_Metropolis;                               /* 0x240578 */
extern short g_renderViewportHeight_Metropolis;                         /* 0x240484 */
extern unsigned char g_modeOverlayOnlineVariant_Metropolis;             /* 0x242b2c */
extern unsigned char g_modeOverlayAlternateVariant_Metropolis;          /* 0x242b2d */
extern unsigned char g_modeOverlayConfirmActive_Metropolis;             /* 0x2484f0 */
extern unsigned char g_modeOverlaySpecialMessageVariant_Metropolis;     /* 0x243b34 */
extern const char *g_modeOverlayHeaderText_Metropolis;                  /* 0x242a0c */
extern const char *g_modeOverlayFooterText_Metropolis;                  /* 0x242a10 */
extern const char *g_modeOverlayPrimaryText_Metropolis;                 /* 0x242a14 */
extern unsigned char g_modeOverlayPromptOption_Metropolis;              /* 0x242a18 */
extern char g_modeOverlayDefaultTextBuffer_Metropolis[];                /* 0x242a40 */
extern const char g_modeOverlayPromptFormat_Metropolis[];               /* 0x242a48 */
extern int g_modeOverlayWindowUnused_Metropolis;                        /* 0x249250 */
extern float g_modeOverlayWindowPhase_Metropolis;                       /* 0x249254 */

extern void vaDrawScreenOverlay_Metropolis(int r, int g, int b, int a);
extern void vaSetupGifPaging_Metropolis(int mode);
extern void vaVU0_addGSRegister_Metropolis(
    unsigned int reg, unsigned long long value);
extern void vaDoGifPaging_Metropolis(void);
extern void fontSetWindow_Metropolis(
    ModePromptWindow *window, int x0, int x1, int y0, int y1,
    int width, int dynamicY, int inset, int style);
extern const char *uiMsgGetString_Metropolis(int messageId);
extern const char *vaUiMsgStringFunc_Metropolis(int messageId);
extern void vaFontSet_Metropolis(int font);
extern void uiDrawHudPromptText_Metropolis(
    ModePromptWindow *window, unsigned long long color,
    const char *primary, int a, int b, int maxLength, int reserved,
    const char *header, const char *footer, int option);
extern void frameNoopCallback_Metropolis(void);
extern void func_0x0011d534(void *dst, int value, int bytes);
extern void func_0x00120048(
    char *dst, const char *format, const char *left,
    int markerA, int markerB, const char *right);

/* modeOverlayRenderStatusPrompt  371 instructions
 * contract : () -> void; selects state-specific prompt strings, builds its text window, and emits the overlay prompt page
 * confidence: high -- all state cases, message IDs, formatting lanes, window bytes, wide draw ABIs, colors, and paging exits are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the state-1 path trusts a global writable formatting buffer and external string pointers
 *
 * ## THE TWO TEXT HELPERS ARE FAR WIDER THAN GHIDRA REPORTED
 *
 * `fontSetWindow` forwards nine integer arguments, including `$t0..$t3` and a stack style value.
 * `uiDrawHudPromptText` receives ten: eight register lanes plus footer and option on the stack.
 * Ghidra showed four arguments for each. The two formatted state cases also pass six lanes to the
 * formatter: destination, format, left string, two literal-one marker values, and right string.
 *
 * ## STATE NINE AND TEN DIFFER ONLY IN THEIR FOOTER LANE
 *
 * Both use color `0xffffffff80f0f0f0`, the same custom/default primary text, and option byte
 * 0x242a18. State nine resolves both header 0x8e2 and footer 0x8df; state ten passes a null footer.
 * Neither fallback string is written back to its nominal cache slot.
 *
 * ## THE DETAILED WINDOW IS COPIED AS EXACTLY 28 BYTES
 *
 * Retail clears a 28-byte seed, writes seven halfwords, then transfers it to the draw window with
 * unaligned `ldl/ldr/sdl/sdr` pairs plus a final `lwl/lwr/swl/swr`. The semantic struct assignment
 * represents that exact 28-byte copy. A load from 0x249250 during the special-window path is dead
 * and retained explicitly below.
 */
void modeOverlayRenderStatusPrompt_Metropolis(void)
{
    ModePromptWindow window;
    const char *primary;
    const char *header;
    const char *footer;

    if (g_modeOverlaySuppressBackdrop_Metropolis == 0)
        vaDrawScreenOverlay_Metropolis(0, 0, 0, 0x30);
    if (g_modeOverlayPromptRendered_Metropolis != 0)
        return;

    vaSetupGifPaging_Metropolis(0);
    vaVU0_addGSRegister_Metropolis(0x42, 0x8000000044ULL);
    vaVU0_addGSRegister_Metropolis(0x47, 0x5360B);

    if (g_modeMainState_Metropolis == 9 ||
        g_modeMainState_Metropolis == 10) {
        int dynamicY = (int)(g_modeOverlayWindowPhase_Metropolis *
                             100.0f + 0.5f + 0.0f);
        (void)g_modeOverlayWindowUnused_Metropolis;
        fontSetWindow_Metropolis(
            &window, 0xF0, 0x1E0, 0x4C, 0x1B4,
            0x100, dynamicY, 0x10, 3);

        header = g_modeOverlayHeaderText_Metropolis;
        if (header == 0)
            header = uiMsgGetString_Metropolis(0x8E2);
        footer = 0;
        if (g_modeMainState_Metropolis == 9) {
            footer = g_modeOverlayFooterText_Metropolis;
            if (footer == 0)
                footer = uiMsgGetString_Metropolis(0x8DF);
        }
        primary = g_modeOverlayPrimaryText_Metropolis;
        if (primary == 0)
            primary = uiMsgGetString_Metropolis(0x17C);

        vaFontSet_Metropolis(1);
        uiDrawHudPromptText_Metropolis(
            &window, 0xFFFFFFFF80F0F0F0ULL, primary,
            1, 1, -1, 0, header, footer,
            g_modeOverlayPromptOption_Metropolis);
        vaDoGifPaging_Metropolis();
        return;
    }

    if (g_modeMainState_Metropolis == 1 &&
        g_modeOverlayCurrentStreamState_Metropolis == -2 &&
        g_modeOverlayScratchA_Metropolis[0] > 0) {
        ModePromptWindow seed;
        int headerId = 0;
        int footerId = 0;
        int draw = 1;
        char formatted[512];

        primary = g_modeOverlayDefaultTextBuffer_Metropolis;
        frameNoopCallback_Metropolis();

        switch (g_modeOverlayState_Metropolis) {
        case 3:
            headerId = 0x8DE;
            primary = uiMsgGetString_Metropolis(0x194);
            if (g_modeOverlayMainField44_Metropolis != 0)
                headerId = 0;
            break;
        case 4:
        case 5:
        case 6:
            if (g_modeOverlayOnlineVariant_Metropolis != 0 &&
                g_modeOverlayConfirmActive_Metropolis == 0) {
                primary = uiMsgGetString_Metropolis(0x19B);
                headerId = 0x8E2;
                footerId = 0x8DF;
            } else if (g_modeOverlayAlternateVariant_Metropolis != 0) {
                primary = uiMsgGetString_Metropolis(0x19B);
                headerId = 0x8E2;
            } else if (g_modeOverlayConfirmActive_Metropolis != 0) {
                primary = uiMsgGetString_Metropolis(0x195);
                headerId = 0x11E8;
            } else {
                primary = uiMsgGetString_Metropolis(0x19D);
                headerId = 0x254;
                footerId = 0x194A;
            }
            break;
        case 7:
            primary = uiMsgGetString_Metropolis(0x195);
            headerId = 0x11E8;
            break;
        case 8:
            primary = uiMsgGetString_Metropolis(0x1A3);
            headerId = 0x8E3;
            footerId = 0x8DF;
            break;
        case 9:
        case 10:
            primary = uiMsgGetString_Metropolis(0x1AD);
            break;
        case 0xC:
        case 0xD:
        case 0x1F:
        case 0x20:
            primary = uiMsgGetString_Metropolis(0x1AF);
            break;
        case 0xE:
            if (g_modeOverlayConfirmActive_Metropolis != 0)
                break;
            /* fall through */
        case 0xF:
            primary = uiMsgGetString_Metropolis(0x19F);
            headerId = 0x8E3;
            footerId = 0x8DF;
            break;
        case 0x10:
        case 0x11:
            primary = uiMsgGetString_Metropolis(0x1AE);
            break;
        case 0x13:
            primary = uiMsgGetString_Metropolis(0x1B0);
            headerId = 0x8DE;
            break;
        case 0x14:
            primary = uiMsgGetString_Metropolis(0x1B2);
            headerId = 0x8DE;
            break;
        case 0x15:
            if (g_modeOverlayConfirmActive_Metropolis == 0 &&
                g_modeOverlayOnlineVariant_Metropolis != 0) {
                const char *left = uiMsgGetString_Metropolis(0x198);
                const char *right = uiMsgGetString_Metropolis(0x19A);
                func_0x00120048(
                    formatted, g_modeOverlayPromptFormat_Metropolis,
                    left, 1, 1, right);
                primary = formatted;
                headerId = 0x8E2;
                footerId = 0x8DF;
            } else {
                primary = uiMsgGetString_Metropolis(
                    g_modeOverlayConfirmActive_Metropolis == 0 ? 0x198 : 0x195);
                headerId = 0x11E8;
            }
            break;
        case 0x16:
            primary = uiMsgGetString_Metropolis(0x1B1);
            headerId = 0x8DE;
            break;
        case 0x17:
        case 0x1E:
            primary = uiMsgGetString_Metropolis(0x1AC);
            break;
        case 0x18:
            primary = uiMsgGetString_Metropolis(0x1B2);
            headerId = 0x8DE;
            break;
        case 0x19:
        case 0x1D:
            if (g_modeOverlaySpecialMessageVariant_Metropolis != 0)
                primary = vaUiMsgStringFunc_Metropolis(0x1EBB);
            else
                primary = uiMsgGetString_Metropolis(0x1AB);
            break;
        case 0x1A:
            primary = uiMsgGetString_Metropolis(0x1A5);
            headerId = 0x8E2;
            footerId = 0x8DF;
            break;
        case 0x1B:
        {
            const char *left = uiMsgGetString_Metropolis(0x1A1);
            const char *right = uiMsgGetString_Metropolis(0x11E8);
            func_0x00120048(
                formatted, g_modeOverlayPromptFormat_Metropolis,
                left, 1, 1, right);
            primary = formatted;
            headerId = 0x8E2;
            footerId = 0x8DF;
            break;
        }
        case 0x21:
            primary = uiMsgGetString_Metropolis(0x11E9);
            headerId = 0x8E3;
            footerId = 0x8DF;
            break;
        default:
            draw = 0;
            break;
        }

        if (draw) {
            func_0x0011d534(&seed, 0, 0x1C);
            seed.viewportHeight = g_renderViewportHeight_Metropolis;
            seed.top = 0x4C;
            seed.bottom = 0x1B4;
            seed.width = 0x100;
            seed.horizontalInset = 0x68;
            seed.verticalInset = 0x10;
            seed.flags = 1;
            window = seed;

            header = headerId != 0 ? uiMsgGetString_Metropolis(headerId) : 0;
            footer = footerId != 0 ? uiMsgGetString_Metropolis(footerId) : 0;
            vaFontSet_Metropolis(1);
            uiDrawHudPromptText_Metropolis(
                &window, 0xFFFFFFFF8066CCFFULL, primary,
                1, 1, -1, 0, header, footer, 0);
        }
    }

    vaDoGifPaging_Metropolis();
}
