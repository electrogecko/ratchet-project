/* Recovered direct-call angular-rate setup on the camera state (Task 16, unnamed recovered-call
 * tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern unsigned char g_playerCameraBlocks[];   /* 0x24a040, stride 0x460 */

#define PCB_STRIDE         0x0460   /* 1120 */
#define PCB_ACTIVE_CONTEXT 0x0050
#define CONTEXT_MODE       0x0086   /* short */
#define CONTEXT_STATE      0x0070

#define CS_SCALAR          0x004C
#define CS_RATE_A          0x0054
#define CS_RATE_B          0x0058

#define DEG_TO_RAD         0.017453292f   /* 0x3c8efa35 */
#define PER_3600           0.00027777778f /* 0x3991a2b4 = 1/3600 */

/* metropolisRecoveredDirectCall_0042ee88  104 bytes / 26 instructions
 * proposed : cameraSetAngularRates  == metropolisRecoveredDirectCall_0042ee88 0x42ee88
 * evidence : sole caller `cameraAdvanceTargetModeState`; it converts two of its three floats from
 *            degrees and stores all three into the camera state behind the usual mode gate.
 * contract : (int playerIndex, float scalar, float rateA, float rateB) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0x4c`, `+0x54` and `+0x58` are unnamed elsewhere; which of the two rates is pitch
 *            and which is yaw is not decidable here
 *
 * ## THE TWO MAGIC CONSTANTS ARE pi/180 AND 1/3600
 *
 *     0x3c8efa35 = 0.017453292f   -- pi / 180, degrees to radians
 *     0x3991a2b4 = 0.00027777778f -- 1 / 3600
 *
 * Both are built with `lui` + `ori` + `mtc1` rather than loaded from a literal pool, and the two
 * multiplies are applied in that order: `value * (pi/180) * (1/3600)`. Folding them into a single
 * constant `4.8481368e-6f` is arithmetically defensible and **will not match** -- two `mul.s`
 * instructions become one.
 *
 * The composite factor converts **degrees per hour into radians per tick** if the tick is a
 * second, or degrees-per-minute into radians-per-frame at 60 Hz. Which reading is right depends on
 * the consumer; recorded as the arithmetic, not as a unit claim.
 *
 * ## THE FIRST FLOAT IS STORED RAW
 *
 * `$f12` goes straight to `+0x4c` with no conversion, while `$f13` and `$f14` are both scaled. So
 * the three parameters are not homogeneous -- one is already in the state's units and two are in
 * degrees. A reconstruction that scales all three, or none, is wrong in a way no gate will catch.
 *
 * Note the raw store is emitted **first**, between the two pairs of multiplies, and the two scaled
 * stores land in the order `+0x58` then `+0x54` -- descending, like the euler accumulator in batch
 * 16. Address order is not emission order anywhere in this tier.
 *
 * ## The state pointer is carried biased by 32
 *
 *     lw    $2,112($3)      ; context->state
 *     addiu $2,$2,32
 *     swc1  $f12,44($2)     ; -> state + 0x4c
 *
 * Second sighting of the biased-pointer idiom after `cameraEnsureAuxContextEffect` (batch 4, which
 * biased by `0x60`). The literal offsets `0x4c`/`0x54`/`0x58` never appear; only `44`/`52`/`56` do.
 * **Grepping for a field offset will miss functions that reach it through a biased base.**
 *
 * ## Mode gate: "do nothing", as in batches 1 and 14
 *
 * `context->CONTEXT_MODE != 0` returns immediately, so an externally driven camera silently
 * discards all three values. Third consumer behaviour for that field is still not a property of
 * the block -- `cameraEnsureAuxContextEffect` branches on it instead.
 */
void cameraSetAngularRates_Metropolis(int playerIndex, float scalar, float rateA, float rateB)
{
    unsigned char *block = g_playerCameraBlocks + playerIndex * PCB_STRIDE;
    unsigned char *context = *(unsigned char **)(block + PCB_ACTIVE_CONTEXT);
    unsigned char *state;

    if (*(short *)(context + CONTEXT_MODE) != 0) {
        return;
    }
    state = *(unsigned char **)(context + CONTEXT_STATE);

    *(float *)(state + CS_SCALAR) = scalar;
    *(float *)(state + CS_RATE_B) = rateB * DEG_TO_RAD * PER_3600;
    *(float *)(state + CS_RATE_A) = rateA * DEG_TO_RAD * PER_3600;
}
