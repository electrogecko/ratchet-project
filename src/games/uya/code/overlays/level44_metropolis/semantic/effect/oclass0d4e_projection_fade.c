/* OClass 0d4e projection-global fade
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vaFastDecTimeInt_Metropolis(int *timer);               /* 0x451b78 */
extern void renderRefreshProjectionScalars_Metropolis(void);       /* 0x448e00 */

extern unsigned char g_projectionSourceRed;    /* 0x2480e4 */
extern unsigned char g_projectionSourceGreen;  /* 0x2480e5 */
extern unsigned char g_projectionSourceBlue;   /* 0x2480e6 */
extern float g_projectionSource228;             /* 0x2480e8 */
extern float g_projectionSource22c;             /* 0x2480ec */
extern float g_projectionSource238;             /* 0x2480f0 */
extern float g_projectionSource23c;             /* 0x2480f4 */

extern float g_projectionRuntime228;            /* 0x259ba8 */
extern float g_projectionRuntime22c;            /* 0x259bac */
extern float g_projectionRuntime238;            /* 0x259bb8 */
extern float g_projectionRuntime23c;            /* 0x259bbc */
extern int g_projectionRuntimeRed;               /* 0x259bd0 */
extern int g_projectionRuntimeGreen;             /* 0x259bd4 */
extern int g_projectionRuntimeBlue;              /* 0x259bd8 */

/* effectOClass0d4eApplyProjectionFade  360 bytes / 90 instructions
 * contract : (void *pvars) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : projection-global field roles beyond RGB remain unnamed
 *
 * ## THE TIMER IS DECREMENTED BEFORE THE FRACTION IS COMPUTED
 *
 * A nonpositive entry timer does nothing. Otherwise `vaFastDecTimeInt` runs first and the updated
 * signed integer is divided by 30. No clamp follows, so a large or negative post-decrement value
 * extrapolates every interpolation.
 *
 * RGB moves from three source bytes toward 255. The conversion is explicitly `trunc.w.s`; the
 * FCSR-dependent ROUND/FLOOR branches in Ghidra do not exist. Runtime `+0x228` moves toward zero,
 * `+0x238` toward 255, `+0x23c` toward 100, and `+0x22c` toward
 * `pvars[+0x48] * 1024 * 0.4`. Projection scalars refresh only on the active-timer path.
 */
void effectOClass0d4eApplyProjectionFade_Metropolis(void *pvarsPtr)
{
    unsigned char *pvars = (unsigned char *)pvarsPtr;
    int *timer = (int *)(pvars + 0x4C);
    float fraction;
    float red, green, blue;
    float source;
    if (*timer <= 0) return;

    vaFastDecTimeInt_Metropolis(timer);
    fraction = (float)*timer / 30.0f;
    red = (float)g_projectionSourceRed +
          (255.0f - (float)g_projectionSourceRed) * fraction;
    green = (float)g_projectionSourceGreen +
            (255.0f - (float)g_projectionSourceGreen) * fraction;
    blue = (float)g_projectionSourceBlue +
           (255.0f - (float)g_projectionSourceBlue) * fraction;

    source = g_projectionSource228;
    g_projectionRuntime228 = source + (0.0f - source) * fraction;
    g_projectionRuntimeRed = (int)red;
    g_projectionRuntimeGreen = (int)green;
    g_projectionRuntimeBlue = (int)blue;

    source = g_projectionSource238;
    g_projectionRuntime238 = source + (255.0f - source) * fraction;
    source = g_projectionSource23c;
    g_projectionRuntime23c = source + (100.0f - source) * fraction;
    source = g_projectionSource22c;
    g_projectionRuntime22c = source +
        (*(float *)(pvars + 0x48) * 1024.0f * 0.4f - source) * fraction;
    renderRefreshProjectionScalars_Metropolis();
}
