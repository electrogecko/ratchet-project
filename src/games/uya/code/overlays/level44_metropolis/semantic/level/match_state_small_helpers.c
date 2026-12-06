/* Small match-state timing and setup helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *g_matchSetupConfig_Metropolis;          /* 0x2417c0 */
extern unsigned char D_1A5F0C;                                /* 0x1a5f0c */
extern unsigned char D_1A5F0D;                                /* 0x1a5f0d */
extern float D_1A5ED8[];                                      /* 0x1a5ed8 */
extern float D_1A6BC8;                                        /* 0x1a6bc8 */

extern int func_0x00197640(int matchMode);
extern void func_0x001962f8(void);
extern int weaponAvailabilityMapSetupWeaponIdToBitIndex_Metropolis(
    int weaponId);

/* matchStatePostScoreEventDelaySpin_Metropolis  14 instructions
 * contract : burn a fixed eight-iteration delay only when match config exists
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail's loop body is four explicit nops, whose timing cannot be
 *            represented exactly by portable C
 *
 * ## THE APPARENT NO-OP IS A DELIBERATE CONFIG-GATED DELAY SPIN
 */
void matchStatePostScoreEventDelaySpin_Metropolis(void)
{
    if (g_matchSetupConfig_Metropolis != 0) {
        volatile int delay = 6;

        do {
            --delay;
        } while (delay >= -1);
    }
}

/* matchStateUndoElapsedTimeAdjustment_Metropolis  27 instructions
 * contract : consume one pending elapsed-time adjustment and refresh time state
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the mode-to-slot helper is external and its returned index is trusted
 *
 * ## THE PENDING FLAG CLEARS BEFORE THE MODE-SLOT ACCUMULATOR IS REFRESHED
 */
void matchStateUndoElapsedTimeAdjustment_Metropolis(void)
{
    int slot;

    if (D_1A5F0D == 0 || D_1A5F0C == 0)
        return;

    slot = func_0x00197640(
        *(int *)(g_matchSetupConfig_Metropolis + 0x180));
    D_1A5F0C = 0;
    D_1A5ED8[slot] += D_1A6BC8;
    func_0x001962f8();
}

/* matchSetupIsWeaponEnabled_Metropolis  15 instructions
 * contract : map a setup weapon id and test its cached availability bit
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a null config enables every weapon; retail caches +0x199 before
 *            calling the mapper and masks the variable shift to five bits
 *
 * ## NULL MATCH CONFIG MEANS ENABLED, NOT UNAVAILABLE
 */
int matchSetupIsWeaponEnabled_Metropolis(int weaponId)
{
    unsigned int availability;
    int bitIndex;

    if (g_matchSetupConfig_Metropolis == 0)
        return 1;

    availability = g_matchSetupConfig_Metropolis[0x199];
    bitIndex = weaponAvailabilityMapSetupWeaponIdToBitIndex_Metropolis(
        weaponId);
    return (availability >> (bitIndex & 31)) & 1u;
}
