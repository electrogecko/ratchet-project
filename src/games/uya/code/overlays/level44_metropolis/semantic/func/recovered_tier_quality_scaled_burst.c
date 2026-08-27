/* Recovered direct-call quality-scaled pre-spawn burst (Task 16, unnamed recovered-call tier --
 * not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern int  randomIntMod_Metropolis(int modulus);                        /* 0x474710 */
extern void shieldEffectEmitPreSpawnSparkles_Metropolis(void *pvars);    /* 0x41f188 */
extern void shieldEffectEmitPreSpawnQuads_Metropolis(void *moby);        /* 0x41f348 */
extern void shieldEffectEmitPreSpawnParticles_Metropolis(void *pvars);   /* 0x41f880 */

extern float g_effectQuality;    /* 0x2481cc */
extern int   g_burstBaseCount;   /* 0x2479e0, gp-1888 */

#define MOBY_PVAR   0x0068
#define PVAR_BODY   0x0010

/* metropolisRecoveredDirectCall_0041f980  236 bytes / 59 instructions
 * proposed : shieldEmitQualityScaledPreSpawn  == metropolisRecoveredDirectCall_0041f980 0x41f980
 * evidence : sole caller `weaponRewardChildEffect1b35Update`; it reduces a global burst count by a
 *            quality setting and then emits that many random pre-spawn effects.
 * contract : (Moby *moby) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x2481cc` is unnamed elsewhere; "quality" is from the 0.7/0.85 thresholds and the
 *            fact that a higher value emits *fewer* effects
 *
 * ## THE COUNT REDUCTION HAS A GAP AT EXACTLY 0.85
 *
 *     0.7 <  q <  0.85   ->  count -= 1
 *            q >  0.85   ->  count -= 2
 *     q <= 0.7                (unchanged)
 *     q == 0.85               (unchanged)   <-- the gap
 *
 * Both comparisons are strict `c.lt.s`. The middle band needs `0.7 < q` **and** `q < 0.85`; the
 * top band needs `0.85 < q`. A `q` of exactly `0.85` satisfies neither and falls through with the
 * count untouched -- so it behaves like the lowest quality setting rather than the highest.
 *
 * That is unlikely to be reachable from a slider, but it is real and a reconstruction using `<=`
 * on either bound silently removes it.
 *
 * ## `0.85f` IS MATERIALISED TWICE, ON TWO DIFFERENT PATHS
 *
 *     lui $1,0x3f59 / ori 0x999a / mtc1     ; 0x41f9c0 -- the q > 0.7 path
 *     lui $1,0x3f59 / ori 0x999a / mtc1     ; 0x41f9e8 -- the q <= 0.7 path
 *
 * The two paths converge at `0x41f9f4` and share the comparison, but each builds the constant for
 * itself. Hoisting it above the first branch would emit one copy and cannot match.
 *
 * Higher quality yields a **smaller** count, which is what identifies the global as a quality or
 * detail-reduction setting rather than an intensity.
 *
 * ## THE EMIT LOOP IS A 1-IN-4 SPLIT, AND THE TWO ARMS TAKE DIFFERENT ARGUMENTS
 *
 *     if (randomIntMod(4) != 0)  shieldEffectEmitPreSpawnSparkles(pvars + 0x10);
 *     else                       shieldEffectEmitPreSpawnQuads(moby);
 *
 * Three times in four it emits sparkles from the **pvar body**; one time in four it emits quads
 * from the **moby**. Two callees, two different objects -- so the arms are not variants of one
 * call and the argument cannot be hoisted.
 *
 * The decrement `addiu $16,$16,-1` appears in **both** arms (one in a branch delay slot, one
 * inline) rather than once at the loop tail -- the same duplicated-advance shape as the search
 * idiom in batches 12, 19, 20 and 22.
 *
 * ## The tail emit runs even when the loop did not
 *
 * `blez $2` skips the whole loop when the reduced count is zero or negative, but control still
 * reaches `shieldEffectEmitPreSpawnParticles(pvars + 0x10)`. So a fully quality-reduced burst
 * still emits particles -- the count only gates the sparkle/quad pass.
 *
 * `$17 = pvars + 16` is computed in the `blez` delay slot, so it is live on both paths.
 */
void shieldEmitQualityScaledPreSpawn_Metropolis(void *moby)
{
    unsigned char *pvars = *(unsigned char **)((unsigned char *)moby + MOBY_PVAR);
    unsigned char *body = pvars + PVAR_BODY;
    float quality = g_effectQuality;
    int count = g_burstBaseCount;

    if (0.7f < quality && quality < 0.85f) {
        count -= 1;
    } else if (0.85f < quality) {
        count -= 2;
    }

    if (count > 0) {
        int remaining = count;

        do {
            if (randomIntMod_Metropolis(4) != 0) {
                shieldEffectEmitPreSpawnSparkles_Metropolis(body);
            } else {
                shieldEffectEmitPreSpawnQuads_Metropolis(moby);
            }
            remaining--;
        } while (remaining != 0);
    }

    shieldEffectEmitPreSpawnParticles_Metropolis(body);
}
