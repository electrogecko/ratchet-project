/* Loading-text viewport scaling and draw dispatch
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern int g_screenWidth_Metropolis;                 /* 0x240480 */
extern int g_screenHeight_Metropolis;                /* 0x240484 */
extern float g_funcLoadingTextLeft_Metropolis;       /* 0x246804 */
extern float g_funcLoadingTextTop_Metropolis;        /* 0x246808 */
extern float g_funcLoadingTextRight_Metropolis;      /* 0x24680c */
extern float g_funcLoadingTextBottom_Metropolis;     /* 0x246810 */
extern char g_funcLoadingText_Metropolis[];          /* 0x34fc20 */

extern unsigned int func_0x00120884(const void *text);
extern void func_00456210(
    int left, int top, int right, int bottom,
    unsigned int color, const void *text, unsigned int fontState);

/* func_0053E5F0  51 instructions
 * contract : scale normalized loading-text bounds to the viewport and draw
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : float conversion follows the live EE FCSR rounding mode
 *
 * ## SCALES FOUR TEXT BOUNDS AND DRAWS THE FIXED LOADING STRING
 *
 * Left/right are multiplied by screen width and top/bottom by screen height.
 * Retail converts each with `cvt.w.s`, so `lrintf` documents dependence on the
 * current rounding mode. The fixed string is measured first, then drawn with
 * packed color 0x8066ccff through a seven-register font helper convention.
 */
void func_0053E5F0(void)
{
    int left = (int)lrintf(g_funcLoadingTextLeft_Metropolis * g_screenWidth_Metropolis);
    int top = (int)lrintf(g_funcLoadingTextTop_Metropolis * g_screenHeight_Metropolis);
    int right = (int)lrintf(g_funcLoadingTextRight_Metropolis * g_screenWidth_Metropolis);
    int bottom = (int)lrintf(g_funcLoadingTextBottom_Metropolis * g_screenHeight_Metropolis);
    unsigned int fontState = func_0x00120884(g_funcLoadingText_Metropolis);

    func_00456210(
        left, top, right, bottom,
        0x8066CCFFu, g_funcLoadingText_Metropolis, fontState);
}
