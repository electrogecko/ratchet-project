/* Render screen-insert and repeating Visibomb horizontal-band effects (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct RenderScreenEffectRecord {
    unsigned int unknown00;
    unsigned int backgroundRgba;          /* +0x04 */
    unsigned long long backgroundGs42;    /* +0x08 */
    int firstBandWidth;                   /* +0x10 */
    unsigned int firstBandRgba;           /* +0x14 */
    unsigned long long firstBandGs42;     /* +0x18 */
    int secondBandWidth;                  /* +0x20 */
    unsigned int secondBandRgba;          /* +0x24 */
    unsigned long long secondBandGs42;    /* +0x28 */
} RenderScreenEffectRecord;

extern RenderScreenEffectRecord *g_renderVisibombEffectRecord_Metropolis;/* 0x242688 */
extern short g_renderScreenWidth_Metropolis;                             /* 0x228850 */
extern short g_renderScreenHeight_Metropolis;                            /* 0x228852 */
extern int g_renderDynamicModelGsBase_Metropolis;                        /* 0x1fc5d8 */
extern void vaVU0_addGSRegister_Metropolis(
    int reg, unsigned long long value);                                  /* 0x4c1548 */
extern void renderDrawSolidRect_Metropolis(
    int top, int bottom, int left, int right, unsigned int rgba);        /* 0x44c990 */

#define GS42_EFFECT_MASK 0x000000FF000000FFULL
#define GS42_DEFAULT     0x0000800000000044ULL

/* renderDrawVisibombScreenEffect  384 bytes / 96 instructions
 * contract : () -> void; fills the screen background and repeats two configurable horizontal bands
 * confidence: high -- record pointer/offsets, hidden solid-rect color lane, masks, signed dimensions, clamping, and loop updates are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : record pointer and band widths are trusted; nonpositive combined width can make the loop nonterminating
 *
 * ## INVISIBLE BANDS STILL ADVANCE AND MAY STILL CHANGE GS STATE
 *
 * Each GS-state word is applied when nonzero, independently of its paired color's alpha byte.
 * A band with zero alpha skips drawing but its width still advances the cursor. Each drawn endpoint
 * is clamped to `screenHeight - 1`; band sizes themselves are not clamped. If screen height is
 * positive and the two sizes fail to advance the cursor beyond it, the retail loop does not end.
 *
 * Ghidra omitted the fifth `renderDrawSolidRect` argument at every call. Assembly zero-extends the
 * full 32-bit RGBA word into `$t0`; drawing is gated only by `(rgba & 0xff000000) != 0`.
 */
void renderDrawVisibombScreenEffect_Metropolis(void)
{
    RenderScreenEffectRecord *effect = g_renderVisibombEffectRecord_Metropolis;
    int height = g_renderScreenHeight_Metropolis;
    int y = 0;

    if (effect->backgroundGs42 != 0)
        vaVU0_addGSRegister_Metropolis(
            0x42, effect->backgroundGs42 & GS42_EFFECT_MASK);
    if ((effect->backgroundRgba & 0xFF000000) != 0)
        renderDrawSolidRect_Metropolis(
            0, height, 0, g_renderScreenWidth_Metropolis,
            effect->backgroundRgba);

    while (y < height) {
        int end;

        if (effect->firstBandGs42 != 0)
            vaVU0_addGSRegister_Metropolis(
                0x42, effect->firstBandGs42 & GS42_EFFECT_MASK);
        if ((effect->firstBandRgba & 0xFF000000) != 0) {
            end = y + effect->firstBandWidth;
            if (end >= height - 1)
                end = height - 1;
            renderDrawSolidRect_Metropolis(
                y, end, 0, g_renderScreenWidth_Metropolis,
                effect->firstBandRgba);
        }
        y += effect->firstBandWidth;

        if (effect->secondBandGs42 != 0)
            vaVU0_addGSRegister_Metropolis(
                0x42, effect->secondBandGs42 & GS42_EFFECT_MASK);
        if ((effect->secondBandRgba & 0xFF000000) != 0) {
            end = y + effect->secondBandWidth;
            if (end >= height - 1)
                end = height - 1;
            renderDrawSolidRect_Metropolis(
                y, end, 0, g_renderScreenWidth_Metropolis,
                effect->secondBandRgba);
        }
        y += effect->secondBandWidth;
    }
}

/* renderDrawScreenInsertEffect  224 bytes / 56 instructions
 * contract : (effectRecord) -> void; conditionally fills the screen under temporary GS state
 * confidence: high -- record offsets, independent state/alpha gates, hidden color arg, GS values, and restores are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : effectRecord is unchecked; base-source shift and color are unmasked beyond their retail operations
 *
 * A nonzero +8 state first sets register 0x42 to its masked value. A nonzero alpha byte at +4 then
 * sets register 0x4e to `0x101000000 | (source >> 13)`, draws the full screen using the complete
 * +4 RGBA word in hidden `$t0`, and restores 0x4e to `0x01000000 | (source >> 13)`. Finally, the
 * +8 state is loaded and tested again; if nonzero, register 0x42 is restored to 0x8000000044.
 */
void renderDrawScreenInsertEffect_Metropolis(
    const RenderScreenEffectRecord *effect)
{
    if (effect->backgroundGs42 != 0)
        vaVU0_addGSRegister_Metropolis(
            0x42, effect->backgroundGs42 & GS42_EFFECT_MASK);

    if ((effect->backgroundRgba & 0xFF000000) != 0) {
        unsigned long long base = g_renderDynamicModelGsBase_Metropolis >> 13;

        vaVU0_addGSRegister_Metropolis(0x4E, base | 0x101000000ULL);
        renderDrawSolidRect_Metropolis(
            0, g_renderScreenHeight_Metropolis,
            0, g_renderScreenWidth_Metropolis,
            effect->backgroundRgba);
        vaVU0_addGSRegister_Metropolis(0x4E, base | 0x01000000);
    }

    if (effect->backgroundGs42 != 0)
        vaVU0_addGSRegister_Metropolis(0x42, GS42_DEFAULT);
}
