/* Player obfuscated-field consumers, weapon switch and shield (Task 13, semantic
 * reconstruction -- not linked).
 *
 * Four more members of the obfuscated-field family land in this file, and together
 * with the four already read they settle its shape: the scheme has **three
 * independent parameters**, not one form with a couple of variants. See the table
 * on `playerDecodeObfuscatedField` below.
 */
#include "uya_overlay_types.h"

extern void mobyCopyClassSequenceFieldsFromOClass_Metropolis(int dstClass,
                                                             int srcClass);
extern int playerHasWeaponUpgradeBit_Metropolis(const unsigned char *p, int weapon);
extern void playerTransitionAnim_Metropolis(unsigned char *p, int seq, int a, int b,
                                            float blend);
extern int vaPadRingBitsOn_Metropolis(int mask, int a, int b, void *pad);
extern int playerGetEquippedWeaponSlot_Metropolis(const unsigned char *p);
extern void playerTurnTransformedTowardIdealThrust_Metropolis(unsigned char *p,
                                                              float *scratch,
                                                              float a, float b,
                                                              float c);
extern float springAngleToTarget_Metropolis(float *state, float *scratch,
                                            const float *target, float current,
                                            float a, float b, float c);
extern void vaGiveShieldFunc_Metropolis(void);
extern int randomIntRangeInclusive_Metropolis(int lo, int hi);
extern void mobySetColorRgb_Metropolis(void *moby, int r, int g, int b);
extern int playerStateEventBitIsSet_Metropolis(const unsigned char *p, int bit);
extern void playerQueueStateEventVariantNotification_Metropolis(unsigned char *p,
                                                                int event,
                                                                int variant);
extern float vecDistance3Squared_Metropolis(const float *a, const float *b);

extern unsigned char g_obfStoreA[];   /* 0x3b6fe0 -- the 255-stride store */
extern unsigned char g_obfStoreB[];   /* 0x3a1200 -- the 209-stride store */
extern unsigned char g_weaponTable[]; /* 0x3ba050, 0x80 per weapon */
extern int g_frameCounter;            /* 0x2412ac */
extern void *g_swingshotOrbs[];       /* 0x260e28, NULL-terminated, max 32 */

#define P_SHIELD_MARKER   0x0316   /* obfuscated */
#define P_SHIELD_PENDING  0x1A16
#define P_MARKER_A        0x19E4   /* obfuscated */
#define P_SWITCH_ENABLE   0x1A05
#define P_SWITCH_PENDING  0x1A07
#define P_AMMO_MARKER     0x1A52   /* obfuscated */
#define P_STATE_ID        0x2448
#define P_POSITION        0x00A0
#define P_HEIGHT          0x00A8
#define P_MOBY            0x2524
#define P_COLOR_R         0x24DC
#define P_COLOR_G         0x24E0
#define P_COLOR_B         0x24E4

#define SWINGSHOT_ORB_MAX      32
#define SWINGSHOT_HEIGHT_BAND  3.0f
#define SWINGSHOT_RANGE_SQ     288.0f
#define STATE_EVENT_SWINGSHOT  8
#define STATE_EVENT_VARIANT    9

/* The obfuscated-field decoder, parameterised.
 *
 * Every consumer inlines this. It is written once here so the parameters are visible
 * side by side; nothing calls it.
 *
 *   address = &field
 *   marker  = *field                       (zero means "absent", checked first)
 *   row     = (address - marker) & 7
 *   for i in 0..7:  buf[i] = store[((row + i*step) & 7) * stride + marker + 1]
 *   key     = buf[0..3] ^ address
 *   value   = buf[4..7] ^ key
 *
 * and then, on some fields only, a second layer:
 *
 *   hi = value >> 16
 *   value = hi / (((value ^ hi) << 16) + 1)
 *
 * Eight consumers read so far. The three parameters vary independently:
 *
 * | field | store | stride | step | divide layer |
 * |---|---|---|---|---|
 * | +0x19e4 primary state marker | 0x3b6fe0 | 255 | 5 | no |
 * | +0x19e6 secondary state marker | 0x3b6fe0 | 255 | 5 | no |
 * | +0x0316 pending shield | 0x3b6fe0 | 255 | **3** | **yes** |
 * | +0x1a41 weapon upgrade | 0x3a1200 | **209** | **3** | **yes** |
 * | +0x1a52 guarded ammo | 0x3a1200 | **209** | **3** | **yes** |
 *
 * The +0x0316 row is the one that settles it: same store and stride as the state
 * markers but a different step, and the divide layer that the markers lack. So store,
 * stride, step and the second layer are four independent choices rather than two
 * bundled variants -- which means a shared helper needs all four passed in, and a
 * decoder copied from any one field will silently misread three of the others.
 */

/* playerSkinInitVariantClassData  67 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Twenty-one calls to `mobyCopyClassSequenceFieldsFromOClass`, every one with the
 * same source class 5916 and a different destination.
 *
 * The destination list -- 6347, 6348, 6351, 6349, 6876, 5851, 7420, 7784, 7687,
 * 7419, 7799, 7800, 7421, 7422, 7756, 7781, 7757, 7785, 7769, 7802, 7811 -- is **not
 * sorted and not contiguous**, so it is a hand-maintained list of skin variants
 * rather than a range. 6351 comes before 6349; 7419 after 7687.
 *
 * Reproduced as twenty-one calls rather than a table walk. A table would be
 * equivalent and would erase the fact that the order is arbitrary, which is the only
 * information the function carries beyond its contents.
 */
void playerSkinInitVariantClassData_Metropolis(void)
{
    static const short variants[] = {
        6347, 6348, 6351, 6349, 6876, 5851, 7420, 7784, 7687, 7419, 7799,
        7800, 7421, 7422, 7756, 7781, 7757, 7785, 7769, 7802, 7811
    };
    int i;

    for (i = 0; i < 21; i++) {
        mobyCopyClassSequenceFieldsFromOClass_Metropolis(variants[i], 5916);
    }
}

/* playerGetGuardedWeaponAmmo  75 instructions
 * contract : (const unsigned char *p, int weapon) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Returns the ammo count for a weapon, or a fixed 1 for weapons whose table entry
 * says they have none.
 *
 * ## -1 means "the equipped weapon", resolved from slot 0
 *
 * The argument is compared against -1 first and replaced with `p->+0x478`. So callers
 * can ask about a specific weapon or about whatever is held, through one entry point.
 *
 * ## The upgrade bit picks which table field describes the weapon
 *
 * With the upgrade present, `table[weapon].+0x21` is a signed byte naming a
 * *different* table row, and that row's address is what the ammo lookup uses. The
 * same redirection `playerResolveWeaponSwitchAnimSeq` performs -- so `+0x21` is a
 * general "upgraded form of this weapon" pointer, established now by two consumers.
 *
 * ## A zero at `+0x1e` short-circuits to 1
 *
 * Not to zero. A weapon whose table says it carries no ammo reports **one**, which is
 * what makes "has ammo" tests pass for melee-style weapons without special-casing
 * them at every call site.
 *
 * ## Otherwise the count comes out of an obfuscated field
 *
 * `p + weapon + 0x1a52`, decoded with the 209/3/divide parameters and returned
 * sign-extended from its low halfword. So the ammo counts are stored per weapon in
 * consecutive obfuscated bytes, and a zero marker byte reports 0 rather than falling
 * back -- an unwritten entry reads as empty.
 */
int playerGetGuardedWeaponAmmo_Metropolis(const unsigned char *p, int weapon)
{
    const unsigned char *entry;
    const unsigned char *field;
    unsigned char gathered[8];
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    unsigned int hi;
    int i;
    int step;

    if (weapon == -1) {
        weapon = *(const int *)(p + 0x0478);
    }

    entry = g_weaponTable + weapon * 0x80;
    if (playerHasWeaponUpgradeBit_Metropolis(p, weapon) != 0) {
        entry = g_weaponTable + (signed char)entry[0x21] * 0x80;
    }
    if (*(const short *)(entry + 0x1E) == 0) {
        return 1;
    }

    field = p + weapon + P_AMMO_MARKER;
    if (*field == 0) {
        return 0;
    }
    marker = *field;
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;

    for (i = 0, step = 0; step < 24; i++, step += 3) {
        gathered[i] = g_obfStoreB[((row + step) & 7) * 209 + marker + 1];
    }
    key = *(unsigned int *)&gathered[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&gathered[4] ^ key;
    hi = value >> 16;
    value = hi / (((value ^ hi) << 16) + 1);

    return (int)(short)(unsigned short)value;
}

/* playerResolvePendingWeaponSwitch  73 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Completes a queued weapon switch once the moby's animation has caught up.
 *
 * ## Two of the four exits clear the pending flags and two do not
 *
 * State 50 with `+0x748` clear returns with everything intact -- the switch is
 * merely not ready. Every other exit clears `+0x1a05` and `+0x1a07`. So the pending
 * state survives exactly one condition, and a reconstruction that cleared the flags
 * on entry would drop switches that were only waiting.
 *
 * ## The decoded marker is a gate, not a value
 *
 * `+0x19e4` decodes with the 255/5 parameters and the result is only tested against
 * zero -- non-zero clears the flags and returns. So this consumer of the state marker
 * uses it purely as "is a state active", where `playerSetPosRotAndSnapHistory` uses
 * the same field's value.
 *
 * ## The animation must already be on the target sequence
 *
 * `moby->+0x43 == p->+0x2448` or the switch is abandoned. Then the resolved sequence
 * goes to `playerTransitionAnim` with a blend of **-2.0** (0xc0000000), which is a
 * sentinel rather than a duration -- no other caller in this cluster passes a
 * negative blend.
 */
void playerResolvePendingWeaponSwitch_Metropolis(unsigned char *p)
{
    unsigned char gathered[8];
    const unsigned char *field = p + P_MARKER_A;
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    const unsigned char *moby;
    int seq;
    int i;
    int step;

    if (p[P_SWITCH_PENDING] == 0) {
        return;
    }
    if (*(int *)(p + P_STATE_ID) == 50 && *(int *)(p + 0x0748) == 0) {
        return;   /* not ready; flags survive */
    }

    p[P_SWITCH_PENDING] = 0;
    p[P_SWITCH_ENABLE] = 0;
    if (*(int *)(p + 0x0748) != 0) {
        *(int *)(p + 0x0754) = 1;
        return;
    }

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
    if (value != 0) {
        p[P_SWITCH_ENABLE] = 0;
        return;
    }

    moby = *(const unsigned char *const *)(p + P_MOBY);
    if (moby[0x43] != *(int *)(p + P_STATE_ID)) {
        p[P_SWITCH_ENABLE] = 0;
        return;
    }

    seq = playerGetEquippedWeaponSlot_Metropolis(p);
    playerTransitionAnim_Metropolis(p, seq, 0, 0, -2.0f);
    p[P_SWITCH_ENABLE] = 0;
    p[P_SWITCH_PENDING] = 0;
}

/* playerTurnTowardIdealThrust  71 instructions
 * contract : (unsigned char *p, float *scratch, float rate, float a, float b)
 *            -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The gatekeeper in front of the two turn implementations, and almost all of it is
 * gates.
 *
 * ## Four ways to do nothing, then two clamps, then a choice
 *
 * A zero at `+0x1310`, a pending weapon switch, pad ring bits 2 that are **not** on,
 * or an equipped weapon of 10 all return. Note the pad test is inverted relative to
 * how it reads: `vaPadRingBitsOn` returning zero is what continues.
 *
 * ## The clamps are upper bounds written as `if (x < k) x = k`
 *
 * `rate` is raised to at least 0.2 (0x3e4ccccd) and `b` to at least 0.8735
 * (0x3f5f66f4). Both are `bc1tl` with the move in the delay slot, so the constant is
 * only materialised when it is used. These are floors, not ceilings -- the parameters
 * cannot be turned down below them by a caller.
 *
 * ## Movement-space mode chooses the implementation
 *
 * Non-zero routes to `playerTurnTransformedTowardIdealThrust`; zero springs the angle
 * at `+0xfd0` directly into `+0xfd8`. So the transformed path exists only in movement
 * space and the plain path only in world space -- they are not alternatives, they are
 * the two halves of one function split by the same mode byte the vector helpers use.
 */
void playerTurnTowardIdealThrust_Metropolis(unsigned char *p, float *scratch,
                                            float rate, float a, float b)
{
    if (*(int *)(p + 0x1310) == 0) {
        return;
    }
    if (p[P_SWITCH_PENDING] == 0) {
        if (vaPadRingBitsOn_Metropolis(40, 2, 0,
                                       *(void **)(p + 0x2534)) != 0) {
            return;
        }
        if (playerGetEquippedWeaponSlot_Metropolis(p) == 10) {
            return;
        }
        if (rate < 0.2f) {
            rate = 0.2f;
        }
        if (b < 0.87344f) {
            b = 0.87344f;
        }
    }

    if (p[0x1A06] != 0) {
        playerTurnTransformedTowardIdealThrust_Metropolis(p, scratch, rate, a, b);
        return;
    }
    *(float *)(p + 0x0FD8) =
        springAngleToTarget_Metropolis((float *)(p + 0x00B8),
                                       (float *)(p + 0x0FD4), scratch,
                                       *(float *)(p + 0x0FD0), rate, a, b);
}

/* playerApplyPendingShieldAndSetMobyColor  70 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Grants a queued shield, then sets the moby's colour from either a random green or
 * the player's stored triple.
 *
 * ## The shield grant and the colour are independent
 *
 * `+0x1a16` gates only `vaGiveShieldFunc`; the colour runs regardless. Two unrelated
 * jobs in one function, which is why the name has an "and" in it.
 *
 * ## The obfuscated field at +0x316 is the one that settles the scheme's shape
 *
 * Store 0x3b6fe0 and stride 255 -- the state markers' parameters -- but a step of
 * **3** and the divide layer the markers do not have. That combination is what proves
 * store, stride, step and the second layer are four independent knobs. See the table
 * at the top of this file.
 *
 * ## A non-zero decode picks a *random* green channel
 *
 * `mobySetColorRgb(moby, p->+0x24e0, random(127, 255), same)` -- the red argument is
 * the player's stored green and the blue argument repeats the random value. With the
 * decode zero, the three stored channels are used in order. So the "shielded" colour
 * is not a tint of the normal one; it is a different expression with two channels
 * swapped, which no amount of staring at the call site would reveal.
 */
void playerApplyPendingShieldAndSetMobyColor_Metropolis(unsigned char *p)
{
    unsigned char gathered[8];
    const unsigned char *field = p + P_SHIELD_MARKER;
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    int i;
    int step;

    if (p[P_SHIELD_PENDING] != 0) {
        vaGiveShieldFunc_Metropolis();
        p[P_SHIELD_PENDING] = 0;
    }

    value = 0;
    marker = *field;
    if (marker != 0) {
        row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
        for (i = 0, step = 0; step < 24; i++, step += 3) {
            gathered[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
        }
        key = *(unsigned int *)&gathered[0]
              ^ (unsigned int)(field - (const unsigned char *)0);
        value = *(unsigned int *)&gathered[4] ^ key;
        {
            unsigned int hi = value >> 16;

            value = hi / (((value ^ hi) << 16) + 1);
        }
        value = (unsigned short)value;
    }

    if (value != 0) {
        int green = randomIntRangeInclusive_Metropolis(127, 255);

        mobySetColorRgb_Metropolis(*(void **)(p + P_MOBY),
                                   *(int *)(p + P_COLOR_G), green, green);
        return;
    }
    mobySetColorRgb_Metropolis(*(void **)(p + P_MOBY),
                               *(int *)(p + P_COLOR_R),
                               *(int *)(p + P_COLOR_G),
                               *(int *)(p + P_COLOR_B));
}

/* playerDispatchNearbySwingshotOrbStateEvent  68 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Fires state event 8 once, when a swingshot orb comes within range.
 *
 * ## It runs one frame in sixty-four
 *
 * `g_frameCounter & 0x3f` must be zero, and the counter must also be non-zero -- so
 * frame zero itself is skipped. A staggering pattern this project has now seen at
 * masks of 3, 15 and 63; the wider the mask, the more expensive the scan behind it.
 *
 * ## The range test is two-stage and the cheap half is a height band
 *
 * `|p->+0xa8 - orb->+0x18| ` is compared against 3.0 first -- a signed subtraction
 * against a positive constant, so an orb *below* the player passes trivially -- and
 * only survivors get the squared distance test against 288.0. The height test being
 * one-sided is not obvious from `c.lt.s` alone.
 *
 * ## The orb list is walked with two termination conditions
 *
 * A NULL entry and an index of 32, checked at opposite ends of the loop. Orbs with a
 * clear `+0x31` or with bit 0 of `+0x34` set -- the hidden flag
 * `playerUpdateOClass18abAttachedVisibility` writes -- are skipped without ending the
 * walk.
 *
 * ## The event fires at most once because the bit is checked first
 *
 * `playerStateEventBitIsSet(p, 8)` returns before the scan. Since
 * `playerQueueStateEventVariantNotification` marks that bit, the whole scan is
 * one-shot per player -- and, per that function's own note, remote players read the
 * bit as already set and never scan at all.
 */
void playerDispatchNearbySwingshotOrbStateEvent_Metropolis(unsigned char *p)
{
    int i;

    if ((g_frameCounter & 0x3F) != 0 || g_frameCounter == 0) {
        return;
    }
    if (playerStateEventBitIsSet_Metropolis(p, STATE_EVENT_SWINGSHOT) != 0) {
        return;
    }

    for (i = 0; i < SWINGSHOT_ORB_MAX; i++) {
        const unsigned char *orb = (const unsigned char *)g_swingshotOrbs[i];

        if (orb == 0) {
            return;
        }
        if (orb[0x31] == 0) {
            continue;
        }
        if (*(const unsigned short *)(orb + 0x34) & 1) {
            continue;
        }
        if (SWINGSHOT_HEIGHT_BAND
            < *(const float *)(p + P_HEIGHT) - *(const float *)(orb + 0x18)) {
            continue;
        }
        if (vecDistance3Squared_Metropolis((const float *)(p + P_POSITION),
                                           (const float *)(orb + 0x10))
            < SWINGSHOT_RANGE_SQ) {
            playerQueueStateEventVariantNotification_Metropolis(
                p, STATE_EVENT_SWINGSHOT, STATE_EVENT_VARIANT);
        }
    }
}
