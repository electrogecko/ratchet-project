/* Recovered direct-call impact-burst variant id selection (Task 16, unnamed recovered-call
 * tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern int g_entryLoadedLevelId;   /* 0x24145c -- named in level/entry_main_frame_loop.c */

/* metropolisRecoveredDirectCall_00427560  284 bytes / 71 instructions
 * proposed : weaponImpactBurstSelectVariantIds  == metropolisRecoveredDirectCall_00427560 0x427560
 * evidence : sole caller `weaponImpactBurstRandomVariant`; a five-way dispatch writing a pair of
 *            packed ids and an optional flag.
 * contract : (const int *variant, unsigned int *idA, unsigned int *idB, int *flag) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the packed constants are opaque; only their pairing and the level gate are evidence
 *
 * ## A JUMP TABLE AT `0x39ec00` -- THE FIRST COMPUTED `jr` IN THE TIER
 *
 *     lw    $3,0($4)
 *     sltiu $2,$3,5
 *     beqz  $2,<return>          ; selector >= 5 -> write nothing at all
 *     sll   $3,$3,0x2
 *     addu  $3,$3,0x39ec00
 *     lw    $4,0($3)
 *     jr    $4
 *
 * Five entries, all landing inside this function's own body -- a `switch` compiled to a table, not
 * a dispatch to unrelated code. The out-of-range path returns having written **none** of the three
 * output pointers, so the caller's buffers keep whatever they held.
 *
 * This table is the concrete lead for the tier's four no-caller entries (brief rule 5b); it is
 * recorded there.
 *
 * ## THE ARMS DISAGREE ABOUT THE THIRD OUTPUT
 *
 * | variant | `*idA` | `*idB` | `*flag` |
 * |---|---|---|---|
 * | 0 | `0x325c66` | `0x4c6c74` | **not written** |
 * | 1 | `0x325c66` | `0x4c6c74` | `0` |
 * | 2 | `0x325c66` | `0x4c6c74` | `1` |
 * | 3 | level-gated | level-gated | `0` |
 * | 4 | level-gated | level-gated | `0` |
 *
 * Variants 0, 1 and 2 write the **same pair of ids** and differ only in the flag -- and variant 0
 * leaves the flag untouched rather than clearing it. Three arms emitting identical constants is
 * why the function is 284 bytes: the pair is rematerialised in each arm rather than shared.
 *
 * ## VARIANTS 3 AND 4 BRANCH ON THE LOADED LEVEL
 *
 *     if (level == 41 || level == 51 || level == 48) ...
 *
 * Both read `0x24145c`, which `level/entry_main_frame_loop.c` names `g_entryLoadedLevelId`. The
 * same three level ids gate both arms, each with its own copy of the three comparisons.
 *
 * Variant 3's matching case writes the **same value to both outputs** (`0x00f0ebee`); its
 * non-matching case writes a differing pair. Variant 4 does the same with a different constant
 * set. So a level match collapses the pair, and that asymmetry is the only structural difference
 * between the two halves of each arm.
 *
 * All the constants are built `lui` + `ori` -- bit 31 is clear in every one, consistent with the
 * corrected sign-extension rule (batch 33).
 */
void weaponImpactBurstSelectVariantIds_Metropolis(const int *variant, unsigned int *idA,
                                                  unsigned int *idB, int *flag)
{
    int level;

    switch (*variant) {
    case 0:
        *idA = 0x325C66u;
        *idB = 0x4C6C74u;
        return;                 /* flag deliberately untouched */

    case 1:
        *idA = 0x325C66u;
        *idB = 0x4C6C74u;
        *flag = 0;
        return;

    case 2:
        *idA = 0x325C66u;
        *idB = 0x4C6C74u;
        *flag = 1;
        return;

    case 3:
        level = g_entryLoadedLevelId;
        if (level == 41 || level == 51 || level == 48) {
            *idA = 0x00F0EBEEu;
            *idB = 0x00F0EBEEu;
        } else {
            *idA = 0x005786AEu;
            *idB = 0x002E475Cu;
        }
        *flag = 0;
        return;

    case 4:
        level = g_entryLoadedLevelId;
        if (level == 41 || level == 51 || level == 48) {
            *idA = 0x00312B2Au;
            *idB = 0x00312B2Au;
        } else {
            *idA = 0x0015212Bu;
            *idB = 0x00192834u;
        }
        *flag = 0;
        return;

    default:
        return;                 /* nothing written */
    }
}
