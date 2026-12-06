/* Render blocking black-fade frames and network-wait pulse text (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_renderGifPacketCursor_Metropolis;                 /* 0x249150 */
extern int vaGSFrame_Metropolis;                                        /* 0x248048 */
extern int g_renderNetworkWaitMode_Metropolis;                           /* 0x2405e8 */
extern int g_renderNetworkWaitFrame_Metropolis;                          /* 0x2591b4 */
extern unsigned char g_renderWideLayoutByte_Metropolis;                  /* 0x1a5a3d */
extern int g_renderCurrentFont_Metropolis;                               /* 0x2415f0 */
extern void gfxWaitFrameDmaMask_Metropolis(int mask);                    /* 0x4c13f8 */
extern void func_0x00139e08(int value);                                  /* 0x139e08 */
extern void gfxResetFrameDmaDoubleBuffer_Metropolis(void);               /* 0x4c1210 */
extern void gfxFlushFrameDmaBuffer_Metropolis(void);                     /* 0x4c12d8 */
extern void gfxSwapFrameDmaBuffer_Metropolis(void);                      /* 0x4c1258 */
extern void renderQueueMainDrawEnvPacket_Metropolis(void);               /* 0x459030 */
extern void renderQueueBlendStatePreset_Metropolis(int preset);          /* 0x4590c8 */
extern void renderQueueOverlayDrawEnvPacket_Metropolis(void);            /* 0x459148 */
extern void vaVU0_addGSRegister_Metropolis(
    int reg, unsigned long long value);                                  /* 0x4c1548 */
extern float vaFastCosf_Metropolis(float angle);                         /* 0x4524a8 */
extern unsigned int vaColorLerpFunc_Metropolis(
    float t, unsigned int from, unsigned int to);                         /* 0x453028 */
extern void vaFontSet_Metropolis(int font);                              /* 0x4534e8 */
extern const char *vaUiMsgStringFunc_Metropolis(int messageId);          /* 0x45b988 */
extern void vaFontPrintFunc_Metropolis(
    float x, float y, float scaleX, float scaleY, float spacingX, float spacingY,
    unsigned int color, const char *text, int length, int align,
    int enabled, unsigned long long flags);                              /* 0x453b80 */

/* renderStepBlackFadeFrames  384 bytes / 96 instructions
 * contract : (frameCount) -> void; submits a blocking alpha ramp and leaves the next main/blend state queued
 * confidence: high -- pre/post frame setup, signed loop gate, changing divisor, packet ref, frame-counter delay slots, and final state are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : DMA helpers and packet cursor are trusted; nonpositive input still performs both setup phases
 *
 * ## THE DIVISOR SHRINKS WITH THE LOOP
 *
 * The loop starts at `remaining = frameCount - 1`. Each alpha is
 * `128 - (remaining * 128) / (remaining + 1)`, then remaining decrements. This is not a ramp against
 * a saved original count. The denominator is at least one on every entered iteration. A zero or
 * negative input skips draws but still performs the initial wait/reset and the final wait/reset.
 *
 * Every drawn frame queues main, blend preset one, overlay, GS42 default, GS1 alpha, and a reference
 * to 0x1a3ac0, then waits, increments GS frame before flush, flushes, and swaps. Afterward the routine
 * performs one more wait/increment/reset and queues only main plus blend preset one.
 */
void renderStepBlackFadeFrames_Metropolis(int frameCount)
{
    int remaining = frameCount - 1;

    gfxWaitFrameDmaMask_Metropolis(1);
    func_0x00139e08(0);
    ++vaGSFrame_Metropolis;
    gfxResetFrameDmaDoubleBuffer_Metropolis();

    while (remaining >= 0) {
        int alpha = 128 - (remaining * 128) / (remaining + 1);
        unsigned int *packet;

        renderQueueMainDrawEnvPacket_Metropolis();
        renderQueueBlendStatePreset_Metropolis(1);
        renderQueueOverlayDrawEnvPacket_Metropolis();
        vaVU0_addGSRegister_Metropolis(0x42, 0x0000800000000044ULL);
        vaVU0_addGSRegister_Metropolis(1, (unsigned long long)alpha << 24);
        --remaining;

        packet = g_renderGifPacketCursor_Metropolis;
        packet[0] = 0x30000014;
        packet[1] = 0x001A3AC0;
        packet[2] = 0;
        packet[3] = 0x50000014;
        g_renderGifPacketCursor_Metropolis = packet + 4;

        gfxWaitFrameDmaMask_Metropolis(1);
        func_0x00139e08(0);
        ++vaGSFrame_Metropolis;
        gfxFlushFrameDmaBuffer_Metropolis();
        gfxSwapFrameDmaBuffer_Metropolis();
    }

    gfxWaitFrameDmaMask_Metropolis(1);
    func_0x00139e08(0);
    ++vaGSFrame_Metropolis;
    gfxResetFrameDmaDoubleBuffer_Metropolis();
    renderQueueMainDrawEnvPacket_Metropolis();
    renderQueueBlendStatePreset_Metropolis(1);
}

/* renderDrawNetworkWaitPulseText  352 bytes / 88 instructions
 * contract : () -> void; in mode exactly one, pulses localized message 0x244 between two colors
 * confidence: high -- exact mode gate, signed remainder, clamps, delay-slot wide selection, mixed 12-lane font ABI, and font restore are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : global frame counter is assumed to advance normally; font helpers are trusted
 *
 * ## THE FONT CALL HAS SIX FLOAT AND SIX INTEGER LANES
 *
 * Ghidra collapsed the call to six apparent arguments. Assembly supplies floats
 * `(480, wide?48:90, 1,1,1,1)` in `$f12..$f17` and integers
 * `(color,text,-1,2,1,0x80000000)` in `$a0..$t1`. The 48/90 selection is a `movn` in the
 * lower-clamp branch delay slot and therefore occurs regardless of whether clamping is needed.
 *
 * Pulse input is `clamp((frame % 100)/50 - 1,-1,1)`. Cosine maps it to a 0..1 interpolation
 * between 0x7fe0e0e0 and 0x5f66ccff. Font zero is installed temporarily and the exact previous
 * font global is restored after printing.
 */
void renderDrawNetworkWaitPulseText_Metropolis(void)
{
    float pulse;
    float cosine;
    unsigned int color;
    int previousFont;
    float y;

    if (g_renderNetworkWaitMode_Metropolis != 1)
        return;

    pulse = (float)(g_renderNetworkWaitFrame_Metropolis % 100) / 50.0f - 1.0f;
    y = g_renderWideLayoutByte_Metropolis != 0 ? 48.0f : 90.0f;
    if (pulse < -1.0f)
        pulse = -1.0f;
    if (pulse > 1.0f)
        pulse = 1.0f;
    cosine = vaFastCosf_Metropolis(pulse * 3.1415927f);
    color = vaColorLerpFunc_Metropolis(
        (cosine + 1.0f) * 0.5f, 0x7FE0E0E0, 0x5F66CCFF);

    previousFont = g_renderCurrentFont_Metropolis;
    vaFontSet_Metropolis(0);
    vaFontPrintFunc_Metropolis(
        480.0f, y, 1.0f, 1.0f, 1.0f, 1.0f,
        color, vaUiMsgStringFunc_Metropolis(0x244), -1, 2, 1, 0x80000000ULL);
    vaFontSet_Metropolis(previousFont);
}
