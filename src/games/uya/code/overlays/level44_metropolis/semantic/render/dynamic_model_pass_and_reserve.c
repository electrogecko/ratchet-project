/* Render dynamic-model pass wrapper and hand-written GIF reservation helper (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_renderGifPacketCursor_Metropolis;                 /* 0x249150 */
extern int g_renderDynamicModelGsBase_Metropolis;                        /* 0x1fc5d8 */
extern void gfxBeginDynamicModelPass_Metropolis(void);                   /* 0x4b4a58 */
extern void gfxUpdateAndDrawDynamicModels_Metropolis(void);              /* 0x4b49b8 */
extern void gfxFlushDynamicModelPass_Metropolis(void);                   /* 0x4b4ac8 */
extern void vaVU0_addGSRegister_Metropolis(int reg, unsigned int value); /* 0x4c1548 */

/* renderDrawDynamicModelPass  88 bytes / 22 instructions
 * contract : () -> void; brackets the dynamic-model pass and restores two GS register values
 * confidence: high -- three pass calls, exact register/value pairs, shift, OR, and call order are proven
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the source at 0x1fc5d8 is named only by its use in the restored GS value
 *
 * The pass always performs begin, update/draw, and flush, then writes GS register 0x47 with
 * 0x5360b and register 0x4e with `0x01000000 | (source >> 13)`. The shift is arithmetic and the
 * source is not masked before the OR.
 */
void renderDrawDynamicModelPass_Metropolis(void)
{
    gfxBeginDynamicModelPass_Metropolis();
    gfxUpdateAndDrawDynamicModels_Metropolis();
    gfxFlushDynamicModelPass_Metropolis();
    vaVU0_addGSRegister_Metropolis(0x47, 0x5360B);
    vaVU0_addGSRegister_Metropolis(
        0x4E, 0x01000000 | (g_renderDynamicModelGsBase_Metropolis >> 13));
}

/* renderReserveGifPacketWords  16 instructions
 * contract : (wordCount) -> payload pointer in $at; writes a CNT/END-style tag and advances the global cursor
 * confidence: high -- custom return register, sq clear, raw count ORs, trapping arithmetic, and delay-slot publication are proven
 * matchable: NO -- hand-written assembly (`$at` return, trapping `addi`/`add`, explicit `sq`)
 * risks    : negative/oversized counts are unchecked and can contaminate tags or misadvance/trap
 *
 * ## THE PAYLOAD POINTER RETURNS IN `$at`, NOT `$v0`
 *
 * The helper clears one qword at the old cursor, writes `0x10000000 | wordCount` at +0 and
 * `0x50000000 | wordCount` at +12, leaves `$at = oldCursor + 16`, and publishes
 * `oldCursor + wordCount * 16 + 16` in the `jr $ra` delay slot. Its hand-written callers consume
 * `$at` immediately. Ghidra preserved neither that return nor the distinction between word-count
 * arithmetic and C pointer scaling.
 */
void renderReserveGifPacketWords_Metropolis(int wordCount)
{
    unsigned int *tag = g_renderGifPacketCursor_Metropolis;
    unsigned char *payloadInAt;

    tag[0] = 0;
    tag[1] = 0;
    tag[2] = 0;
    tag[3] = 0;
    tag[0] = 0x10000000 | wordCount;
    tag[3] = 0x50000000 | wordCount;
    payloadInAt = (unsigned char *)tag + 16; /* retail leaves this value in $at */
    g_renderGifPacketCursor_Metropolis =
        (unsigned int *)((unsigned char *)tag + wordCount * 16 + 16);
    (void)payloadInAt;
}
