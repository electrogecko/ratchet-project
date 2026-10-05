/* shelf-compile-profile: opt_stack */
/* Subsystem: player | Shelf: playerUpdateSineMotionScalar */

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