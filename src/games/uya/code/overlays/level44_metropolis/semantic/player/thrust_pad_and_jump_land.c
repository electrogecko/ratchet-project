/* Player ideal-thrust refresh from pad input and jump/land state transitions
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vecLength3_Metropolis(const float *v);
extern void vecDivideByScalar_Metropolis(float *dst, const float *src, float s);
extern void vecTransformByMatrix3_Metropolis(float *dst, const float *src,
                                             const float *m);
extern float vaFastArcTan_Metropolis(float y, float x);
extern float angleAbsDelta_Metropolis(float a, float b);
extern float angleAddWrapPi_Metropolis(float a, float b);
extern float playerGetMovementSpaceFacingYaw_Metropolis(unsigned char *p);
extern void playerSetMovementSpaceZ_Metropolis(unsigned char *p, float *dst,
                                               const float *src, float z);
extern void vecNormalizeToLength_Metropolis(float *dst, const float *src,
                                            float len);
extern int vaPadRingBitsOn_Metropolis(int a, int b, int c, void *pad);
extern int playerGetEquippedWeaponSlot_Metropolis(unsigned char *p);
extern int padMapMaskForControlScheme_Metropolis(int scheme, int playerIndex);
extern int padGetHeldMask_Metropolis(void);
extern int playerTransitionAnim_Metropolis(unsigned char *p, int seq, int mode,
                                           int flag, float blend);
extern void playerSetPendingAnimFrameWindow_Metropolis(unsigned char *p, int a,
                                                       int b);
extern void vecClampLengthInPlace_Metropolis(float *v, float maxLen);
extern int playerResolveWeaponSwitchAnimSeq_Metropolis(unsigned char *p, int mode);

extern unsigned char g_obfStoreA[];     /* 0x3b6fe0 */
extern unsigned int g_obfSalt;          /* 0x248048 */
extern int g_landAnimSelector;          /* 0x24619c */

#define P_PAD_X         0x0110
#define P_PAD_Y         0x0114
#define P_FACING_YAW    0x00B8
#define P_THRUST_LEN    0x0FB0
#define P_THRUST_DIR    0x0FC0
#define P_THRUST_ANGLE  0x0FD0
#define P_AIM_ROLL      0x23B8
#define P_AIM_BASIS     0x23C0
#define P_SPACE_MODE    0x1A06
#define P_SPACE_KIND    0x1310
#define P_QUADRANT      0x03E7
#define P_QUADRANT_HOT  0x03E6
#define P_QUAD_BLOCK    0x03E4
#define P_THRUST_MUL    0x2468
#define P_PAD_BLOCK     0x2534
#define P_PLAYER_INDEX  0x2544
#define P_MOBY          0x2524

#define P_LAND_TIMER    0x2450
#define P_LAND_HEIGHT   0x01A8
#define P_JUMP_BLOCK    0x0320
#define P_JUMP_FLAG_A   0x0372
#define P_JUMP_FLAG_B   0x1A09
#define P_JUMP_MARKER   0x19E5
#define P_MARKER_A      0x19E4
#define P_LAND_KIND     0x14AC
#define P_LAND_LATCH    0x142E
#define P_LAND_MODE     0x0618
#define P_LAND_VEC      0x0190   /* p + 400 */

#define STATE_JUMP_10 0x10

static unsigned int decodeA5(const unsigned char *field)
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
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

/* The writer, with the encoded value as an argument -- see the notes on
 * playerHandleJumpLandTransitions below. */
static void encodeA5(unsigned char *field, unsigned int value)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int i;
    int step;

    if (*field == 0) {
        *field = ++g_obfStoreA[0];
    } else {
        unsigned char old = *field;
        *field = g_obfStoreA[1];
        g_obfStoreA[1] = old;
    }

    marker = *field;
    key = *(unsigned int *)&g_obfStoreA[((address * g_obfSalt) % 510) * 4];
    *(unsigned int *)&buf[0] = address ^ key;
    *(unsigned int *)&buf[4] = key ^ value;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        g_obfStoreA[((row + step) & 7) * 255 + marker + 1] = buf[i];
    }
}

/* playerRefreshIdealThrustFromPad  249 instructions
 * contract : (unsigned char *p, int applyDeadzone, float scale) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Converts the raw pad stick into the ideal thrust direction, magnitude, angle and
 * quadrant.
 *
 * ## The Y axis is negated at the very first instruction
 *
 * `+0x114` is stored as `-y` into the scratch vector before anything else touches it,
 * and every later use -- the deadzone, the length, the `atan2`, the basis transform --
 * sees the negated value. There is no second negation to undo it.
 *
 * ## The deadzone is axis snapping, and it uses branch-likely as a *conditional store*
 *
 * `if (|a| > 0.7 && |b| < 0.12) b = 0`, applied in both directions. Each zeroing is a
 * `bc1tl` whose target is its own fall-through -- the branch changes nothing about
 * control flow and exists solely to make the delay-slot `sw $0` conditional.
 *
 * That idiom has no straightforward C spelling as written; a plain `if` produces the
 * same semantics but a different instruction shape, so it is worth flagging before any
 * matching attempt.
 *
 * ## The deadzone runs only for mode 1
 *
 * `applyDeadzone != 1` jumps past all four tests. `playerHandleJumpLandTransitions`
 * calls with 0, so landings get the raw stick.
 *
 * ## Normalisation is conditional on length > 1
 *
 * `vecDivideByScalar` runs only when the stick magnitude exceeds 1.0 -- a square gate
 * reaching outside the unit circle is scaled in, everything inside is left alone. So
 * the length is preserved for partial deflection and clamped for full.
 *
 * ## The all-zero stick takes a completely different exit
 *
 * Both components exactly zero: thrust length is zeroed and the angle comes from
 * `playerGetMovementSpaceFacingYaw` (space mode set) or the plain `+0xb8` facing
 * (mode clear). Then a fixed (1,0,0) is transformed by the moby's matrix and the
 * function **returns** -- skipping the quadrant, the aim wrap and the final scale.
 *
 * ## The quadrant is four `angleAbsDelta` calls against pi/2, 0 and pi
 *
 * Result 3, 1, 0 in that order, defaulting to 2. Each compares against pi/4, so the
 * quadrants are the four 90-degree sectors and 2 is the *unmatched* case rather than a
 * tested one.
 *
 * ## The "hot" quadrant byte needs both a quadrant and a thrust
 *
 * `+0x3e6` is 1 only when the quadrant is 3 **and** `+0x2468 > 0.15`; every other path
 * writes 0. `+0x3e7` gets the quadrant unconditionally, in a delay slot.
 *
 * ## The final basis transform swaps the components
 *
 * `-x` is written to slot 1 and `-y` to slot 0 before
 * `vecTransformByMatrix3(p+0xfc0, scratch, p+0x23c0)`. Combined with the negation at
 * entry, the stick's y ends up as the basis's x with its original sign.
 */
void playerRefreshIdealThrustFromPad_Metropolis(unsigned char *p, int applyDeadzone,
                                                float scale)
{
    float stick[4];
    float basis[4];
    float len;
    float angle;
    int quadrant;

    stick[0] = *(float *)(p + P_PAD_X);
    stick[1] = -*(float *)(p + P_PAD_Y);

    if (applyDeadzone == 1) {
        if (fabsf(stick[1]) > 0.69999999f && fabsf(stick[0]) < 0.11999999f) {
            stick[0] = 0.0f;
        }
        if (fabsf(stick[0]) > 0.69999999f && fabsf(stick[1]) < 0.11999999f) {
            stick[1] = 0.0f;
        }
    }

    len = vecLength3_Metropolis(stick);
    if (len > 1.0f) {
        vecDivideByScalar_Metropolis(stick, stick, len);
    }

    if (stick[0] == 0.0f && stick[1] == 0.0f) {
        *(float *)(p + P_THRUST_LEN) = 0.0f;
        if (p[P_SPACE_MODE] != 0) {
            *(float *)(p + P_THRUST_ANGLE) =
                playerGetMovementSpaceFacingYaw_Metropolis(p);
        } else {
            *(float *)(p + P_THRUST_ANGLE) = *(float *)(p + P_FACING_YAW);
        }

        basis[0] = 1.0f;
        basis[1] = 0.0f;
        basis[2] = 0.0f;
        basis[3] = 0.0f;
        vecTransformByMatrix3_Metropolis(
            (float *)(p + P_THRUST_DIR), basis,
            (const float *)(*(unsigned char **)(p + P_MOBY) + 192));
        return;
    }

    *(float *)(p + P_THRUST_ANGLE) =
        vaFastArcTan_Metropolis(-stick[1], -stick[0]);

    if (*(short *)(p + P_QUAD_BLOCK) == 0
        && *(int *)(p + P_SPACE_KIND) == 1
        && vaPadRingBitsOn_Metropolis(40, 2, 0, *(void **)(p + P_PAD_BLOCK))
        && playerGetEquippedWeaponSlot_Metropolis(p) != 10
        && decodeA5(p + P_MARKER_A) != STATE_JUMP_10) {

        angle = vaFastArcTan_Metropolis(stick[0], stick[1]);

        quadrant = 2;
        if (angleAbsDelta_Metropolis(angle, 1.5707964f) < 0.78539819f) {
            quadrant = 3;
        } else if (angleAbsDelta_Metropolis(angle, 0.0f) < 0.78539819f) {
            quadrant = 1;
        } else if (angleAbsDelta_Metropolis(angle, 3.1415927f) < 0.78539819f) {
            quadrant = 0;
        }

        p[P_QUADRANT] = (unsigned char)quadrant;
        if (quadrant == 3 && *(float *)(p + P_THRUST_MUL) > 0.15000001f) {
            p[P_QUADRANT_HOT] = 1;
        } else {
            p[P_QUADRANT_HOT] = 0;
        }
    }

    *(float *)(p + P_THRUST_ANGLE) =
        angleAddWrapPi_Metropolis(*(float *)(p + P_THRUST_ANGLE),
                                  *(float *)(p + P_AIM_ROLL));

    basis[0] = -stick[1];
    basis[1] = -stick[0];
    basis[2] = 0.0f;
    basis[3] = 0.0f;
    vecTransformByMatrix3_Metropolis((float *)(p + P_THRUST_DIR), basis,
                                     (const float *)(p + P_AIM_BASIS));

    playerSetMovementSpaceZ_Metropolis(p, (float *)(p + P_THRUST_DIR),
                                       (const float *)(p + P_THRUST_DIR), 0.0f);
    vecNormalizeToLength_Metropolis((float *)(p + P_THRUST_DIR),
                                    (const float *)(p + P_THRUST_DIR), 1.0f);

    *(float *)(p + P_THRUST_LEN) = scale * vecLength3_Metropolis(stick);
}

/* playerHandleJumpLandTransitions  248 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Picks the landing transition: jump-again, a hard land, a soft land, or a plain
 * return to idle. Exactly one of four transitions runs per call.
 *
 * ## It contains the obfuscated-field WRITER, inline -- and it writes a **1**
 *
 * `+0x144..+0x1fc` is the encoder, with the salt at 0x248048 and the modulus 510, this
 * time targeting `+0x19e5` -- a **third** marker byte between the two already known.
 * Crucially the payload here is
 *
 *     buf[0..3] = address ^ K
 *     buf[4..7] = K ^ 1        <-- `xori $4,$3,0x1`
 *
 * so the field decodes to **1**, not 0. The earlier writer
 * (`playerInitializeLocalRuntimeState`) stores the bare key and therefore encodes 0.
 *
 * That corrects a standing inference. "The first decode yields 0" was a property of
 * *that writer's argument*, not of the scheme: the encoded value is an ordinary
 * parameter and the compiler folds it into a single `xori`. A shared encoder helper
 * takes the value alongside the store, stride and step.
 *
 * The marker issue is the counter-swap already recorded: fresh fields take
 * `++store[0]`, existing ones exchange with `store[1]`.
 *
 * ## The pad gate is a mask intersection, then a *rejection* on bit 4
 *
 * `pad->+0x1a0 & padMapMaskForControlScheme(8, index)` must be non-zero **and**
 * `padGetHeldMask() & 0x10` must be zero. Two different pad sources, opposite senses,
 * and only then does the jump-again transition run.
 *
 * ## `+0x14ac` is read three times against three different bounds
 *
 * `>= 6` picks blend 14 over 8; `>= 4` forces the soft land; `< 13` requires
 * `+0x618 & 2`. Three thresholds on one byte in one function, none of them a shared
 * constant -- so it is a graded landing severity, not a flag.
 *
 * ## `+0x618 & 2` is tested on both sides of the transition
 *
 * Checked before the state-0 transition and again after it returns. The transition can
 * clear it, and the follow-up sound only plays if it survived. Reading it as one test
 * hoisted out plays a sound the original suppresses.
 *
 * ## The two flag bytes are an OR, not an AND
 *
 * `+0x372` or `+0x1a09` selects the hard land (mode argument 1); neither selects the
 * soft one (argument 0), whose return value then gates the whole encode block. So the
 * transition's *result* decides whether the marker is written.
 *
 * ## Every blend constant here is negative
 *
 * -2.0, -2.0, -1.0 in three of the four transitions, against a positive integer blend
 * in the fourth. The sign is the distinguishing argument, not the magnitude.
 */
void playerHandleJumpLandTransitions_Metropolis(unsigned char *p)
{
    int (*transition)(unsigned char *, int, int, int, int);
    unsigned char *pad;
    float height;
    int blend;

    *(int *)(p + P_LAND_TIMER) = 0;
    playerRefreshIdealThrustFromPad_Metropolis(p, 0, 1.0f);

    pad = *(unsigned char **)(p + P_PAD_BLOCK);
    if ((*(int *)(pad + 416)
         & padMapMaskForControlScheme_Metropolis(8, *(int *)(p + P_PLAYER_INDEX)))
        && (padGetHeldMask_Metropolis() & 0x10) == 0) {

        transition = *(int (**)(unsigned char *, int, int, int, int))(
            *(unsigned char **)(p + 0x14) + 52);
        transition(p, 4, 0, 0, 1);
        playerTransitionAnim_Metropolis(p, 13, 2, 0, -2.0f);
        playerSetPendingAnimFrameWindow_Metropolis(p, 3, 18);
        return;
    }

    if (*(float *)(p + P_THRUST_MUL) > 0.30000001f
        && *(short *)(p + P_JUMP_BLOCK) == 0) {

        transition = *(int (**)(unsigned char *, int, int, int, int))(
            *(unsigned char **)(p + 0x14) + 52);

        if (p[P_JUMP_FLAG_A] != 0 || p[P_JUMP_FLAG_B] != 0) {
            transition(p, 2, 1, 0, 1);
            return;
        }
        if (transition(p, 2, 0, 0, 1)) {
            encodeA5(p + P_JUMP_MARKER, 1);

            blend = (p[P_LAND_KIND] >= 6) ? 14 : 8;
            playerTransitionAnim_Metropolis(p, 4, g_landAnimSelector, 0,
                                            (float)blend);
            p[P_LAND_LATCH] = 1;
        }
        return;
    }

    height = *(float *)(p + P_LAND_HEIGHT);

    if ((height > 0.050000012f && p[P_LAND_KIND] >= 4)
        || decodeA5(p + P_MARKER_A) == STATE_JUMP_10) {

        transition = *(int (**)(unsigned char *, int, int, int, int))(
            *(unsigned char **)(p + 0x14) + 52);
        if (transition(p, 3, 0, 0, 1)) {
            playerTransitionAnim_Metropolis(p, 5, 0, 0, -1.0f);
            vecClampLengthInPlace_Metropolis((float *)(p + P_LAND_VEC),
                                             0.083333336f);
        }
        return;
    }

    if (p[P_LAND_KIND] < 13 && (*(int *)(p + P_LAND_MODE) & 2) == 0) {
        return;
    }

    transition = *(int (**)(unsigned char *, int, int, int, int))(
        *(unsigned char **)(p + 0x14) + 52);
    if (!transition(p, 0, 0, 0, 1)) {
        return;
    }
    if ((*(int *)(p + P_LAND_MODE) & 2) == 0) {
        return;
    }

    playerTransitionAnim_Metropolis(
        p, playerResolveWeaponSwitchAnimSeq_Metropolis(p, 0), 0, 0, -2.0f);
}
