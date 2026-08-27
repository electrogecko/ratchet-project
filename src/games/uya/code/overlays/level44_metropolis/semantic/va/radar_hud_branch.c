/* `vaGetCurrentCanvas_JAL` -- a mislabelled branch target inside the radar-HUD routine
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void uiHideRadarHud_Metropolis(int a);

extern signed char g_radarSuppress[];   /* %gp_rel -18208, one byte per player slot */
extern int g_radarCooldown[];           /* %gp_rel -18224, one word per player slot */

/* vaGetCurrentCanvas_JAL  914 instructions (3656 bytes)
 * contract : none -- this is not a function
 * confidence: high (for the classification and the dead-code proof)
 * matchable: unknown -- prior human status retained below
 * hand_reason: N/A
 * risks    : the ~890 unreachable instructions are not reconstructed; see below
 *
 * ## IT IS NOT A FUNCTION, AND ALMOST NONE OF IT IS REACHABLE
 *
 * Two independent facts, both read straight from the disassembly.
 *
 * **1. It is a branch target, not an entry point.** The only reference to `0x4a1edc` anywhere
 * in the overlay is `beqz $2, 0x4a1edc` at `0x4a1ec8` -- inside the *preceding* routine, which
 * begins before `0x4a1eb0`, has already built the stack frame, and has already loaded its
 * argument into `$22` (`$s6`). There is no `jal` to this address. That is why Ghidra reports
 * the parameter as `unaff_s6_lo`: the value arrives in a **callee-saved** register because the
 * caller and the callee are the same function.
 *
 * Same classification as `vaCollExtraMobysSphereFix` (batch 74) -- a symbol boundary the
 * project's table invented where the code has none.
 *
 * **2. Everything past `0x4a1f08` is unreachable.** The entry sequence is:
 *
 *     4a1ee4:  addiu $2, $28, -18208     -- base
 *     4a1ee8:  addiu $4, $0, 1
 *     4a1eec:  addu  $3, $22, $2         -- base + slot
 *     4a1ef0:  daddu $5, $2, $0          -- copy of base
 *     4a1ef4:  sb    $4, 0($3)           -- STORE 1
 *     4a1ef8:  addu  $2, $22, $5         -- base + slot, recomputed
 *     4a1efc:  lbu   $3, 0($2)           -- LOAD THE SAME BYTE
 *     4a1f00:  bnez  $3, 0x4a2cf4        -- always taken
 *
 * The byte is stored as 1 and read back through a **duplicated address computation** (`$22+$2`
 * then `$22+$5`, where `$5` is a copy of `$2`), then branched on. The branch is unconditionally
 * taken, and `0x4a2cf4` is the shared epilogue.
 *
 * So roughly **890 of the 914 instructions -- about 3560 bytes -- can never execute.** The
 * radar-HUD body Ghidra recovers (objective slot selection, four
 * `vaWidgetSetFrameContainerFlags` calls, obfuscated state decodes, message lookups) is all
 * behind that branch.
 *
 * ## WHY IT LOOKS DELIBERATE RATHER THAN A DECOMPILATION ARTEFACT
 *
 * The *other* path into `0x4a1ef8` -- the fall-through at `0x4a1ed4` when the cooldown word is
 * non-zero -- decrements the cooldown and jumps **past the store** to the load. On that path
 * the byte holds whatever it held before, so the branch is a genuine test.
 *
 * The `beqz` at `0x4a1ec8` therefore selects between "cooldown expired: force the byte to 1"
 * and "cooldown running: decrement and test". Forcing it to 1 disables the body. That reads
 * as a feature being switched off by making its guard unconditional, with the body left in
 * place -- exactly what one would expect from a late cut.
 *
 * ## CONSEQUENCE FOR THE LEDGER
 *
 * This is reconstructable and matchable, but there is nothing meaningful to reconstruct: the
 * reachable part is nine instructions. The unreachable body is recorded here as prose rather
 * than transcribed, because transcribing ~890 instructions of code that cannot run would add
 * no information about the overlay's behaviour and would be impossible to verify against
 * anything.
 *
 * If a future byte-exact pass needs it, the body is in the export under this symbol and in the
 * disassembly at `0x4a1f08`-`0x4a2cf0`.
 */
void vaGetCurrentCanvas_JAL_Metropolis(int slot)
{
    uiHideRadarHud_Metropolis(-1);

    g_radarSuppress[slot] = 1;

    if (g_radarSuppress[slot] != 0) {
        return;              /* always taken -- see the note */
    }

    /* unreachable: ~890 instructions of radar-HUD update at 0x4a1f08-0x4a2cf0 */
}
