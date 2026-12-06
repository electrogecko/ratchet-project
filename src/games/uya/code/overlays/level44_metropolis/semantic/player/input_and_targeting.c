/* Player pad input, roster HUD requests, facing yaw and target caching (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float vaFastSinf_Metropolis(float x);
extern float vaFastCosf_Metropolis(float x);
extern float vaFastArcTan_Metropolis(float dy, float dx);
extern void matrixFromEuler4x4_Metropolis(float *matrix, const float *euler);
extern void vecTransformByMatrix4_Metropolis(float *dst, const float *src,
                                             const float *matrix);
extern float vecLength3_Metropolis(const float *v);
extern void vecClampLengthInPlace_Metropolis(float *v, float limit);
extern int vaFastDecTimeShort_Metropolis(void *timer);
extern void playerUpdateControlAssistTimer_Metropolis(unsigned char *p);
extern int padMapMaskForControlScheme_Metropolis(int mask, int scheme);
extern int padGetPressedMask_Metropolis(void *pad);
extern int padGetReleasedMask_Metropolis(void *pad);
extern void uiMarkPlayerRosterSlotDirty_Metropolis(int slot);
extern float playerMeasureClampedInputVectorLength_Metropolis(
    const unsigned char *p, const float *v);
extern void playerResolvePendingWeaponSwitch_Metropolis(unsigned char *p);
extern int playerHasWeaponUpgradeBit_Metropolis(const unsigned char *p, int weapon);
extern void playerTransitionAnim_Metropolis(unsigned char *p, int seq, int a, int b,
                                            float blend);
extern void *mobyGetPVarStateObject_Metropolis(void *moby);
extern void *mobyFindBestTargetWithinDistanceAndAngleLimits_Metropolis(
    void *a, void *b, float f0, float f1, float f2, float f3, float f4,
    void *out, int c, int d, int e, int f);

extern unsigned char g_weaponTable[];      /* 0x3ba050, 0x80 per weapon */
extern unsigned char g_rosterRequestTable[]; /* 0x3a18a0, 28 bytes per entry */
extern int g_frameCounter;                 /* 0x2412ac */
extern unsigned char g_obfStoreA[];        /* 0x3b6fe0 */

#define P_MOVEMENT_SPACE  0x00B0
#define P_INPUT_VEC       0x0110
#define P_FACING_A        0x0230
#define P_FACING_B        0x0234
#define P_STICK_X         0x0110
#define P_STICK_Y         0x0114
#define P_THRUST          0x0FB4
#define P_MARKER_A        0x19E4
#define P_SWITCH_PENDING  0x1A07
#define P_SWITCH_ENABLE   0x1A05
#define P_SWITCH_BLOCK    0x1A08
#define P_SLOT_KIND       0x0474
#define P_SLOT_WEAPON_ID  0x0478
#define P_ROSTER_TIMER_A  0x24A6
#define P_ROSTER_TIMER_B  0x24A8
#define P_ROSTER_DIRTY    0x24AA
#define P_ROSTER_SLOT     0x24C9
#define P_CARRIED_FLAG    0x251C
#define P_HUD_BLOCK       0x1A0C
#define P_SESSION_BLOCK   0x2544
#define P_SUBSTRUCT_B     0x2534
#define P_TARGET_CACHE    0x24E8
#define P_TARGET_SOURCE   0x03E0
#define P_LINK            0x2548

#define ROSTER_REQUEST_STATE 0x37
#define ROSTER_TIMER_RESET   20

/* playerGetMovementSpaceFacingYaw  84 instructions
 * contract : (const unsigned char *p) -> float
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Returns the yaw of the player's facing measured in movement space, through up to
 * four successive transforms.
 *
 * ## The fast path is a pair of float equalities against zero
 *
 * `+0x230` and `+0x234` both zero means no correction is needed and the yaw comes
 * straight from the once-transformed unit vector. Two `c.eq.s` against a register
 * zeroed by `mtc1 $0` -- so the test is exact-zero, not a tolerance, and a facing of
 * 1e-30 takes the long path.
 *
 * ## The long path builds three euler matrices and applies them in sequence
 *
 * `atan2(+0x234, +0x230)` negated becomes a yaw matrix; the vector is transformed by
 * it, then by a matrix built from the *result's* own yaw negated, then by the first
 * matrix's negation again. Each `matrixFromEuler4x4` writes into the same scratch and
 * each `vecTransformByMatrix4` reads the previous output.
 *
 * Three negations in a row, none of them cancelling, and the intermediate yaw at
 * `+0x58` of the stack is re-read after the second transform. That chain is the
 * function -- a reconstruction that collapsed it into one composed matrix would be
 * mathematically different because the intermediate atan2 is recomputed from the
 * partly-transformed vector.
 *
 * ## The unit vector is built from cos/sin of zero
 *
 * Both trig calls take `$f20`, which was zeroed at entry -- so the seed is `(1, 0, 0)`
 * and the two calls are the compiler declining to fold opaque functions. Same shape
 * as `playerConvertThrustToMotion`.
 */
float playerGetMovementSpaceFacingYaw_Metropolis(const unsigned char *p)
{
    float matrix[16];
    float vec[4];
    float scratch[4];
    float second[4];
    float yaw;

    vec[0] = vaFastCosf_Metropolis(0.0f);
    vec[1] = vaFastSinf_Metropolis(0.0f);
    vec[2] = 0.0f;

    matrixFromEuler4x4_Metropolis(matrix, (const float *)(p + P_MOVEMENT_SPACE));
    vecTransformByMatrix4_Metropolis(vec, vec, matrix);

    if (*(const float *)(p + P_FACING_A) == 0.0f
        && *(const float *)(p + P_FACING_B) == 0.0f) {
        return vaFastArcTan_Metropolis(vec[0], vec[1]);
    }

    scratch[0] = 0.0f;
    scratch[1] = 0.0f;
    scratch[2] = 0.0f;
    second[0] = *(const float *)(p + P_FACING_A);
    second[1] = *(const float *)(p + P_FACING_B);

    scratch[2] = -vaFastArcTan_Metropolis(*(const float *)(p + P_FACING_A),
                                          *(const float *)(p + P_FACING_B));
    matrixFromEuler4x4_Metropolis(matrix, scratch);
    vecTransformByMatrix4_Metropolis(vec, vec, matrix);
    vecTransformByMatrix4_Metropolis(second, second, matrix);

    scratch[1] = -vaFastArcTan_Metropolis(second[2], second[0]);
    matrixFromEuler4x4_Metropolis(matrix, scratch);
    vecTransformByMatrix4_Metropolis(vec, vec, matrix);

    scratch[2] = -scratch[2];
    matrixFromEuler4x4_Metropolis(matrix, scratch);
    vecTransformByMatrix4_Metropolis(vec, vec, matrix);

    return vaFastArcTan_Metropolis(vec[0], vec[1]);
}

/* playerTryPendingWeaponSwitchAnim  87 instructions
 * contract : (unsigned char *p) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Starts the weapon-switch animation if everything lines up, and reports whether it
 * did. Every failing path returns 0 through the same instruction.
 *
 * ## Three flags gate it and one of them is inverted
 *
 * `+0x1a07` set, `+0x1a05` set, `+0x1a08` **clear**. The third is a block rather than
 * an enable, and it sits between two enables with the same shape -- the only
 * distinguishing feature is the `bnez`.
 *
 * ## Switching to the weapon already held delegates instead of animating
 *
 * When slot 0's weapon id equals `+0x244c`, the call goes to
 * `playerResolvePendingWeaponSwitch` and this function returns 0. So "already
 * holding it" is not a failure and not a switch -- it is a third outcome routed
 * elsewhere, and the 0 return is shared with the genuine failures.
 *
 * ## The animation sequence comes through the upgrade redirect
 *
 * The third consumer of `table[weapon].+0x21`, after the switch-anim resolver and the
 * ammo lookup. `+0x0c` of the resolved row is the sequence halfword.
 *
 * ## The thrust is clamped down to 0.025 before the transition
 *
 * `vecClampLengthInPlace(p + 0x190, 0.025)` and then `+0xfb4` is lowered to 0.025 if
 * it exceeds it -- two different clamps with the same constant, one on a vector and
 * one on a scalar. The transition blend is 11.0 (0x41300000).
 *
 * ## The success path writes two fields and the vtable call gates it
 *
 * `p->+0x14`'s `+0x34` slot is called with five arguments and a zero return abandons
 * the switch after the clamps have already been applied. So a refused switch still
 * costs the thrust reduction.
 */
int playerTryPendingWeaponSwitchAnim_Metropolis(unsigned char *p)
{
    const unsigned char *entry;
    int weapon;
    int sequence;
    int (*check)(unsigned char *, int, int, int, int);

    if (p[P_SWITCH_PENDING] == 0) {
        return 0;
    }
    if (p[P_SWITCH_ENABLE] == 0) {
        return 0;
    }
    if (p[P_SWITCH_BLOCK] != 0) {
        return 0;
    }

    weapon = -1;
    if (*(int *)(p + P_SLOT_KIND) == 2) {
        weapon = *(int *)(p + P_SLOT_WEAPON_ID);
    }
    if (weapon == *(int *)(p + 0x244C)) {
        playerResolvePendingWeaponSwitch_Metropolis(p);
        return 0;
    }
    if (*(int *)(p + 0x03FC) < 5) {
        return 0;
    }

    entry = g_weaponTable + weapon * 0x80;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weapon) != 0) {
        entry = g_weaponTable + (signed char)entry[0x21] * 0x80;
    }
    sequence = *(const short *)(entry + 0x0C);

    check = *(int (**)(unsigned char *, int, int, int, int))(
        *(unsigned char **)(p + 0x14) + 0x34);
    if (check(p, 0, 0, 0, 1) == 0) {
        return 0;
    }

    vecClampLengthInPlace_Metropolis((float *)(p + 0x0190), 0.025f);
    if (0.025f < *(float *)(p + P_THRUST)) {
        *(float *)(p + P_THRUST) = 0.025f;
    }

    playerTransitionAnim_Metropolis(p, sequence, 0, 0, 11.0f);

    if (*(int *)(p + 0x0748) != 0) {
        *(int *)(p + 0x0754) = 1;
    }
    *(int *)(p + 0x244C) = sequence;
    return 1;
}

/* playerUpdateRosterHudRequestInput  82 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Ticks two roster timers and, in one specific player state, turns a pad button into
 * a roster HUD request.
 *
 * ## The timers are ticked unconditionally, before every gate
 *
 * Both `vaFastDecTimeShort` calls happen first. So the timers run down whether or not
 * the player is in the state that can set them -- which is what makes them cooldowns
 * on the request rather than on the state.
 *
 * ## Five gates, and the first is the decoded state marker against 0x37
 *
 * The 255/5 decode of `+0x19e4` must equal 0x37; then no carried flag, then `+0x1a0c`
 * clear, then the session request table entry must be NULL. Four of the five are
 * `bnezl`/`beqzl` straight into the epilogue -- the function is mostly exits.
 *
 * ## Press sets the first timer, release sets the second, and both are 20
 *
 * `padGetPressedMask & 0x10` writes 20 into `+0x24a6`; then, only if that timer is
 * **non-zero**, `padGetReleasedMask & 0x10` marks the roster slot dirty and writes 20
 * into `+0x24a8` -- but only if *that* one is currently zero.
 *
 * So a press starts a window, a release inside the window fires the request, and the
 * second timer debounces repeats. Three interlocking conditions across two timers
 * that read as duplicated code until the polarity of each is traced.
 */
void playerUpdateRosterHudRequestInput_Metropolis(unsigned char *p)
{
    unsigned char gathered[8];
    const unsigned char *field = p + P_MARKER_A;
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    int i;
    int step;

    vaFastDecTimeShort_Metropolis(p + P_ROSTER_TIMER_A);
    vaFastDecTimeShort_Metropolis(p + P_ROSTER_TIMER_B);

    value = 0;
    marker = *field;
    if (marker != 0) {
        row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
        for (i = 0, step = 0; step < 40; i++, step += 5) {
            gathered[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
        }
        key = *(unsigned int *)&gathered[0]
              ^ (unsigned int)(field - (const unsigned char *)0);
        value = *(unsigned int *)&gathered[4] ^ key;
    }
    if (value != ROSTER_REQUEST_STATE) {
        return;
    }
    if (*(int *)(p + P_CARRIED_FLAG) != 0) {
        return;
    }
    if (p[P_HUD_BLOCK] != 0) {
        return;
    }
    if (*(void **)(g_rosterRequestTable
                   + *(int *)(p + P_SESSION_BLOCK) * 28) != 0) {
        return;
    }

    if (padGetPressedMask_Metropolis(*(void **)(p + P_SUBSTRUCT_B)) & 0x10) {
        *(short *)(p + P_ROSTER_TIMER_A) = ROSTER_TIMER_RESET;
    }
    if (*(short *)(p + P_ROSTER_TIMER_A) == 0) {
        return;
    }
    if ((padGetReleasedMask_Metropolis(*(void **)(p + P_SUBSTRUCT_B)) & 0x10) == 0) {
        return;
    }

    p[P_ROSTER_DIRTY] = 1;
    uiMarkPlayerRosterSlotDirty_Metropolis(p[P_ROSTER_SLOT]);
    if (*(short *)(p + P_ROSTER_TIMER_B) != 0) {
        return;
    }
    *(short *)(p + P_ROSTER_TIMER_B) = ROSTER_TIMER_RESET;
}

/* playerResolveOrRefreshCachedTargetMoby  87 instructions
 * contract : (unsigned char *p, void *a, void *b, void *c, float f0..f4) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the twelve-argument target search is forwarded, not typed
 *
 * Refreshes the cached target at `+0x24e8`, but only on frames whose parity matches
 * the player's.
 *
 * ## The parity test is a signed modulo, twice
 *
 * `g_frameCounter % 2` and `p->+0x2544 % 2`, each computed with the
 * `srl 31` / `add` / `sra 1` / `sll 1` / `subu` sequence -- the signed `%2` idiom, on
 * two values neither of which can be negative. Six instructions each where an `andi`
 * would do, which is what a `%` on a signed `int` compiles to.
 *
 * So even-indexed players refresh on even frames. Half the players search per frame,
 * spread by session slot -- the same load-shedding idea as the moby staggers, done
 * with a modulo instead of a mask.
 *
 * ## A parity mismatch returns the *cached* value without touching it
 *
 * The early exit loads `+0x24e8` and falls into the epilogue, so the function is a
 * no-op on off frames rather than clearing the cache.
 *
 * ## Three conditions decide whether the cache is even eligible
 *
 * `+0x3e0` non-NULL, its `+0x20` byte not 254 and not 253, a pVar state object that
 * exists, and that object's first float positive. Any failure skips the search and
 * leaves the cache alone. 254 and 253 are two distinct sentinels tested separately,
 * so they mean different things.
 *
 * ## Twelve arguments, five of them floats
 *
 * `mobyFindBestTargetWithinDistanceAndAngleLimits` takes `$a0`-`$a3`, `$t0`-`$t3` and
 * `$f12`-`$f16`, plus two stack words at `sp+0` and `sp+8`. The float bank being
 * assigned independently is what lets twelve arguments fit without more stack.
 */
void playerResolveOrRefreshCachedTargetMoby_Metropolis(unsigned char *p, void *a,
                                                       void *b, void *c, float f0,
                                                       float f1, float f2, float f3,
                                                       float f4)
{
    unsigned char *source;
    unsigned char *state;
    void *scratch[4];

    if (*(int *)(p + P_SESSION_BLOCK) % 2 != g_frameCounter % 2) {
        return;
    }

    source = *(unsigned char **)(p + P_TARGET_SOURCE);
    if (source == 0) {
        return;
    }
    if (source[0x20] == 254 || source[0x20] == 253) {
        return;
    }
    state = (unsigned char *)mobyGetPVarStateObject_Metropolis(source);
    if (state == 0) {
        return;
    }
    if (!(0.0f < *(const float *)state)) {
        return;
    }

    *(int *)(p + P_TARGET_CACHE) = (int)(long)
        mobyFindBestTargetWithinDistanceAndAngleLimits_Metropolis(
            b, c, f0, f1, f2, f3, f4, scratch, 0, 0, 0, (int)(long)a);
}

/* playerRefreshLocalMovementInputFromPad  82 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Converts the pad into the movement input vector, with a digital fallback when the
 * stick is barely deflected.
 *
 * ## The stick's Y is negated on the way in
 *
 * `+0x10c` of the pad block becomes `-p->+0x114`. The X is copied straight. So the
 * player's input vector uses screen-down-is-positive for X and the opposite for Y,
 * which is the kind of asymmetry that survives into every consumer.
 *
 * ## Below a quarter deflection the analogue stick is replaced by the d-pad
 *
 * `vecLength3 < 0.25` swaps in a digital vector built from four button bits:
 * `(bit13 - bit15)` for X, and for Y either `1 - bit14` or `-bit14` depending on bit
 * 12. Both go through `cvt.s.w`, so the result is exactly -1, 0 or 1 -- not a scaled
 * stick value.
 *
 * That means the two input paths produce different magnitudes for the same intent: a
 * fully-deflected stick gives length 1, and the d-pad diagonal gives length sqrt(2).
 * Reproduced; nothing downstream normalises it here.
 *
 * ## Two counters swap roles rather than being incremented
 *
 * `+0x300` and `+0x304`: whichever the pad word at `+0x1d4` selects is **zeroed**
 * while the other is incremented. So they are not two counts, they are one count and
 * one reset, alternating by input.
 *
 * ## The final yaw is stored twice, to adjacent fields
 *
 * `atan2(+0x110, +0x114)` goes to both `+0x2468` and `+0x246c`. Two fields, one
 * value, written two instructions apart -- so a consumer reading either gets the
 * same answer and the pair is not a before/after.
 */
void playerRefreshLocalMovementInputFromPad_Metropolis(unsigned char *p)
{
    unsigned char *pad;
    int mask;
    int bits;
    int x;
    int y;
    float yaw;

    playerUpdateControlAssistTimer_Metropolis(p);

    mask = padMapMaskForControlScheme_Metropolis(4, *(int *)(p + P_SESSION_BLOCK));
    pad = *(unsigned char **)(p + P_SUBSTRUCT_B);
    if ((*(int *)(pad + 0x1A0) & mask) == 0) {
        *(short *)(p + 0x0338) = 0;
    }

    pad = *(unsigned char **)(p + P_SUBSTRUCT_B);
    if (*(int *)(pad + 0x1D4) != 0) {
        *(int *)(p + 0x0300) = 0;
        *(int *)(p + 0x0304) = *(int *)(p + 0x0304) + 1;
    } else {
        *(int *)(p + 0x0304) = 0;
        *(int *)(p + 0x0300) = *(int *)(p + 0x0300) + 1;
    }

    pad = *(unsigned char **)(p + P_SUBSTRUCT_B);
    *(float *)(p + P_STICK_X) = *(const float *)(pad + 0x108);
    *(float *)(p + P_STICK_Y) = -*(const float *)(pad + 0x10C);

    *(float *)(p + 0x248C) =
        playerMeasureClampedInputVectorLength_Metropolis(
            p, (const float *)(p + P_STICK_X));

    if (vecLength3_Metropolis((const float *)(p + P_STICK_X)) < 0.25f) {
        pad = *(unsigned char **)(p + P_SUBSTRUCT_B);
        bits = *(int *)(pad + 0x1B0);

        x = ((bits >> 13) & 1) - ((bits >> 15) & 1);
        *(float *)(p + P_STICK_X) = (float)x;

        bits = *(int *)(pad + 0x1B0);
        y = (bits >> 14) & 1;
        y = (bits & 0x1000) ? (1 - y) : -y;
        *(float *)(p + P_STICK_Y) = (float)y;

        playerMeasureClampedInputVectorLength_Metropolis(
            p, (const float *)(p + P_STICK_X));
    }

    yaw = vaFastArcTan_Metropolis(*(const float *)(p + P_STICK_X),
                                  *(const float *)(p + P_STICK_Y));
    *(float *)(p + 0x2468) = yaw;
    *(float *)(p + 0x246C) = yaw;
}
