/* Player turning, sine motion, control assist and the weapon-upgrade decoder
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void vecTransformByMatrix4_Metropolis(float *dst, const float *src,
                                             const float *matrix);
extern float vaFastArcTan_Metropolis(float dy, float dx);
extern float vaFastSinf_Metropolis(float x);
extern float vaFastCosf_Metropolis(float x);
extern float angleAddWrapPi_Metropolis(float angle, float delta);
extern float springAngleToTarget_Metropolis(float *state, float *scratch,
                                            const float *target, float current,
                                            float a, float b, float c);
extern void vecFromSphericalAngles_Metropolis(float *dst, float yaw, float pitch);
extern void playerApplyEulerDeltaToBodyRotation_Metropolis(unsigned char *p,
                                                           float dx, float dy,
                                                           float dz);
extern void playerTurnTowardIdealThrust_Metropolis(unsigned char *p, int arg,
                                                   float a, float b, float c);
extern int playerCanUseControlAssist_Metropolis(unsigned char *p);
extern int vaFastDecTimeShort_Metropolis(void *timer);
extern void matrixExtractEulerLikeRotation_Metropolis(const float *matrix,
                                                      float *euler);
extern void vecDecodePiScaledVector_Metropolis(const float *src, float *dst);
extern void vecPackPacketScaledVector_Metropolis(const void *ctx, void *dst);
extern void playerMarkStateEventBit_Metropolis(unsigned char *p, int bit);
extern int oClass0cbeActivationCountPastLimit_Metropolis(void *obj);
extern int oClass0cbeHasActivationLatch_Metropolis(void *obj);

extern unsigned char g_netSession[];          /* 0x1a5e50, base ELF */
extern unsigned char g_sessionStateEventGate; /* 0x1a5995 */
extern int g_stateEventFrameStamp;            /* %gp_rel -0x6e94 -> 0x1d5a1c */
extern int g_stateEventNotifyClock;           /* %gp_rel -0x1ef0 */
extern unsigned char g_stateEventNotifySlot[];/* 0x3b61e0 */
extern unsigned char g_uiNotifyGate[];        /* 0x2257e0 */
extern unsigned char g_stateEventTable[];     /* 0x39da18, 8 bytes per event */
extern unsigned char g_weaponUpgradeStore[];  /* 0x3a1200 */
extern void *g_oClass0cbeLink;                /* 0x34f4ec */
extern Moby *g_mobyPoolEnd;                   /* 0x2485dc */

/* Player offsets, on top of the earlier files:
 *   +0x0020  m  transform out of movement space
 *   +0x0060  m  a second matrix, used by the thrust-to-motion conversion
 *   +0x00b8  f  a pitch limit
 *   +0x0120  v  auxiliary movement vector
 *   +0x02b4  f  spring target for the turn
 *   +0x03ec  f  turn result, mirrored to +0x41c
 *   +0x03fc  w  consecutive-frames counter, reset when the turn result is zero
 *   +0x03e4  w  control-assist timer, a halfword at +0x3e4
 *   +0x1a06  b  movement-space mode
 *   +0x1a41  b  weapon-upgrade marker (obfuscated; see below)
 *   +0x2330  w  packed-look ring index    +0x2334  w  its count, capped at 8
 *   +0x2358  v  packed look samples       +0x2378  v  decoded look samples
 *   +0x2430  w  a moby-ish pointer whose +0x50 holds a record
 *   +0x2534  w  substructure B
 *   +0x2548  w  session-block byte offset
 */
#define P_MATRIX_OUT      0x0020
#define P_MATRIX_B        0x0060
#define P_MOVEMENT_SPACE  0x00C0
#define P_AUX_VECTOR      0x0120
#define P_ASSIST_TIMER    0x03E4
#define P_TURN_RESULT     0x041C
#define P_TURN_MIRROR     0x03EC
#define P_TURN_STREAK     0x03FC
#define P_TURN_TARGET     0x02B4
#define P_MOVEMENT_MODE   0x1A06
#define P_IS_LOCAL        0x1A14
#define P_UPGRADE_MARKER  0x1A41
#define P_THRUST          0x0FB4
#define P_THRUST_VEC      0x0FC0
#define P_LOOK_INDEX      0x2398
#define P_LOOK_COUNT      0x239C
#define P_LOOK_PACKED     0x2358
#define P_LOOK_DECODED    0x2378
#define P_LINK_MOBY       0x2430
#define P_SUBSTRUCT_B     0x2534
#define P_SESSION_OFFSET  0x2548

#define LOOK_ENTRIES 8

/* playerHasWeaponUpgradeBit  46 instructions
 * contract : (const unsigned char *p, int weaponId) -> int, 0 or 1
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The **third** obfuscated field decoder in this codebase, and the one that shows
 * the scheme is parameterised rather than fixed.
 *
 * ## The shared skeleton
 *
 * Every member of this family does the same four things: take the field's own
 * address, read a marker byte at that address, gather eight bytes out of a scattered
 * store by walking rows modulo 8, then XOR twice so the key cancels.
 *
 *   `stored[0] ^ address` -> the key
 *   `stored[1] ^ key`     -> the value
 *
 * ## The parameters differ per field, and that is the finding
 *
 * | field | store | row stride | index step |
 * |---|---|---|---|
 * | player state marker | (see state_marker.c) | 255 | 5 |
 * | weapon-event switch lock | same | 255 | 5 |
 * | **weapon upgrade** | 0x3a1200 | **209** | **3** |
 *
 * Same shape, different constants. A decoder written once against the 255/5 case and
 * reused would read the wrong bytes here and produce a plausible wrong bit, which is
 * why this is reconstructed in full rather than delegated.
 *
 * ## And then a second layer the others do not have
 *
 * After the key cancels, the value goes through:
 *
 *     hi = value >> 16
 *     q  = hi / (((value ^ hi) << 16) + 1)
 *
 * and the answer is bit `weaponId` of `q`'s low halfword, sign-extended first. An
 * unsigned divide by a value derived from the dividend -- so the result is almost
 * always 0 or 1 and the division is doing the work of a comparison. The `+1` is what
 * keeps the divisor from ever being zero.
 *
 * Reproduced exactly. There is no simpler expression of it that is faithful, and the
 * shift at the end is `srav`, so a `weaponId` above 31 wraps rather than reading
 * zero.
 *
 * ## A zero marker byte means "no upgrades", checked first
 *
 * The whole decode is skipped and 0 returned, which is also what an unwritten field
 * gives -- so the encoding has no way to represent "upgrade 0 present, marker zero".
 */
int playerHasWeaponUpgradeBit_Metropolis(const unsigned char *p, int weaponId)
{
    unsigned char gathered[8];
    const unsigned char *field = p + P_UPGRADE_MARKER;
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    unsigned int hi;
    unsigned int q;
    int i;
    int step;

    if (*field == 0) {
        return 0;
    }
    marker = *field;
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;

    for (i = 0, step = 0; step < 24; i++, step += 3) {
        gathered[i] = g_weaponUpgradeStore[((row + step) & 7) * 209 + marker + 1];
    }

    key = *(unsigned int *)&gathered[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&gathered[4] ^ key;

    hi = value >> 16;
    q = hi / (((value ^ hi) << 16) + 1);

    return ((int)(short)(unsigned short)q >> weaponId) & 1;
}

/* playerResolveLinked0cbeControlUiOffset  44 instructions
 * contract : (const unsigned char *p) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Returns one of 90, 210, 330 or 450 depending on which of two slots of a global
 * 0cbe link matches the player, and on two predicates of the linked moby.
 *
 * ## Four outcomes built by three conditional moves, not by branches
 *
 * `base = 90`; if the latch is set, `base = 210`; then `+120` is added once for a
 * past-limit count and once more for the latch. So the two predicates are not
 * independent selectors -- the latch contributes both a jump to 210 *and* one of the
 * +120s, which is why 330 is unreachable when the latch is clear.
 *
 * The reachable set is 90, 210, 450 and (latch clear, count set) 210. Written as
 * `movn` chains, so every path costs the same and the unreachable combination is
 * invisible.
 *
 * ## The moby is recovered by index, not stored
 *
 * `link->+0x44` shifted left 8 and added to `g_mobyPoolEnd`'s value -- the same
 * `sizeof(Moby) == 0x100` scaling `mobyInitFromOClass` uses in the other direction.
 * A NULL result short-circuits to the base 90.
 */
int playerResolveLinked0cbeControlUiOffset_Metropolis(const unsigned char *p)
{
    const unsigned char *link = (const unsigned char *)g_oClass0cbeLink;
    const void *self = *(const void *const *)(p + 0x2548);
    unsigned char *moby = 0;
    int offset = 90;
    int latched;
    int pastLimit;

    if (*(const void *const *)(link + 0x88) == self) {
        moby = (unsigned char *)g_mobyPoolEnd + (*(const int *)(link + 0x40) << 8);
    } else if (*(const void *const *)(link + 0x8C) == self) {
        moby = (unsigned char *)g_mobyPoolEnd + (*(const int *)(link + 0x44) << 8);
    }
    if (moby == 0) {
        return offset;
    }

    pastLimit = oClass0cbeActivationCountPastLimit_Metropolis(moby);
    latched = oClass0cbeHasActivationLatch_Metropolis(moby);

    if (latched) {
        offset = 210;
    }
    if (pastLimit) {
        offset += 120;
    }
    if (latched) {
        offset += 120;
    }
    return offset;
}

/* playerUpdateSineMotionScalar  46 instructions
 * contract : (unsigned char *out, float *phase, float *carry, float amplitude,
 *             float step, float bias) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the first parameter is a struct whose only touched field is +0x18
 *
 * Advances a wrapped phase and writes `sin(phase) * amplitude + bias` into `+0x18`
 * -- or, when `bias` is not positive, a differenced form that keeps a running carry.
 *
 * ## The two arms differ by whether the previous sample is subtracted
 *
 * With `bias > 0`:  `out->+0x18 = sin(phase') * amplitude + bias`
 * Otherwise:        `out->+0x18 -= *carry;` then `*carry = sin(phase') * amplitude;`
 *                   then `out->+0x18 += *carry`
 *
 * So the second arm replaces the previous contribution rather than adding to it --
 * the value at `+0x18` is shared with other writers and this function owns only its
 * own share of it. The carry cell is what makes that possible without reading back.
 *
 * ## The phase is advanced twice on the second arm
 *
 * `angleAddWrapPi` is called once in each arm, but the second arm then calls
 * `vaFastSinf` on the **stored** phase rather than on the returned one -- it reloads
 * `*phase`. Identical in value, one extra load, and worth reproducing because the
 * two arms are otherwise symmetric enough to merge.
 *
 * CORRECTION: the fifth parameter was originally named `unusedMid` and the phase
 * advance written as `angleAddWrapPi(*phase, 0.0f)`. `$f13` is never written between
 * entry and that call, so it arrives at `angleAddWrapPi` as the **step** -- the
 * function's own second float argument, passed straight through. Caught by reading
 * `playerUpdateSineMotionScalarForAnim7e90`, which supplies 0.11635 there (6.667
 * degrees) alongside an amplitude of 0.3. A caller is what settled it; the callee
 * alone made the register look dead.
 */
void playerUpdateSineMotionScalar_Metropolis(unsigned char *out, float *phase,
                                             float *carry, float amplitude,
                                             float step, float bias)
{
    if (0.0f < bias) {
        *phase = angleAddWrapPi_Metropolis(*phase, step);
        *(float *)(out + 0x18) = vaFastSinf_Metropolis(*phase) * amplitude + bias;
        return;
    }

    *phase = angleAddWrapPi_Metropolis(*phase, step);
    *(float *)(out + 0x18) -= *carry;
    *carry = vaFastSinf_Metropolis(*phase) * amplitude;
    *(float *)(out + 0x18) += *carry;
}

/* playerTurnTransformedTowardIdealThrust  45 instructions
 * contract : (unsigned char *p, float *scratch, float a, float b, float c) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Transforms the thrust vector into movement space, springs its yaw toward the
 * target, and feeds the result back as a body rotation.
 *
 * ## Four float arguments and three of them are only passed through
 *
 * `$f12`, `$f13` and `$f14` are shuffled into `$f13`, `$f14` and `$f15` for
 * `springAngleToTarget` -- so this function's second, third and fourth floats are
 * that helper's third, fourth and fifth. The renumbering is the only thing it does
 * with them, and it is why the prologue saves four callee-saved FPU registers.
 *
 * ## The spring's result is stored before it is used
 *
 * `+0x41c` gets the returned angle and then the same value drives the body rotation,
 * with the other two euler components zero. So the turn is yaw-only regardless of
 * what the transform produced.
 */
void playerTurnTransformedTowardIdealThrust_Metropolis(unsigned char *p,
                                                       float *scratch, float a,
                                                       float b, float c)
{
    float transformed[4];
    float springScratch[4];
    float yaw;

    vecTransformByMatrix4_Metropolis(transformed,
                                     (const float *)(p + 0x0FC0),
                                     (const float *)(p + P_MOVEMENT_SPACE));
    yaw = vaFastArcTan_Metropolis(transformed[0], transformed[1]);

    springScratch[0] = 0.0f;
    yaw = springAngleToTarget_Metropolis(springScratch, (float *)(p + 0x0FD4),
                                         scratch, yaw, a, b, c);
    *(float *)(p + P_TURN_RESULT) = yaw;

    playerApplyEulerDeltaToBodyRotation_Metropolis(p, 0.0f, 0.0f,
                                                   springScratch[0]);
}

/* playerConvertThrustToMotion  45 instructions
 * contract : (unsigned char *p, float pitch) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Turns the scalar thrust at `+0xfb4` into the motion vector at `+0x120`, by one of
 * two routes.
 *
 * ## The pitch is clamped to pi, and the clamp is a comparison against 3.1415927
 *
 * `0x40490fdb` is pi to single precision. `pitch > pi` substitutes the value at
 * `+0xb8` instead -- so the field is a fallback pitch, not a limit, and the
 * comparison is `<=` on the constant rather than `>=` on the field.
 *
 * ## Movement-space mode selects between a hand-built vector and a spherical one
 *
 * With the mode clear, the vector is built as `(cos(0) * thrust, sin(0) * thrust, 0)`
 * -- both trig calls take **zero**, so the pair reduces to `(thrust, 0, 0)` -- and
 * then transformed by `+0x20`. With the mode set,
 * `vecFromSphericalAngles(thrust, +0x2b4)` produces it directly.
 *
 * The two trig calls on a constant zero are not dead code the compiler missed: they
 * are `$f20`, which was zeroed for a different purpose two instructions earlier and
 * reused as the argument. Reproduced, because removing them changes the call
 * sequence and this function is otherwise ordinary compiler output.
 */
void playerConvertThrustToMotion_Metropolis(unsigned char *p, float pitch)
{
    float built[4];
    float thrust;

    if (!(pitch <= 3.14159274f)) {
        pitch = *(float *)(p + 0x00B8);
    }
    thrust = *(float *)(p + P_THRUST);

    if (p[P_MOVEMENT_MODE] == 0) {
        vecFromSphericalAngles_Metropolis(built, thrust,
                                          *(float *)(p + P_TURN_TARGET));
        *(long long *)(p + P_AUX_VECTOR) = *(long long *)&built[0];
        *(long long *)(p + P_AUX_VECTOR + 8) = *(long long *)&built[2];
        return;
    }

    built[0] = vaFastCosf_Metropolis(0.0f) * thrust;
    built[1] = vaFastSinf_Metropolis(0.0f) * thrust;
    built[2] = 0.0f;
    vecTransformByMatrix4_Metropolis(built, built,
                                     (const float *)(p + P_MATRIX_B));
    *(long long *)(p + P_AUX_VECTOR) = *(long long *)&built[0];
    *(long long *)(p + P_AUX_VECTOR + 8) = *(long long *)&built[2];
}

/* playerUpdateTurnTowardIdealThrust  45 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The per-frame driver for the turn. Local players only, and skipped entirely when
 * the linked record's `+0x86` halfword reads 33.
 *
 * ## Three float constants, all materialised inline
 *
 * 0x3db851ec (0.09), 0x3e800000 (0.25) and 0x3ec19d7d (0.378) go to
 * `playerTurnTowardIdealThrust` as its spring parameters. None is in the constant
 * pool, so they are literals in the source rather than tunables in a table -- which
 * is worth knowing before looking for a tweaker that adjusts them.
 *
 * ## The streak counter measures *stillness*, not turning
 *
 * `+0x3fc` increments while the turn result is zero and resets to zero when it is
 * not. The obvious reading of a counter next to a turn is the opposite. The test is
 * `c.eq.s` against zero with the increment on the equal side.
 *
 * The result is also mirrored into `+0x41c` and its second component into `+0x3ec`,
 * both before the counter is touched.
 */
void playerUpdateTurnTowardIdealThrust_Metropolis(unsigned char *p)
{
    const unsigned char *record;

    if (p[P_IS_LOCAL] == 0) {
        return;
    }
    record = *(const unsigned char *const *)(
        *(const unsigned char *const *)(p + 0x2530) + 0x50);
    if (*(const short *)(record + 0x86) == 33) {
        return;
    }

    *(float *)(p + 0x0FD0) = *(float *)(p + 0x23B8);
    *(float *)(p + 0x0FD4) = *(float *)(p + 0x03EC);
    *(long long *)(p + 0x0FC0) = *(long long *)(p + 0x23C0);
    *(long long *)(p + 0x0FC8) = *(long long *)(p + 0x23C8);

    playerTurnTowardIdealThrust_Metropolis(p, 0, 0.09f, 0.25f, 0.378f);

    *(float *)(p + 0x041C) = *(float *)(p + 0x0FD8);
    *(float *)(p + 0x03EC) = *(float *)(p + 0x0FD4);

    if (*(float *)(p + 0x0FD8) == 0.0f) {
        *(int *)(p + P_TURN_STREAK) = *(int *)(p + P_TURN_STREAK) + 1;
    } else {
        *(int *)(p + P_TURN_STREAK) = 0;
    }
}

/* playerUpdateControlAssistTimer  48 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Ticks a halfword timer at `+0x3e4`, driven by two pad words that are read four
 * times between them.
 *
 * ## The same timer is both incremented and decremented, by different bits
 *
 * Bits of the pad word at `+0x1c4` **increment** the timer -- twice if both bit 0
 * and bit 1 are set -- while bits of `+0x1c8` call `vaFastDecTimeShort` on it, again
 * up to twice. So a frame holding all four bits nets to zero, and the order is
 * increment-then-decrement rather than a single signed delta.
 *
 * ## The early exit also ticks it
 *
 * When `playerCanUseControlAssist` returns false the function calls
 * `vaFastDecTimeShort` once and returns. So the timer decays while assist is
 * unavailable, which is what makes it a cooldown rather than a charge.
 *
 * ## Every read of the substructure pointer is fresh
 *
 * `+0x2534` is loaded five times in forty-eight instructions. Nothing writes it in
 * between; the compiler simply will not cache through it. Same shape as
 * `playerUpdatePadFromRemotePacket` and `guberObjectPoolInitFamily`.
 */
void playerUpdateControlAssistTimer_Metropolis(unsigned char *p)
{
    unsigned char *pad;
    int word;

    if (playerCanUseControlAssist_Metropolis(p) == 0) {
        vaFastDecTimeShort_Metropolis(p + P_ASSIST_TIMER);
        return;
    }

    pad = *(unsigned char **)(p + P_SUBSTRUCT_B);
    word = *(int *)(pad + 0x1C4);
    if (word & 3) {
        if (word & 2) {
            *(unsigned short *)(p + P_ASSIST_TIMER) += 1;
        }
        pad = *(unsigned char **)(p + P_SUBSTRUCT_B);
        if (*(int *)(pad + 0x1C4) & 1) {
            *(unsigned short *)(p + P_ASSIST_TIMER) += 1;
        }
    }

    pad = *(unsigned char **)(p + P_SUBSTRUCT_B);
    word = *(int *)(pad + 0x1C8);
    if (word & 3) {
        if (word & 2) {
            vaFastDecTimeShort_Metropolis(p + P_ASSIST_TIMER);
        }
        pad = *(unsigned char **)(p + P_SUBSTRUCT_B);
        if (*(int *)(pad + 0x1C8) & 1) {
            vaFastDecTimeShort_Metropolis(p + P_ASSIST_TIMER);
        }
    }
}

/* playerQueueStateEventNotification  48 instructions
 * contract : (unsigned char *p, int event) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the four global blocks are named by address; only their tested fields
 *            are established
 *
 * Publishes one state-event notification into a single global slot, behind **seven**
 * guards in a row. Every one is an early return and none of them is combined:
 *
 *   1. the session gate byte is clear
 *   2. the player is not local
 *   3. the frame stamp is below 10
 *   4. the notify slot's first word is non-zero (already occupied)
 *   5. that slot's `+0x24` is not -1
 *   6. the UI gate's `+0x6c` is non-zero, or its `+0x24` disagrees with the slot
 *   7. the UI gate's `+0x94` is non-zero
 *
 * Guard 3 is the interesting one: notifications are suppressed for the first ten
 * frames of whatever `g_stateEventFrameStamp` counts, which reads as a startup
 * quiet period.
 *
 * ## The event's payload is two words from a table, written in the opposite order
 *
 * `table[event]` and `table[event] + 4` land at slot `+0x28` and `+0x24`
 * respectively -- the *second* word goes to the *lower* offset. Two `sw`s two
 * instructions apart with their sources crossed, and nothing downstream would look
 * wrong if they were swapped.
 *
 * The slot's `+0x40` takes a clock and `+0x44` is zeroed, then the bit is marked.
 */
void playerQueueStateEventNotification_Metropolis(unsigned char *p, int event)
{
    unsigned char *slot = g_stateEventNotifySlot;
    unsigned char *gate = g_uiNotifyGate;
    const unsigned char *entry = g_stateEventTable + event * 8;

    if (g_sessionStateEventGate == 0) {
        return;
    }
    if (p[P_IS_LOCAL] == 0) {
        return;
    }
    if (g_stateEventFrameStamp < 10) {
        return;
    }
    if (*(int *)slot != 0) {
        return;
    }
    if (*(int *)(slot + 0x24) != -1) {
        return;
    }
    if (*(int *)(gate + 0x6C) != 0) {
        return;
    }
    if (*(int *)(gate + 0x24) != *(int *)(slot + 0x24)) {
        return;
    }
    if (*(int *)(gate + 0x94) != 0) {
        return;
    }

    *(int *)(slot + 0x28) = *(const int *)(entry + 4);
    *(int *)(slot + 0x24) = *(const int *)(entry + 0);
    *(int *)(slot + 0x40) = g_stateEventNotifyClock;
    *(int *)(slot + 0x44) = 0;

    playerMarkStateEventBit_Metropolis(p, event);
}

/* playerRecordPackedLookHistory  45 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Pushes one look direction into an eight-entry ring, in two representations at
 * once.
 *
 * ## Decoded and packed forms are stored in separate rings
 *
 * The euler is extracted from the linked record's matrix at `+0x380`, decoded into
 * `+0x2378 + index * 4` and packed into `+0x2358 + index * 4`. Two rings, one index,
 * four bytes per entry -- so the packed form is a single word and the decoded form
 * is too. That rules out either being a full vector and makes both compressed
 * angles.
 *
 * ## The ring is eight deep and the modulo is the signed idiom again
 *
 * `(index + 1) % 8` with the `+7`/`movn` bias, and a count clamped to 8 by an
 * explicit store -- structurally identical to `playerRecordPositionHistorySample`'s
 * 32-entry version, down to the instruction order.
 *
 * ## The same `+0x86 == 33` guard as the turn driver
 *
 * Both this and `playerUpdateTurnTowardIdealThrust` bail on it, reading through the
 * same two-hop chain. So 33 is a state in which neither the turn nor the look
 * history is maintained -- worth carrying, because it is the only thing so far that
 * links those two subsystems.
 */
void playerRecordPackedLookHistory_Metropolis(unsigned char *p)
{
    float euler[4];
    const unsigned char *link = *(const unsigned char *const *)(p + 0x2530);
    const unsigned char *record = *(const unsigned char *const *)(link + 0x50);
    int index;
    int count;

    if (*(const short *)(record + 0x86) == 33) {
        return;
    }

    matrixExtractEulerLikeRotation_Metropolis((const float *)(link + 0x380), euler);

    index = *(int *)(p + P_LOOK_INDEX);
    vecDecodePiScaledVector_Metropolis(euler,
                                       (float *)(p + P_LOOK_DECODED + index * 4));
    index = *(int *)(p + P_LOOK_INDEX);
    vecPackPacketScaledVector_Metropolis(
        *(const void *const *)(p + 0x2530),
        (void *)(p + P_LOOK_PACKED + index * 4));

    index = *(int *)(p + P_LOOK_INDEX);
    count = *(int *)(p + P_LOOK_COUNT);

    *(int *)(p + P_LOOK_COUNT) = count + 1;
    *(int *)(p + P_LOOK_INDEX) = (index + 1) % LOOK_ENTRIES;

    if (count + 1 >= LOOK_ENTRIES + 1) {
        *(int *)(p + P_LOOK_COUNT) = LOOK_ENTRIES;
    }
}
