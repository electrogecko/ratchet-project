/* Shield pre-spawn effect density selection
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float g_funcShieldEffectLoad_Metropolis; /* 0x2481cc */
extern int g_funcShieldEffectBurstCount_Metropolis; /* 0x2479e0 */

extern int randomIntMod_Metropolis(int modulus);
extern void shieldEffectEmitPreSpawnQuads_Metropolis(void *shield);
extern void shieldEffectEmitPreSpawnSparkles_Metropolis(const float position[4]);
extern void shieldEffectEmitPreSpawnParticles_Metropolis(const float position[4]);

/* func_0041F980  59 instructions
 * contract : shield object -> load-scaled randomized pre-spawn effect burst
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : private-data pointer is unchecked; NaN load follows the no-reduction path
 *
 * ## REDUCES BURST DENSITY AT TWO LOAD THRESHOLDS THEN EMITS A FINAL PARTICLE PASS
 *
 * The base burst count loses one when load is strictly between 0.7 and 0.85,
 * or two when it is strictly above 0.85. Each retained burst has a one-in-four
 * chance to use the shield-wide quad emitter; otherwise it emits sparkles from
 * private-data position +0x10. The particle emitter always runs once afterward.
 */
void func_0041F980(unsigned char *shield)
{
    int burstCount = g_funcShieldEffectBurstCount_Metropolis;
    unsigned char *privateData = *(unsigned char **)(shield + 0x68);
    const float *position = (const float *)(privateData + 0x10);

    if (g_funcShieldEffectLoad_Metropolis > 0.7f &&
        g_funcShieldEffectLoad_Metropolis < 0.85f) {
        burstCount -= 1;
    } else if (g_funcShieldEffectLoad_Metropolis > 0.85f) {
        burstCount -= 2;
    }

    while (burstCount > 0) {
        if (randomIntMod_Metropolis(4) == 0)
            shieldEffectEmitPreSpawnQuads_Metropolis(shield);
        else
            shieldEffectEmitPreSpawnSparkles_Metropolis(position);
        --burstCount;
    }

    shieldEffectEmitPreSpawnParticles_Metropolis(position);
}
