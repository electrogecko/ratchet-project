/* Render per-frame flags, callback resets, and VU1 scratch defaults (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void memClear_Metropolis(void *dst, int bytes);                    /* 0x451ce0 */
extern unsigned char *g_renderToggleRecords_Metropolis;                  /* 0x249064 */
extern int g_renderToggleRecordCount_Metropolis;                         /* 0x249070 */
extern int renderDeferredCallbackCount_Metropolis;                       /* 0x248088 */
extern int renderPreWorldGifCallbackCount_Metropolis;                    /* 0x248090 */
extern int renderPostWorldGifCallbackCount_Metropolis;                   /* 0x248094 */
extern int renderRegisteredDrawRoutineCount_Metropolis;                  /* 0x24808c */
extern int renderScreenSpriteCallbackCount_Metropolis;                   /* 0x2480b8 */
extern int renderDefaultEffectTexturePending_Metropolis;                 /* 0x2480e0 */
extern int g_renderPerFrameToggle5c_Metropolis;                          /* 0x24805c */
extern int g_renderPerFrameToggle60_Metropolis;                          /* 0x248060 */
extern unsigned char SCREEN_VISIBOMB_EFFECT;                             /* 0x242624 */
extern unsigned char g_renderScreenEffectFlag242690_Metropolis;          /* 0x242690 */
extern unsigned char SCREEN_INSERT_EFFECT;                               /* 0x2426a0 */
extern int collisionCellOverrideMode_Metropolis;                         /* 0x248210 */
extern int g_renderPerViewState0_Metropolis;                             /* 0x249170 */
extern int g_renderPerViewState1_Metropolis;                             /* 0x249174 */
extern int g_renderPerViewState2_Metropolis;                             /* 0x249178 */
extern int g_renderPerViewState3_Metropolis;                             /* 0x24917c */
extern unsigned long long g_renderVu1DefaultWord0_Metropolis;            /* 0x228708 */
extern unsigned long long g_renderVu1DefaultWord1_Metropolis;            /* 0x228710 */
extern unsigned long long g_renderVu1DefaultWord2_Metropolis;            /* 0x228718 */

#define TOGGLE_CLEAR_BUFFER       ((void *)0x241480)
#define TOGGLE_SENTINEL_A         (*(volatile unsigned char *)0x241477)
#define TOGGLE_SENTINEL_B         (*(volatile unsigned char *)0x24148F)
#define TOGGLE_RECORD_STRIDE      0x20
#define TOGGLE_RECORD_FLAGS       0x1E

#define VU1_SCRATCH64(offset) \
    (*(volatile unsigned long long *)(0x12000000u + (offset)))

/* renderToggleRecordFlag8  112 bytes / 28 instructions
 * contract : (clearBufferFirst) -> void; conditionally XORs bit 3 in each active 0x20-byte record
 * confidence: high -- clear range, sentinel bytes, live count, record base/stride, and byte XOR are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : record storage and count are trusted; sentinel roles remain unnamed
 *
 * ## THE OPTIONAL CLEAR OVERLAPS ONLY ONE SENTINEL
 *
 * A nonzero argument clears 19 bytes starting at 0x241480. That range includes sentinel B at
 * 0x24148f but excludes sentinel A at 0x241477. Records are toggled only when the two bytes then
 * differ. The record count is reloaded after each 0x20-byte entry, so concurrent mutation can
 * extend or truncate the walk; the base pointer itself is loaded only once. The initial count load
 * occupies the sentinel-equality branch delay slot and therefore still occurs on the no-op path;
 * the base load likewise occupies the nonpositive-count branch delay slot.
 */
void renderToggleRecordFlag8_Metropolis(int clearBufferFirst)
{
    int i;
    int initialCount;
    unsigned char *record;

    if (clearBufferFirst != 0)
        memClear_Metropolis(TOGGLE_CLEAR_BUFFER, 0x13);

    initialCount = g_renderToggleRecordCount_Metropolis;
    if (TOGGLE_SENTINEL_A == TOGGLE_SENTINEL_B)
        return;

    record = g_renderToggleRecords_Metropolis;
    if (initialCount <= 0)
        return;
    i = 0;
    do {
        record[TOGGLE_RECORD_FLAGS] ^= 8;
        record += TOGGLE_RECORD_STRIDE;
        ++i;
    } while (i < g_renderToggleRecordCount_Metropolis);
}

/* renderResetPerFrameToggles  116 bytes / 29 instructions
 * contract : () -> void; clears callback counts, effect flags, collision override, and four per-view words
 * confidence: high -- all 16 destinations, widths, order, and final delay-slot store are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two 0x24805c/60 words and byte at 0x242690 remain behaviorally unnamed
 *
 * This is the reset that makes the callback runners effectively per-frame; the runners themselves
 * retain their queues. The first six stores clear callback/default-texture state, followed by two
 * render words, three one-byte screen-effect flags, collision override, and four contiguous view
 * words. The last view-word clear is the `jr $ra` delay slot.
 */
void renderResetPerFrameToggles_Metropolis(void)
{
    renderDeferredCallbackCount_Metropolis = 0;
    renderPreWorldGifCallbackCount_Metropolis = 0;
    renderPostWorldGifCallbackCount_Metropolis = 0;
    renderRegisteredDrawRoutineCount_Metropolis = 0;
    renderScreenSpriteCallbackCount_Metropolis = 0;
    renderDefaultEffectTexturePending_Metropolis = 0;
    g_renderPerFrameToggle5c_Metropolis = 0;
    g_renderPerFrameToggle60_Metropolis = 0;
    SCREEN_VISIBOMB_EFFECT = 0;
    g_renderScreenEffectFlag242690_Metropolis = 0;
    SCREEN_INSERT_EFFECT = 0;
    collisionCellOverrideMode_Metropolis = 0;
    g_renderPerViewState0_Metropolis = 0;
    g_renderPerViewState1_Metropolis = 0;
    g_renderPerViewState2_Metropolis = 0;
    g_renderPerViewState3_Metropolis = 0;
}

/* renderInitVu1ScratchDefaults  120 bytes / 30 instructions
 * contract : () -> void; seeds seven mapped VU1 scratch slots from three 64-bit defaults
 * confidence: high -- mapped addresses, 64-bit widths, source loads, duplication, and store order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : semantic roles of the three source words are not yet resolved
 *
 * The routine writes 0xffa1 to slot 0, copies source 0x228708 to +0x20, duplicates source
 * 0x228710 at +0x70/+0x90, duplicates 0x228718 at +0x80/+0xa0, and clears +0xe0 then +0xd0.
 * These are `sd` operations to the 0x12000000 VU1-mapped region, not ordinary 32-bit stores.
 */
void renderInitVu1ScratchDefaults_Metropolis(void)
{
    VU1_SCRATCH64(0xE0) = 0;
    VU1_SCRATCH64(0x00) = 0xFFA1;
    VU1_SCRATCH64(0x20) = g_renderVu1DefaultWord0_Metropolis;
    VU1_SCRATCH64(0x70) = g_renderVu1DefaultWord1_Metropolis;
    VU1_SCRATCH64(0x90) = g_renderVu1DefaultWord1_Metropolis;
    VU1_SCRATCH64(0x80) = g_renderVu1DefaultWord2_Metropolis;
    VU1_SCRATCH64(0xA0) = g_renderVu1DefaultWord2_Metropolis;
    VU1_SCRATCH64(0xD0) = 0;
}
