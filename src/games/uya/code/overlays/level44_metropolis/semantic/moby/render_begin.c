/* Moby render pass setup and dynamic-class test (Task 13, semantic reconstruction
 * -- not linked). */
#include "uya_overlay_types.h"

/* Pool bounds held gp-relative, distinct from the absolute 0x2485dc/e4 pair the
 * traversal functions use. Two sets of bounds for one pool; which is authoritative
 * is not established here. */
extern Moby *g_mobyRangeLow;    /* %gp_rel 0x1dcd4c */
extern Moby *g_mobyRangeHigh;   /* %gp_rel 0x1dcd54 */

/* mobyIsDynamicClassTag9  20 instructions
 * contract : (Moby *m) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A pointer-range check followed by a class-tag test. The range guard is what makes
 * this safe to call on an arbitrary pointer: anything outside the moby pool is
 * rejected before `pClass` is dereferenced.
 *
 * `pClass[+0x46] == 9` is the tag. The same byte is tested against **5** by
 * `attachedMobyTargetIsEligible`, so +0x46 is a small class-kind enum with at least
 * two attested values rather than a boolean.
 *
 * Note both bounds are compared with `sltu` -- unsigned -- so a pointer above 2 GB
 * would not wrap into range. Signed comparisons here would admit exactly that.
 */
int mobyIsDynamicClassTag9_Metropolis(Moby *m)
{
    if (m == 0) {
        return 0;
    }
    if ((unsigned int)m < (unsigned int)g_mobyRangeLow) {
        return 0;
    }
    if ((unsigned int)g_mobyRangeHigh < (unsigned int)m) {
        return 0;
    }
    if (m->pClass == 0) {
        return 0;
    }
    return *((unsigned char *)m->pClass + 0x46) == 9;
}

extern void gfxEmitFrameDmaRefTag_Metropolis(void *tag, unsigned short count);
extern void gfxKickVu1Microprogram_Metropolis(void *program);
extern void vaVU0_addGSRegister_Metropolis(int reg, int value);

extern unsigned short g_gfxFrameTagCount;      /* 0x110780 */
extern unsigned char g_gfxFrameTag[];          /* 0x110790 */
extern unsigned char g_mobyVu1Program[];       /* 0x100080 */
extern unsigned char g_mobyRenderDeferredList[];   /* 0x28f920 */

extern int g_mobyRenderPassKind;        /* 0x2481d8 */
extern void *g_mobyRenderCursor;        /* 0x249150 */
extern void *g_mobyRenderCursorSaved;   /* 0x2485d0 */
extern void *g_mobyRenderPacketBase;    /* 0x2481f8 */
extern void *g_mobyRenderPacketCursor;  /* 0x249154 */
extern void *g_mobyRenderVuConstants;   /* 0x2481f0 */
extern void *g_mobyRenderVuSaved;       /* 0x2485d8 */
extern int g_mobyRenderOverlayPending;  /* 0x248624 */
extern void *g_mobyRenderOverlayEnd;    /* 0x248628 */
extern int g_gfxPacketWatermark;        /* 0x240470 */
extern int g_gfxPacketLimit;            /* 0x240474 */

/* mobyRenderBeginPass  47 instructions
 * contract : (void) -> void
 * confidence: medium-high on the globals, high on the structure
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : this function is almost entirely global assignment -- eleven stores to
 *            absolute addresses, several of which are read by no function
 *            reconstructed so far. The names below are positional, derived from
 *            what mobyRenderFlushPass and mobyRenderDrawRange do with the same
 *            addresses, and should be treated as labels rather than claims.
 *
 * Sets up one moby render pass: emit a DMA reference tag, kick the VU1
 * microprogram, push a GS register, then snapshot and advance several cursors.
 *
 * ## It calls VU helpers without containing VU instructions
 *
 * `gfxKickVu1Microprogram` and `vaVU0_addGSRegister` are ordinary calls; nothing
 * here is COP2. That is why this function is reconstructable while
 * mobyRefreshTransformBoundsOnly is not -- the distinction is what the *body*
 * contains, not what it arranges for.
 *
 * ## The cursor is saved before being advanced by 0x10
 *
 * 0x249150 is copied to 0x2485d0 and then incremented, which pairs with
 * mobyRenderDrawRange decrementing 0x2485d8 by the same 0x10 without incrementing
 * it. The two halves of that bracket live in different functions, so neither
 * balances on its own.
 *
 * The packet limit at 0x240474 is copied into the watermark at 0x240470,
 * re-arming a high-water mark for the frame.
 */
void mobyRenderBeginPass_Metropolis(void)
{
    void *cursor;

    gfxEmitFrameDmaRefTag_Metropolis(g_gfxFrameTag, g_gfxFrameTagCount);
    g_mobyRenderPassKind = 6;
    gfxKickVu1Microprogram_Metropolis(g_mobyVu1Program);
    vaVU0_addGSRegister_Metropolis(0x47, 0x5360B);

    cursor = g_mobyRenderCursor;
    g_mobyRenderCursorSaved = cursor;
    g_gfxPacketWatermark = g_gfxPacketLimit;
    g_mobyRenderCursor = (char *)cursor + 0x10;

    g_mobyRenderOverlayEnd = g_mobyRenderDeferredList;
    g_mobyRenderPacketCursor = (char *)g_mobyRenderPacketBase + 0xFFFF0000;
    g_mobyRenderVuSaved = g_mobyRenderVuConstants;
    g_mobyRenderOverlayPending = 0;
}
