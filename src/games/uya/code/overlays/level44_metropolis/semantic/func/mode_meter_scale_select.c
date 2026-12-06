/* Unnamed mode-meter scale selection
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float g_funcModeMeterScale_Metropolis; /* 0x249200 */
extern int g_funcModeMeterPhase_Metropolis;   /* 0x249204 */

/* func_004C3C30  51 instructions
 * contract : integer tier -> descending meter scale and cleared phase
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : values outside 1..7 intentionally share the default scale
 *
 * ## SELECTS ONE OF EIGHT 75-UNIT-SPACED SCALES AND CLEARS THE PHASE
 *
 * Tiers one through seven map to 300 through 750. Zero and every other value
 * map to 225. The adjacent word is cleared after every selection.
 */
void func_004C3C30(int tier)
{
    switch (tier) {
        case 7: g_funcModeMeterScale_Metropolis = 750.0f; break;
        case 6: g_funcModeMeterScale_Metropolis = 675.0f; break;
        case 5: g_funcModeMeterScale_Metropolis = 600.0f; break;
        case 4: g_funcModeMeterScale_Metropolis = 525.0f; break;
        case 3: g_funcModeMeterScale_Metropolis = 450.0f; break;
        case 2: g_funcModeMeterScale_Metropolis = 375.0f; break;
        case 1: g_funcModeMeterScale_Metropolis = 300.0f; break;
        default: g_funcModeMeterScale_Metropolis = 225.0f; break;
    }
    g_funcModeMeterPhase_Metropolis = 0;
}
