/* Recovered direct-call shield-strength ladder and pickup visual slot (Task 16, unnamed
 * recovered-call tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

typedef struct Task16QuadWord {
    unsigned long long lo;
    unsigned long long hi;
} Task16QuadWord;

extern void *effectCreateLinkedVisual_Metropolis(void *a, int b, int c, int d);  /* 0x492d78 */

extern float g_shieldStrength;      /* 0x2491c0, gp+4288 */
extern int   g_shieldStrengthAux;   /* 0x2491c4, gp+4292 -- always cleared */
extern float g_shieldEffectSlotA;   /* 0x249200 -- written ONLY by the tier-1 case */

#define MOBY_PVAR      0x0068
#define PV_VISUAL_BASE 0x0030
#define PV_FLAG_43     0x0043   /* byte */

/* metropolisRecoveredDirectCall_004c3c30  204 bytes / 51 instructions
 * proposed : shieldSetStrengthForTier  == metropolisRecoveredDirectCall_004c3c30 0x4c3c30
 * evidence : sole caller `vaGiveShieldFunc`; a seven-way equality ladder writing one float per
 *            tier.
 * contract : (int tier) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : "tier" and "strength" are from the caller's name and the value spacing
 *
 * ## THE VALUES ARE AN ARITHMETIC SEQUENCE -- EXCEPT AT BOTH ENDS
 *
 * | tier | value | destination |
 * |---|---|---|
 * | 7 | 750.0f | `g_shieldStrength` |
 * | 6 | 675.0f | `g_shieldStrength` |
 * | 5 | 600.0f | `g_shieldStrength` |
 * | 4 | 525.0f | `g_shieldStrength` |
 * | 3 | 450.0f | `g_shieldStrength` |
 * | 2 | 375.0f | `g_shieldStrength` |
 * | **1** | **300.0f** | **`g_shieldEffectSlotA` (`0x249200`)** |
 * | other | **225.0f** | `g_shieldStrength` |
 *
 * Tiers 7 down to 2 step by exactly 75, and 300 continues the sequence -- but **tier 1 writes a
 * completely different global**. Every other case stores to `$gp + 4288` (`0x2491c0`); tier 1
 * stores to `0x249200` through a `lui`, and never touches `g_shieldStrength` at all.
 *
 * `0x249200` is the address batch 5 named `g_shieldEffectSlotA`, cleared by `shieldEffectClearSlots`
 * alongside the shield timer at `0x249204`. So tier 1 is not a strength setting at the same level
 * as the others -- it is writing into the effect state. Whether that is deliberate or a
 * copy-paste slip in the original source is not decidable here, but it is unambiguous in the
 * assembly and must be reproduced.
 *
 * The **default** is 225.0f, i.e. *below* tier 2 rather than above tier 7 -- so an out-of-range
 * tier degrades to the weakest shield rather than clamping to the strongest.
 *
 * ## THE DEFAULT AND THE TIER-1 CASE SHARE ONE BRANCH
 *
 *     lui  $1,0x4361            ; 225.0f, built BEFORE the test
 *     bnel $4,$2,exit           ; $2 == 1
 *       swc1 $f0,4288($28)      ; annulled slot: the DEFAULT store
 *     lui  $1,0x4396            ; 300.0f -- fall-through is tier 1
 *     swc1 $f0,-28160($1)
 *
 * A single branch-likely separates "tier 1" from "anything else". The 225.0f constant is
 * materialised before the comparison and stored from the annulled slot, so it costs nothing on the
 * tier-1 path. Writing this as a `switch` with a `default` produces a jump table or a different
 * ladder; the six `bne` + `b` pairs and this final `bnel` are the shape.
 *
 * ## `g_shieldStrengthAux` is cleared on every path, from the `jr` delay slot
 *
 *     jr $31
 *       sw $0,4292($28)
 *
 * `0x2491c4` -- four bytes past `g_shieldStrength` -- is zeroed regardless of tier, including the
 * tier-1 path that wrote somewhere else entirely.
 */
void shieldSetStrengthForTier_Metropolis(int tier)
{
    if (tier == 7) {
        g_shieldStrength = 750.0f;
    } else if (tier == 6) {
        g_shieldStrength = 675.0f;
    } else if (tier == 5) {
        g_shieldStrength = 600.0f;
    } else if (tier == 4) {
        g_shieldStrength = 525.0f;
    } else if (tier == 3) {
        g_shieldStrength = 450.0f;
    } else if (tier == 2) {
        g_shieldStrength = 375.0f;
    } else if (tier != 1) {
        g_shieldStrength = 225.0f;      /* default -- weakest, not strongest */
    } else {
        g_shieldEffectSlotA = 300.0f;   /* tier 1 writes a DIFFERENT global */
    }
    g_shieldStrengthAux = 0;
}

/* metropolisRecoveredDirectCall_003d0170  200 bytes / 50 instructions
 * proposed : weaponPickupEnsureVisualSlot  == metropolisRecoveredDirectCall_003d0170 0x3d0170
 * evidence : sole caller `weaponPickup1af3Update`; it lazily creates a linked visual for a pvar
 *            slot and otherwise refreshes the existing one.
 * contract : (Moby *moby, const float *source, int slot) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two packed colours and the `0x492d78` contract are structural
 *
 * ## CREATE-ONCE, THEN REFRESH -- AND THE TWO PATHS SHARE NOTHING
 *
 *     if (pvars[+0x30 + slot*4] != 0) { refresh; return; }
 *     create; initialise; return;
 *
 * The refresh path copies a quadword from `source` into the visual at `+0x10` and **adds 4** to a
 * byte at `+0x08`. The create path never touches either. So the byte at `+0x08` counts refreshes
 * in steps of four and wraps silently at 256, and a freshly created visual has not been refreshed
 * even once.
 *
 * ## THE COLOUR DEPENDS ON A PVAR FLAG AND BOTH CONSTANTS ARE PACKED WORDS
 *
 *     pvars[+0x43] != 0  ->  0x7f003f7f
 *     pvars[+0x43] == 0  ->  0x7f7f4040
 *
 * Both are built `lui` + `ori` (bit 31 clear, so no `dli` needed -- contrast batches 4, 12, 25)
 * and stored to the visual's `+0x04`. Two byte-quads that differ in every channel; the flag is a
 * full colour switch, not an intensity.
 *
 * ## The creation result is stored in the guard's delay slot
 *
 *     jal 0x492d78
 *     beqz $2,exit
 *       sw $2,0($16)        ; the slot is written even when creation FAILED
 *
 * `beqz` is not likely, so the store lands on both paths -- a failed creation writes **0** into the
 * slot, which is what the next call's `!= 0` test will read. Harmless because zero is the empty
 * value, but the store is unconditional and must be reproduced.
 *
 * ## Two constants at two scales into the same object
 *
 * `0.25f` goes to `+0x28` and `60000.0f` to `+0x0c`, the first through a biased pointer
 * (`$2 + 32`, then `+0x08`) and the second through a re-load of the slot. Third sighting of the
 * biased-base idiom after batches 4 and 17.
 */
void weaponPickupEnsureVisualSlot_Metropolis(void *moby, const float *source, int slot)
{
    unsigned char *pvars = *(unsigned char **)((unsigned char *)moby + MOBY_PVAR);
    void **entry = (void **)(pvars + PV_VISUAL_BASE + slot * 4);
    unsigned char *visual;

    if (*entry != 0) {
        visual = (unsigned char *)*entry;
        *(Task16QuadWord *)(visual + 0x10) = *(const Task16QuadWord *)source;
        visual = (unsigned char *)*entry;
        visual[0x08] = (unsigned char)(visual[0x08] + 4);
        return;
    }

    *entry = effectCreateLinkedVisual_Metropolis((void *)source, 0, 1, 0);
    if (*entry == 0) {
        return;
    }
    visual = (unsigned char *)*entry;
    *(int *)(visual + 0x2C) = 0;
    *(float *)(visual + 0x28) = 0.25f;
    *(float *)(visual + 0x0C) = 60000.0f;

    *(unsigned int *)(visual + 0x04) =
        (pvars[PV_FLAG_43] != 0) ? 0x7F003F7Fu : 0x7F7F4040u;
}
