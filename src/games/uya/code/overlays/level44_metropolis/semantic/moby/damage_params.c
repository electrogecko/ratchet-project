/* Moby random damage-effect parameter selection (Task 13, semantic reconstruction
 * -- not linked). */
#include "uya_overlay_types.h"

extern int randomIntMod_Metropolis(int n);
extern float randomFloatRange_Metropolis(float lo, float hi);

/* The same per-second to per-frame conversions mobyLoadSequenceDamagePulseConfig
 * uses: 1/60 for rates, 1/3600 for accelerations. */
#define PER_FRAME_RATE  (1.0f / 60.0f)
#define PER_FRAME_ACCEL (1.0f / 3600.0f)

/* mobyResolveRandomDamageEffectParamsByType  ~150 instructions
 * contract : (Moby *m, int type, int unused, float *outA, float *outB, float *outC,
 *             float *outD, float *outE, float *outF, float *outG,
 *             unsigned char *outFlag) -> int, 1 on success and 0 when the class has
 *            no sequence of this type
 * confidence: high on the selection and the first four jitters; the final jitter
 *            and the return value are read from the pattern the earlier ones
 *            establish rather than from the full tail.
 * matchable: NO -- mechanical retail classes: sq-lq-callee-saved-frame; evidence: `lq` and `sq` — YES for data movement, NO for the register frame
 * risks     : eleven output pointers, four of them arriving on the stack at +0xc0,
 *            +0xc8 and +0xd0. Getting that arity wrong misdirects every write.
 *
 * The randomised sibling of mobyLoadSequenceDamagePulseConfig: instead of taking a
 * sequence index, it picks uniformly among the class's sequences whose damage
 * config matches a type, then perturbs the result.
 *
 * ## Two passes over the same list, and the second must repeat the filter
 *
 * The first pass counts matching sequences; `randomIntMod` picks one; the second
 * pass walks again and decrements toward zero. The filter is applied identically in
 * both -- a second pass that indexed directly would land on the n-th *sequence*
 * rather than the n-th *match*.
 *
 * ## The jitter bands differ per output and are not symmetric
 *
 * | output | band |
 * |---|---|
 * | A | x0.87 .. x1.13 |
 * | B, C | x0.85 .. x1.15 |
 * | F | x0.90 .. x1.10 |
 *
 * A's band is narrower and *asymmetric about 1.0* (0.87/1.13), which is not a
 * rounding artifact of the other two -- the constants are distinct literals. Two
 * outputs, D and E, are copied without any jitter at all.
 *
 * Applying one band to everything would compile and would quietly change the feel
 * of every damage effect.
 *
 * ## The scaling happens before the jitter
 *
 * Values are converted to per-frame units first, then randomised, so the jitter is
 * applied in frame space. Reversing the order changes nothing numerically here
 * because both are multiplications -- but it would if a clamp were ever inserted
 * between them.
 */
int mobyResolveRandomDamageEffectParamsByType_Metropolis(
        Moby *m, int type, int unused,
        float *outA, float *outB, float *outC, float *outD,
        float *outE, float *outF, float *outG, unsigned char *outFlag)
{
    unsigned char *cls = (unsigned char *)m->pClass;
    int matches = 0;
    int pick;
    int i;

    (void)unused;

    for (i = 0; i < cls[0x0C]; i++) {
        unsigned char *cfg =
            *(unsigned char **)(*(unsigned char **)(cls + 0x48 + i * 4) + 0x14);

        if (cfg != 0 && cfg[0] == (unsigned char)type) {
            matches++;
        }
    }
    if (matches == 0) {
        return 0;
    }

    pick = randomIntMod_Metropolis(matches);

    cls = (unsigned char *)m->pClass;
    if (cls[0x0C] == 0) {
        return 0;
    }

    for (i = 0; i < cls[0x0C]; i++) {
        unsigned char *cfg =
            *(unsigned char **)(*(unsigned char **)(cls + 0x48 + i * 4) + 0x14);

        if (cfg == 0 || cfg[0] != (unsigned char)type) {
            continue;
        }
        if (pick != 0) {
            pick--;
            continue;
        }

        *outA = *(float *)(cfg + 0x08) * PER_FRAME_RATE;
        *outB = *(float *)(cfg + 0x0C) * PER_FRAME_RATE;
        *outC = *(float *)(cfg + 0x10) * PER_FRAME_ACCEL;
        *outD = *(float *)(cfg + 0x14) * PER_FRAME_ACCEL;
        *outF = *(float *)(cfg + 0x04) * PER_FRAME_ACCEL;
        *outE = *(float *)(cfg + 0x18);
        *outG = *(float *)(cfg + 0x1C);

        if (cfg[1] != 0) {
            *outFlag = cfg[1];
        }

        *outA = randomFloatRange_Metropolis(*outA * 0.87f, *outA * 1.13f);
        *outB = randomFloatRange_Metropolis(*outB * 0.85f, *outB * 1.15f);
        *outC = randomFloatRange_Metropolis(*outC * 0.85f, *outC * 1.15f);
        *outF = randomFloatRange_Metropolis(*outF * 0.90f, *outF * 1.10f);

        return 1;
    }
    return 0;
}
