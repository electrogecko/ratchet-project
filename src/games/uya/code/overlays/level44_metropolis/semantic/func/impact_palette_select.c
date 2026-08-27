/* Weapon-impact packed palette selection
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int g_funcImpactPaletteContext_Metropolis; /* 0x24145c */

/* func_00427560  71 instructions
 * contract : selector pointer plus two color outputs and a variant flag output
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : output pointers are unchecked; selector zero deliberately leaves the flag untouched
 *
 * ## SELECTS TWO 24-BIT IMPACT COLORS WITH THREE CONTEXT-SENSITIVE OVERRIDES
 *
 * Selectors zero through two share colors 0x325c66/0x4c6c74; only selector two
 * sets the flag, while selector zero returns without writing it. Selectors three
 * and four change palettes when context is 0x29, 0x30, or 0x33. Out-of-range
 * selectors perform no stores.
 */
void func_00427560(
    const unsigned int *selector,
    unsigned int *firstColor,
    unsigned int *secondColor,
    unsigned int *variantFlag)
{
    int specialContext =
        g_funcImpactPaletteContext_Metropolis == 0x29 ||
        g_funcImpactPaletteContext_Metropolis == 0x30 ||
        g_funcImpactPaletteContext_Metropolis == 0x33;

    switch (*selector) {
        case 0:
            *firstColor = 0x325C66u;
            *secondColor = 0x4C6C74u;
            return;
        case 1:
            *firstColor = 0x325C66u;
            *secondColor = 0x4C6C74u;
            *variantFlag = 0;
            return;
        case 2:
            *firstColor = 0x325C66u;
            *secondColor = 0x4C6C74u;
            *variantFlag = 1;
            return;
        case 3:
            if (specialContext) {
                *firstColor = 0xF0EBEEu;
                *secondColor = 0xF0EBEEu;
            } else {
                *firstColor = 0x5786AEu;
                *secondColor = 0x2E475Cu;
            }
            *variantFlag = 0;
            return;
        case 4:
            if (specialContext) {
                *firstColor = 0x312B2Au;
                *secondColor = 0x312B2Au;
            } else {
                *firstColor = 0x15212Bu;
                *secondColor = 0x192834u;
            }
            *variantFlag = 0;
            return;
        default:
            return;
    }
}
