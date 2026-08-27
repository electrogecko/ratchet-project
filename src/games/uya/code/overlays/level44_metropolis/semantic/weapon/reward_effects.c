/* Weapon-reward visual effects: orientation basis, orbiting particles, burst spawn
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vecScale_Metropolis(float k, float *dst, const float *src);
extern float vecDot3_Metropolis(const float *a, const float *b);
extern void vecCross_Metropolis(float *dst, const float *a, const float *b);
extern unsigned int vaColorLerpFunc_Metropolis(float t, unsigned int a, unsigned int b);
extern void vaPartType3bSpawnFollowedLifetime_Metropolis(void);
extern void sharedEffectBurstCreate_Metropolis(unsigned int handle, int variant,
                                               const float *position, int a, int b,
                                               int count, int flags);

extern unsigned int g_rewardEffectHandle;   /* 0x2479b0 */
extern unsigned int g_effectPhaseClock;     /* 0x2412ac */

#define MOBY_PVAR      0x0068
#define PVAR_BURST_MAG 0x002C
#define PVAR_BURST_VAR 0x0018

/* weaponRewardBuildFacingVector  50 instructions
 * contract : (float *basisOut, const float *forward) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Builds a 3x4 orthonormal basis whose third row is the negated `forward`.
 *
 * ## THE DEGENERATE-AXIS GUARD IS 0.98, AND IT SWITCHES REFERENCE VECTORS
 *
 * Two unit vectors are laid out on the stack, `{1,0,0,0}` at `sp+0` and `{0,1,0,0}` at
 * `sp+16`. The dot product of the first against the negated forward decides which is used
 * as the cross-product reference: above `|0.98|` the forward is nearly parallel to the X
 * axis, so the Y axis is used instead. Below it, X. The standard fix for a cross product
 * that would collapse to zero.
 *
 * ## `por $2, $0, $0` is an MMI instruction used only to zero 32 bytes
 *
 * One `por` producing a 128-bit zero, then two `sq`s. It is R5900-specific but entirely
 * translatable -- there is no VU macro-mode operation here, which is why the ledger does not
 * flag this function as a decline. The two `swc1`s that follow write the 1.0 components into
 * the zeroed quads.
 *
 * ## The result's third row is copied with `lq`/`sq`, not through the vector helpers
 *
 * `lq $2, 32($29)` / `sq $2, 32($17)` moves the scaled forward into place as one 16-byte
 * quad while the other two rows go through `vecCross`. Three rows, two mechanisms.
 */
void weaponRewardBuildFacingVector_Metropolis(float *basisOut, const float *forward)
{
    float axisX[4];
    float axisY[4];
    float back[4];
    float dot;

    axisX[0] = 1.0f; axisX[1] = 0.0f; axisX[2] = 0.0f; axisX[3] = 0.0f;
    axisY[0] = 0.0f; axisY[1] = 1.0f; axisY[2] = 0.0f; axisY[3] = 0.0f;

    vecScale_Metropolis(-1.0f, back, forward);
    dot = vecDot3_Metropolis(axisX, back);

    if ((dot < 0.0f ? -dot : dot) > 0.98f) {
        vecCross_Metropolis(basisOut, back, axisY);
    } else {
        vecCross_Metropolis(basisOut, back, axisX);
    }
    vecCross_Metropolis(basisOut + 4, basisOut, back);

    *(long long *)(basisOut + 8) = *(long long *)&back[0];
    *(long long *)(basisOut + 10) = *(long long *)&back[2];
}

/* weaponRewardDrawOrbitingEffects  84 instructions
 * contract : (const float *position) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `vaPartType3bSpawnFollowedLifetime` takes no arguments in the disassembly's
 *            view; its inputs arrive through globals the lerp call has just written, so the
 *            two calls are order-dependent in a way the signature does not show
 *
 * Spawns four particles around the reward, evenly phase-shifted.
 *
 * ## 1/1024 IS SPELLED AS A LITERAL, NOT A DIVISION
 *
 * `vecScale(0.0009765625, ...)` -- exactly `2^-10`. A scale that small on a world position
 * suggests the particle system wants normalised coordinates rather than a length.
 *
 * ## THE PHASE IS A TRIANGLE WAVE BUILT OUT OF AN 8-BIT WRAP
 *
 *     t = |0.5 - (255 - (clock + i * 20 & 0xff)) / 255.0|
 *
 * The mask makes the clock wrap every 256 ticks, the subtraction from 255 inverts it, and
 * the `|0.5 - x|` folds it into a 0..0.5 ramp that rises and falls. Four particles at a
 * stride of 20 sit at fixed offsets along that ramp, so they pulse in a fixed rotation.
 *
 * The 255.0 divisor is loaded once into a register before the loop and reused, while the
 * `0xff` mask is re-materialised each iteration.
 *
 * ## Two colour constants, one an address and one a packed value
 *
 * `0x200ad7ec` and `0x5ae9f8` are passed straight through. The second is small enough to be
 * a pointer into the overlay; the first is not, so they are not the same kind of thing
 * despite sharing a parameter position pair.
 */
void weaponRewardDrawOrbitingEffects_Metropolis(const float *position)
{
    float scaled[4];
    float divisor = 255.0f;
    int phase = 0;
    int i = 0;

    vecScale_Metropolis(0.0009765625f, scaled, position);

    do {
        unsigned int tick = g_effectPhaseClock + phase;
        float t;

        phase += 20;
        t = 0.5f - (float)(int)(0xFF - (tick & 0xFF)) / divisor;
        if (t < 0.0f) {
            t = -t;
        }
        vaColorLerpFunc_Metropolis(t, 0x200AD7EC, 0x5AE9F8);
        i++;
        vaPartType3bSpawnFollowedLifetime_Metropolis();
    } while (i < 4);
}

/* weaponRewardChildSpawnBurstEffect  106 instructions
 * contract : (unsigned char *moby, const float *position) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE TWO ARMS DIFFER IN ONE ARGUMENT AND NOTHING ELSE
 *
 * Both call `sharedEffectBurstCreate` with the same handle, position, zeros, count 20 and
 * flags 0. The only difference is the second argument: `pvar->+0x18` when `pvar->+0x2c` is
 * positive, and 0 otherwise. The call is written out twice rather than hoisting the variant
 * into a temporary -- seven arguments duplicated to vary one.
 *
 * ## The variant is an int field read through a float-typed test
 *
 * `pvar->+0x2c` is compared as a float (`c.lt.s` against zero) while `pvar->+0x18` is loaded
 * with `lw` and converted. Two adjacent pvar words, two different types, and the float one
 * is only ever used as a boolean.
 */
void weaponRewardChildSpawnBurstEffect_Metropolis(unsigned char *moby,
                                                  const float *position)
{
    unsigned char *pvar = *(unsigned char **)(moby + MOBY_PVAR);

    if (*(float *)(pvar + PVAR_BURST_MAG) > 0.0f) {
        sharedEffectBurstCreate_Metropolis(g_rewardEffectHandle,
                                           *(int *)(pvar + PVAR_BURST_VAR),
                                           position, 0, 0, 0x14, 0);
    } else {
        sharedEffectBurstCreate_Metropolis(g_rewardEffectHandle, 0,
                                           position, 0, 0, 0x14, 0);
    }
}
