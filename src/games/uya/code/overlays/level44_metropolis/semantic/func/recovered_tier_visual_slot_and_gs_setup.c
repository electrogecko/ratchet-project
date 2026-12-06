/* Recovered direct-call visual-slot initialiser and GS preview setup (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern void renderBuildTextureWindowPacket_Metropolis(int a, int b, int size, int flag); /* 0x4591b8 */
extern void renderEmitScreenStripClearPacket_Metropolis(int w, int h);                   /* 0x4595e0 */
extern void vaVU0_addGSRegister_Metropolis(int reg, unsigned long long value);           /* 0x4c1548 */

#define GS_REG_47   71
#define GS_REG_42   66

/* metropolisRecoveredDirectCall_003cc120  136 bytes / 34 instructions
 * proposed : effectInitVisualRecordSlot  == metropolisRecoveredDirectCall_003cc120 0x3cc120
 *            effectInitLinkStripSlot     == metropolisRecoveredDirectCall_004518c8 0x4518c8
 * evidence : sole caller `effectOClass18dfDrawVisualRecordEffectTex`; it primes the same slot
 *            shape as `lavaGunInitGroundFlameSlot` (batch 20) with the same GIF tag.
 * contract : (unsigned char *slot) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : field meanings are not visible; the layout below is offsets
 *
 * ## A NEAR-TWIN OF `lavaGunInitGroundFlameSlot`, AND THE DIFFERENCES ARE THE INFORMATION
 *
 * Both write the `0xff9000000260` GIF tag at `+0x80`, a 64-bit zero at `+0x70`, and the same
 * sixteen-word grid at `+0x00`..`+0x3c`. Two differences:
 *
 * 1. `0x3c5080` puts **2.0f** at `+0x18` and `+0x38`; this one puts **1.0f** there. So that pair
 *    of slots is the parameter that distinguishes a lava-gun flame from an 18df visual record.
 * 2. This one additionally initialises `+0x50`..`+0x6c` -- eight more words that the lava-gun
 *    version leaves untouched.
 *
 * Two independent initialisers over one layout is much stronger evidence for the layout than
 * either alone. **This is the fourth sighting of the `0xff9000000260` GIF tag** (two in Task 13,
 * `lavaGunInitGroundFlameSlot`, and this), confirming it as a shared packet header.
 *
 * ## AN EXACT TWIN AT 0x4518c8
 *
 * `metropolisRecoveredDirectCall_004518c8` (caller `effectMultiTargetLinkDrawSegmentStrip`)
 * is **byte-for-byte identical** to this function -- all 34 instructions, verified opcode by
 * opcode. Two addresses, two callers, one body. As with the `effect*FunctionMapUpdateNoOp`
 * pair in Task 13, do not collapse them: both addresses are referenced.
 *
 * That makes three initialisers over this layout: `0x3c5080` (lava gun, 2.0f variant) and
 * these two identical 1.0f copies.
 *
 * ## Stores grouped by value again
 *
 * Third instance of the pattern after `effectOClass0ea7InitEffectTexState` (Task 13) and batch 20:
 * every `1.0f` store together, every `-1.0f` together, every zero together, each run reusing one
 * materialised constant. Emission order bears no relation to address order. Reordering forces the
 * constants to be rematerialised and changes the code.
 */
void effectInitVisualRecordSlot_Metropolis(unsigned char *slot)
{
    *(float *)(slot + 0x3C) = 1.0f;
    *(unsigned long long *)(slot + 0x80) = 0xFF9000000260ULL;
    *(float *)(slot + 0x14) = -1.0f;
    *(unsigned long long *)(slot + 0x70) = 0;
    *(int *)(slot + 0x50) = 0;
    *(int *)(slot + 0x54) = 0;
    *(float *)(slot + 0x58) = 1.0f;
    *(int *)(slot + 0x5C) = 0;
    *(int *)(slot + 0x60) = 0;
    *(float *)(slot + 0x64) = 1.0f;
    *(float *)(slot + 0x68) = 1.0f;
    *(float *)(slot + 0x6C) = 1.0f;
    *(float *)(slot + 0x08) = -1.0f;
    *(float *)(slot + 0x18) = 1.0f;
    *(float *)(slot + 0x28) = -1.0f;
    *(float *)(slot + 0x38) = 1.0f;
    *(float *)(slot + 0x04) = -1.0f;
    *(float *)(slot + 0x24) = 1.0f;
    *(float *)(slot + 0x34) = 1.0f;
    *(int *)(slot + 0x00) = 0;
    *(int *)(slot + 0x10) = 0;
    *(int *)(slot + 0x20) = 0;
    *(int *)(slot + 0x30) = 0;
    *(float *)(slot + 0x0C) = 1.0f;
    *(float *)(slot + 0x1C) = 1.0f;
    *(float *)(slot + 0x2C) = 1.0f;
}

/* metropolisRecoveredDirectCall_00449820  136 bytes / 34 instructions
 * proposed : renderPreviewSetupTextureWindowAndGs  == metropolisRecoveredDirectCall_00449820 0x449820
 * evidence : sole caller `mobyRenderMode2PreviewPass`; it sizes a texture window from its two
 *            arguments and pushes three GS registers plus a screen-strip clear.
 * contract : (int a, int b) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : GS register numbers 71 and 66 are passed as literals and not decoded here; the
 *            `0x3ff000` ceiling is unnamed
 *
 * ## THE SIZE IS A CEILING MINUS AN EXPONENTIAL, ALIGNED DOWN TO 8 KB
 *
 *     shift = min(a + b, 16);                    /- slti 17 + movz -/
 *     size  = (0x3ff000 - (4 << shift)) & ~0x1fff;
 *
 * `movz $2,$7,$6` writes 16 when the comparison result is **zero** -- i.e. when `a + b >= 17`.
 * Reading `movz` as "move if non-zero" inverts the clamp and silently produces the wrong window
 * for every small input.
 *
 * The alignment is `sra 13` then `sll 13`, an **arithmetic** shift pair, so a negative
 * intermediate (which `a + b` above ~19 would produce) rounds toward zero rather than down. Using
 * `& ~0x1fff` is the same for positive values and different for negative ones.
 *
 * The `sll` sits in the `jal` delay slot, so the final alignment happens as the call is issued.
 *
 * ## A 64-BIT GS VALUE, BUILT THE LONG WAY, AND MATERIALISED TWICE
 *
 *     dli  $5,0x8000
 *     dsll $5,$5,0x18
 *     ori  $5,$5,0x44          -> 0x8000000000000044
 *
 * Bit 63 is set, so the `dli`/`dsll`/`ori` construction is forced -- the same sign-extension rule
 * recorded at 32-bit (batch 4) and 16-bit (batch 12), here at 64. **The identical three
 * instructions appear twice**, once before each of the two `vaVU0_addGSRegister(66, ...)` calls,
 * rather than being kept in a register across the intervening
 * `renderEmitScreenStripClearPacket`. That callee is free to clobber `$5`, so the duplication is
 * required, not wasteful.
 *
 * ## Register 66 is written twice with the same value, around a clear
 *
 * The sequence is: window packet, `reg 71 = 0x30000`, `reg 66 = 0x...44`, strip clear (256x256),
 * `reg 66 = 0x...44` again. The repeat is what makes the middle call safe -- the clear presumably
 * disturbs the same register. Do not collapse the two writes.
 */
void renderPreviewSetupTextureWindowAndGs_Metropolis(int a, int b)
{
    int shift = (a + b < 17) ? (a + b) : 16;
    int size = ((0x3FF000 - (4 << shift)) >> 13) << 13;

    renderBuildTextureWindowPacket_Metropolis(a, b, size, 1);

    vaVU0_addGSRegister_Metropolis(GS_REG_47, 0x30000);
    vaVU0_addGSRegister_Metropolis(GS_REG_42, 0x8000000000000044ULL);

    renderEmitScreenStripClearPacket_Metropolis(256, 256);

    vaVU0_addGSRegister_Metropolis(GS_REG_42, 0x8000000000000044ULL);
}

/* The twin. Emitted as its own 34-instruction body, not a call -- see the note above.
 * Delegating here would be one `jal` where retail has the whole sequence. */
void effectInitLinkStripSlot_Metropolis(unsigned char *slot)
{
    *(float *)(slot + 0x3C) = 1.0f;
    *(unsigned long long *)(slot + 0x80) = 0xFF9000000260ULL;
    *(float *)(slot + 0x14) = -1.0f;
    *(unsigned long long *)(slot + 0x70) = 0;
    *(int *)(slot + 0x50) = 0;
    *(int *)(slot + 0x54) = 0;
    *(float *)(slot + 0x58) = 1.0f;
    *(int *)(slot + 0x5C) = 0;
    *(int *)(slot + 0x60) = 0;
    *(float *)(slot + 0x64) = 1.0f;
    *(float *)(slot + 0x68) = 1.0f;
    *(float *)(slot + 0x6C) = 1.0f;
    *(float *)(slot + 0x08) = -1.0f;
    *(float *)(slot + 0x18) = 1.0f;
    *(float *)(slot + 0x28) = -1.0f;
    *(float *)(slot + 0x38) = 1.0f;
    *(float *)(slot + 0x04) = -1.0f;
    *(float *)(slot + 0x24) = 1.0f;
    *(float *)(slot + 0x34) = 1.0f;
    *(int *)(slot + 0x00) = 0;
    *(int *)(slot + 0x10) = 0;
    *(int *)(slot + 0x20) = 0;
    *(int *)(slot + 0x30) = 0;
    *(float *)(slot + 0x0C) = 1.0f;
    *(float *)(slot + 0x1C) = 1.0f;
    *(float *)(slot + 0x2C) = 1.0f;
}
