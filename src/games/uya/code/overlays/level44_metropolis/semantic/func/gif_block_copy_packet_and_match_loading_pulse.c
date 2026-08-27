/* Unnamed GIF block-copy packet and match-loading pulse helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_gifPacketCursor; /* 0x249150 */
extern void memCopyBlock16_Metropolis(
    void *dst, const void *src, int bytes);                           /* 0x451e40 */

extern int g_matchLoadingPulseAlpha_Metropolis;       /* 0x246840 */
extern int g_matchLoadingPulseDirection_Metropolis;   /* 0x246844 */
extern float g_matchLoadingTextVerticalScale_Metropolis; /* 0x246848 */
extern int g_renderViewportHeight_Metropolis;         /* 0x240484 */
extern const char *g_loadingTextByVariant_Metropolis[4]; /* 0x2467a0 */
extern unsigned char g_loadingAssetVariant_Metropolis;  /* 0x1a5a47 */
extern void fontPrintCenteredScaledAlt_Metropolis(
    float scale, int x, int y, unsigned int color,
    const char *text, int length);                                   /* 0x4564e0 */

/* func_004C1498  41 instructions
 * contract : (packet tag bits, qword source, qword count) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : count is unchecked and all count arithmetic wraps at 32 bits
 *
 * ## THE GLOBAL CURSOR IS PUBLISHED BEFORE THE PAYLOAD COPY
 *
 * Retail emits a four-word DMA/GIF header, advances the cursor by one qword,
 * copies count qwords, then advances it again by count qwords. Header count is
 * independently ORed into word 0 and shifted into word 3.
 */
void func_004C1498(
    unsigned int tagBits, const void *source, unsigned int qwordCount)
{
    unsigned int *packet = g_gifPacketCursor;
    unsigned int bytes = qwordCount << 4;

    packet[0] = qwordCount | 0x10000000u;
    packet[1] = 0;
    packet[2] = 0x01000404u;
    packet[3] = tagBits | (qwordCount << 16) | 0x6C000000u;
    g_gifPacketCursor = packet + 4;
    memCopyBlock16_Metropolis(g_gifPacketCursor, source, (int)bytes);
    g_gifPacketCursor += bytes / 4;
}

/* func_0053EDC8  41 instructions
 * contract : (pointer to centered x coordinate) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : language selector is unchecked and pulse arithmetic wraps at 32 bits
 *
 * ## COLOR USES THE OLD ALPHA; DIRECTION TESTS THE NEW ALPHA
 *
 * This is the match-setup counterpart to the level-loading pulse. It reflects
 * below 32 and at/above 129, truncates scaled viewport height regardless of
 * FCSR rounding mode, and passes the hidden `$t0=-1` font length.
 */
void func_0053EDC8(const int *centerX)
{
    int oldAlpha = g_matchLoadingPulseAlpha_Metropolis;
    int nextAlpha = oldAlpha + g_matchLoadingPulseDirection_Metropolis * 2;
    unsigned int color = ((unsigned int)oldAlpha << 24) | 0x0066CCFFu;
    int y;

    g_matchLoadingPulseAlpha_Metropolis = nextAlpha;
    if (nextAlpha < 32)
        g_matchLoadingPulseDirection_Metropolis = 1;
    else if (nextAlpha >= 129)
        g_matchLoadingPulseDirection_Metropolis = -1;

    y = (int)(g_matchLoadingTextVerticalScale_Metropolis *
              (float)g_renderViewportHeight_Metropolis);
    fontPrintCenteredScaledAlt_Metropolis(
        1.2f, *centerX, y, color,
        g_loadingTextByVariant_Metropolis[g_loadingAssetVariant_Metropolis],
        -1);
}
