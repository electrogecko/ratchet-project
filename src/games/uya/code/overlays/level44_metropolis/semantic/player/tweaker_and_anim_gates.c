/* Player tweaker update and the state-gated sine-motion wrappers (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int playerGetTweakerMoby_Metropolis(const unsigned char *p,
                                           const void *moby);
extern void mobyDetachManipulator_Metropolis(void *moby, void *manipulator);
extern void mobyAttachManipulator_Metropolis(void *moby, int joint,
                                             void *manipulator);
extern float springAngleToTarget_Metropolis(float *state, float *scratch,
                                            const float *target, float current,
                                            float a, float b, float c);
extern void quatFromEulerXYZ_Metropolis(float *quat, const float *euler);
extern void playerUpdateSineMotionScalar_Metropolis(void *out, float *phase,
                                                    float *carry, float amplitude,
                                                    float step, float bias);
extern void playerUpdateSineMotionVector2_Metropolis(void *out, float *phaseA,
                                                     float *phaseB,
                                                     float amplitude, float stepA,
                                                     float stepB);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 */

#define OBF_STRIDE 255
#define OBF_STEP   5

#define P_MARKER_A       0x19E4
#define P_MARKER_C       0x1A07
#define P_MOBY           0x2524
#define P_SINE_SCALAR    0x13F8   /* phase at +0x13f8, carry at +0x13fc */
#define P_SINE_VECTOR    0x1400   /* phaseA at +0x1400, phaseB at +0x1404 */

/* State ids the two gates accept. 0x7e and 0x90 are new here; the rest of the
 * enumeration is listed in decomp_notes/player_cluster_progress.md. */
#define STATE_ANIM_7E 0x7E
#define STATE_ANIM_90 0x90

/* The obfuscated-field decode, written once. Every consumer inlines it; this is
 * here so the two gates below read as gates rather than as forty instructions of
 * table walk. Parameters for these fields: store 0x3b6fe0, stride 255, step 5, no
 * divide layer. */
static unsigned int decodeMarker(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += OBF_STEP) {
        buf[i] = g_obfStoreA[((row + step) & 7) * OBF_STRIDE + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

/* playerUpdateSineMotionScalarForAnim7e90  117 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * A four-line function wearing 117 instructions of obfuscated decode. It runs the
 * scalar sine wobble only in specific animation states.
 *
 * ## Three decodes where one would do
 *
 * `+0x19e4` is decoded, and if it is 0x7e the work runs. Otherwise `+0x19e4` is
 * decoded **again** -- the identical gather, forty instructions, same field -- and
 * checked against 0x90; only then is `+0x1a07` decoded and checked against 0x7e.
 *
 * The second decode is not a different field or a different parameter set. It is the
 * same computation the compiler declined to share because each `if` arm was written
 * with its own inline call. Reproduced as three calls to one helper; the disassembly
 * has the body three times.
 *
 * So the gate is: state 0x7e, **or** (state 0x90 and secondary-marker 0x7e). Two
 * paths to one call.
 *
 * ## The constants are degrees
 *
 * Amplitude 0.3 and step 0.11635 -- and 0.11635 radians is 6.667 degrees, one
 * fifteenth of 100. Its sibling below uses 0.17453 (10 degrees), 0.02618 (1.5) and
 * 0.03491 (2). So the source wrote degrees and the compiler folded the conversion.
 *
 * ## The bias is -1.0, which selects the carry arm
 *
 * `playerUpdateSineMotionScalar` branches on `bias > 0`. A bias of -1.0 always takes
 * the differencing path, where the previous contribution is subtracted before the new
 * one is added -- so this caller never uses the simple arm at all, and the -1.0 is a
 * mode selector rather than an offset.
 */
void playerUpdateSineMotionScalarForAnim7e90_Metropolis(unsigned char *p)
{
    unsigned int state = decodeMarker(p + P_MARKER_A);

    if (state != STATE_ANIM_7E) {
        if (decodeMarker(p + P_MARKER_A) != STATE_ANIM_90) {
            return;
        }
        if (decodeMarker(p + P_MARKER_C) != STATE_ANIM_7E) {
            return;
        }
    }

    playerUpdateSineMotionScalar_Metropolis(
        *(void **)(p + P_MOBY),
        (float *)(p + P_SINE_SCALAR),
        (float *)(p + P_SINE_SCALAR + 4),
        0.3f, 0.11635f, -1.0f);
}

/* playerUpdateSineMotionVector2ForAnim7e90  119 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The two-axis sibling, with the same three-decode gate and the same two accepted
 * state combinations. The only differences are the buffer (`+0x1400` rather than
 * `+0x13f8`) and the three constants.
 *
 * Two functions 472 and 476 bytes long, of which about 360 bytes each are the
 * duplicated decode. That is worth stating because it makes the pair look far more
 * substantial than they are -- both reduce to a gate and a call.
 */
void playerUpdateSineMotionVector2ForAnim7e90_Metropolis(unsigned char *p)
{
    unsigned int state = decodeMarker(p + P_MARKER_A);

    if (state != STATE_ANIM_7E) {
        if (decodeMarker(p + P_MARKER_A) != STATE_ANIM_90) {
            return;
        }
        if (decodeMarker(p + P_MARKER_C) != STATE_ANIM_7E) {
            return;
        }
    }

    playerUpdateSineMotionVector2_Metropolis(
        *(void **)(p + P_MOBY),
        (float *)(p + P_SINE_VECTOR),
        (float *)(p + P_SINE_VECTOR + 4),
        0.17453f, 0.02618f, 0.03491f);
}

/* playerUpdateTweaker  117 instructions
 * contract : (const unsigned char *p, unsigned char *tweaker) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Springs one tweaker's three euler axes toward their targets, attaching and
 * detaching its manipulator as it starts and stops moving.
 *
 * ## "At rest" is seven conditions, and only all seven together
 *
 * The three targets at `+0x60`/`+0x64`/`+0x68` must be exactly zero, the scale at
 * `+0xac` exactly 1.0, and the three current angles at `+0x40`/`+0x44`/`+0x48` must
 * each have magnitude under 0.005. Three exact float equalities and three
 * magnitudes -- the equalities are `c.eq.s`, so a target of 1e-30 keeps the tweaker
 * awake.
 *
 * ## Detach happens only if it was attached, and the tail runs either way
 *
 * At rest with the attached flag at `+0x01` set, the manipulator is detached; with it
 * clear, nothing. Both then fall into the same three-instruction tail that clears the
 * targets and resets the scale to 1.0. So the tail is not the "moving" path's
 * epilogue -- it runs on all three exits, which is what makes the function idempotent
 * once settled.
 *
 * ## The three springs share a scratch layout offset by 0x10
 *
 * `springAngleToTarget(&angle[i], &scratch[i], 2, target[i], +0xa4, +0xa8, 0)` with
 * angle at `+0x40 + i*4` and scratch at `+0x50 + i*4`. Two spring parameters shared
 * across all three axes, and the seventh argument is always zero.
 *
 * ## Attaching uses a joint id from `+0xa0`, while the moby lookup uses `+0xa2`
 *
 * Two adjacent halfwords with different jobs: `+0xa2` selects which of the player's
 * mobys the tweaker drives (through `playerGetTweakerMoby`, whose own note records
 * that it can return a pointer where an index is expected), and `+0xa0` names the
 * joint on that moby. Reading either as the other produces a tweaker attached to the
 * right moby at the wrong joint, or the reverse.
 *
 * ## The scale is copied into three fields and then reset
 *
 * `+0x20`, `+0x24` and `+0x28` all take `+0xac`, and `+0xac` is then set back to
 * 1.0 -- so the scale is a one-shot the caller writes before the update and this
 * function consumes. The targets at `+0x60` are cleared with one `sq`, which also
 * clears `+0x6c`.
 */
void playerUpdateTweaker_Metropolis(const unsigned char *p, unsigned char *tw)
{
    void *moby = (void *)(long)playerGetTweakerMoby_Metropolis(
        p, (const void *)(long)*(short *)(tw + 0xA2));
    int i;

    if (moby == 0) {
        return;
    }

    if (*(float *)(tw + 0x60) == 0.0f && *(float *)(tw + 0x64) == 0.0f
        && *(float *)(tw + 0x68) == 0.0f && *(float *)(tw + 0xAC) == 1.0f
        && (*(float *)(tw + 0x40) < 0.005f && *(float *)(tw + 0x40) > -0.005f)
        && (*(float *)(tw + 0x44) < 0.005f && *(float *)(tw + 0x44) > -0.005f)
        && (*(float *)(tw + 0x48) < 0.005f && *(float *)(tw + 0x48) > -0.005f)) {
        if (tw[0x01] != 0) {
            mobyDetachManipulator_Metropolis(moby, tw);
        }
        *(long long *)(tw + 0x60) = 0;
        *(long long *)(tw + 0x68) = 0;
        *(float *)(tw + 0xAC) = 1.0f;
        return;
    }

    for (i = 0; i < 3; i++) {
        springAngleToTarget_Metropolis(
            (float *)(tw + 0x40 + i * 4), (float *)(tw + 0x50 + i * 4),
            (const float *)(long)2, *(float *)(tw + 0x60 + i * 4),
            *(float *)(tw + 0xA4), *(float *)(tw + 0xA8), 0.0f);
    }

    if (tw[0x01] == 0) {
        mobyAttachManipulator_Metropolis(moby, *(short *)(tw + 0xA0), tw);
    }
    quatFromEulerXYZ_Metropolis((float *)(tw + 0x10), (const float *)(tw + 0x40));

    *(float *)(tw + 0x28) = *(float *)(tw + 0xAC);
    *(float *)(tw + 0x20) = *(float *)(tw + 0xAC);
    *(float *)(tw + 0x24) = *(float *)(tw + 0xAC);

    *(long long *)(tw + 0x60) = 0;
    *(long long *)(tw + 0x68) = 0;
    *(float *)(tw + 0xAC) = 1.0f;
}
