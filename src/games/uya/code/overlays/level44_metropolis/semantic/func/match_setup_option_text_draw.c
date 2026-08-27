/* Match-setup option label/value drawing
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern int g_screenWidth_Metropolis;                    /* 0x240480 */
extern int g_screenHeight_Metropolis;                   /* 0x240484 */
extern float g_funcMatchSetupBaseY_Metropolis;          /* 0x24684c */
extern float g_funcMatchSetupColumnWidth_Metropolis;    /* 0x246850 */
extern float g_funcMatchSetupRowSpacing_Metropolis;     /* 0x246858 */
extern float g_funcMatchSetupBaseX_Metropolis;          /* 0x24685c */
extern float g_funcMatchSetupFontScale_Metropolis;      /* 0x246880 */
extern unsigned char g_funcMatchSetupTextState_Metropolis[]; /* 0x34f680 */

extern void fontPrintScaled_Metropolis(
    float x, float y, float scale,
    unsigned int color, const char *text, int length);
extern void font1PrintRightAligned_Metropolis(
    int x, int y, unsigned int color, const char *text, int length);

static const char *funcMatchSetupLabel(unsigned char *state, int row)
{
    if (row < 4)
        return (const char *)(state + 0x2E0 + row * 0x20);
    return (const char *)(state + 0x1E0 + (row - 4) * 0x20);
}

static const char *funcMatchSetupValue(unsigned char *state, int row)
{
    static const unsigned short offsets[4] = {0x40, 0x180, 0x1C0, 0x1A0};
    unsigned int offset = offsets[row];

    if (row == 0)
        offset += *(int *)(state + 0x0C) * 0x20;
    return (const char *)(state + offset);
}

/* func_0053F1F0  374 instructions
 * contract : no arguments -> draw every enabled match-setup option row
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : selector and fixed text buffers are unchecked; cvt.w.s follows live FCSR rounding
 *
 * ## DRAWS ELEVEN CONDITIONAL LABELS AND RIGHT-ALIGNS VALUES FOR THE FIRST FOUR
 *
 * Bytes 0..10 at 0x34f680 suppress their corresponding rows when nonzero. Each
 * visible row computes integer screen coordinates from normalized layout globals,
 * then prints its fixed 0x20-byte label. Rows zero through three also print a
 * right-aligned value; row zero selects one of a contiguous value bank via +0x0c.
 */
void func_0053F1F0(void)
{
    unsigned char *state = g_funcMatchSetupTextState_Metropolis;
    int left = (int)lrintf(
        g_funcMatchSetupBaseX_Metropolis * g_screenWidth_Metropolis);
    int right = (int)lrintf(
        (g_funcMatchSetupBaseX_Metropolis +
         g_funcMatchSetupColumnWidth_Metropolis) * g_screenWidth_Metropolis);
    int row;

    for (row = 0; row < 11; ++row) {
        int y;

        if (state[row] != 0)
            continue;
        y = (int)lrintf(
            (g_funcMatchSetupBaseY_Metropolis +
             g_funcMatchSetupRowSpacing_Metropolis * (float)row) *
            g_screenHeight_Metropolis);
        fontPrintScaled_Metropolis(
            (float)left, (float)y, g_funcMatchSetupFontScale_Metropolis,
            0x8066CCFFu, funcMatchSetupLabel(state, row), -1);
        if (row < 4) {
            font1PrintRightAligned_Metropolis(
                right, y, 0x8066CCFFu, funcMatchSetupValue(state, row), -1);
        }
    }
}
