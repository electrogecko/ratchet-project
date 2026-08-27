/* Player weapon reward event and pending-switch resolution (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *guberMobyQueueDynamicCreateEvent_Metropolis(int oClass, void **out,
                                                         unsigned char *p);
extern void guberEventWriteBytes_Metropolis(void *event, const void *src,
                                            int bytes);
extern void playerResolvePendingWeaponSwitch_Metropolis(unsigned char *p);

extern unsigned char g_obfStoreA[];    /* 0x3b6fe0 */
extern unsigned char g_obfStoreB[];    /* 0x3a1200 */
extern unsigned char g_matchConfig[];  /* 0x2417c0 -- reached as 0x24 + 6080 */

#define P_POSITION       0x00A0
#define P_REWARD_AIM     0x0250
#define P_SWITCH_TIMER   0x030C
#define P_MARKER_A       0x19E4
#define P_SWITCH_PENDING 0x1A07
#define P_LAYER_MARKER   0x1A17
#define P_REWARD_MASK    0x1A40   /* obfuscated, store B */
#define P_UPGRADE_MARKER 0x1A41   /* obfuscated, store B -- also read bitwise */
#define P_THRUST_MUL     0x2468

#define REWARD_OCLASS 6908

#define STATE_SWITCH_2 0x02
#define STATE_SWITCH_3 0x03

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

static unsigned int decodeA3Div(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    unsigned int hi;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        buf[i] = g_obfStoreA[((row + step) & 7) * 255 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

static unsigned int decodeB3Div(const unsigned char *field)
{
    unsigned char buf[8];
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    unsigned int value;
    unsigned int hi;
    int i;
    int step;

    if (marker == 0) {
        return 0;
    }
    row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        buf[i] = g_obfStoreB[((row + step) & 7) * 209 + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

/* playerQueueWeaponRewardCreateEvent  174 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Queues a guber create event for a weapon reward pickup, carrying two vectors and
 * two masks.
 *
 * ## The upgrade field is read whole here and bitwise elsewhere
 *
 * `+0x1a41` is the same obfuscated field `playerHasWeaponUpgradeBit` decodes and then
 * indexes with `>> weaponId & 1`. This function takes the **entire halfword** and
 * ships it in the packet. So one field serves as a per-weapon bitmask to one consumer
 * and as an opaque token to another -- and a reconstruction that modelled it as a
 * boolean per weapon would have nowhere to put the wire value.
 *
 * ## Two masks are combined by two different maskings of one decode
 *
 * `+0x1a40` decodes, is truncated to 16 bits, then `& 0x33ff` -- and only if that is
 * **zero** does the second field get read. A non-zero result skips straight to the
 * event with the value already in hand. And when the match config's `+0x19c` byte is
 * zero, the mask is instead `& ~2`.
 *
 * So the same decoded value is filtered three ways depending on two unrelated
 * conditions, and the three filters are not nested.
 *
 * ## The packet is three writes of 12, 12 and 2 bytes
 *
 * Position from `+0xa0` and aim from `+0x250`, three floats each, then the mask as a
 * halfword -- and then, if `+0x1a41`'s marker is non-zero, a **fourth** two-byte
 * write replacing the halfword with the upgrade field's decode. So the last write can
 * overwrite the third's meaning, and both use the same stack slot.
 *
 * That is the shape to preserve: the third write is not conditional and the fourth is
 * not an else.
 *
 * ## The two vectors are copied component-wise, not as quadwords
 *
 * Six `lwc1`/`swc1` pairs where two `lq`/`sq` would do -- because the two sources are
 * 0x1b0 apart and the destination slots are adjacent, so no quadword move lines up.
 */
void playerQueueWeaponRewardCreateEvent_Metropolis(unsigned char *p)
{
    float payload[8];
    unsigned short mask;
    void *event;
    void *created;

    mask = (unsigned short)decodeB3Div(p + P_REWARD_MASK);

    if (*(const signed char *)(g_matchConfig + 0x19C) == 0) {
        mask &= (unsigned short)~2;
    } else {
        mask &= 0x33FF;
    }

    if (mask == 0) {
        if ((unsigned short)decodeB3Div(p + P_UPGRADE_MARKER) == 0) {
            return;
        }
    }

    created = 0;
    event = guberMobyQueueDynamicCreateEvent_Metropolis(REWARD_OCLASS, &created, p);

    payload[0] = *(float *)(p + P_POSITION);
    payload[1] = *(float *)(p + P_POSITION + 4);
    payload[2] = *(float *)(p + P_POSITION + 8);
    payload[4] = *(float *)(p + P_REWARD_AIM);
    payload[5] = *(float *)(p + P_REWARD_AIM + 4);
    payload[6] = *(float *)(p + P_REWARD_AIM + 8);

    guberEventWriteBytes_Metropolis(created, &payload[0], 12);
    guberEventWriteBytes_Metropolis(created, &payload[4], 12);

    *(unsigned short *)&payload[7] = mask;
    guberEventWriteBytes_Metropolis(created, &payload[7], 2);

    if (p[P_UPGRADE_MARKER] != 0) {
        *(unsigned short *)&payload[7] =
            (unsigned short)decodeB3Div(p + P_UPGRADE_MARKER);
        guberEventWriteBytes_Metropolis(created, &payload[7], 2);
    }
    (void)event;
}

/* playerTryResolvePendingWeaponSwitchState  176 instructions
 * contract : (unsigned char *p) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Decides whether a pending weapon switch can complete this frame, and if so
 * transitions to state 34.
 *
 * ## Three decodes of one field with three different outcomes
 *
 * `+0x19e4` against 2 -> take the shortcut; against 3 -> take the shortcut; and a
 * third decode tested against **zero** -> continue. So states 2 and 3 skip the
 * remaining gates entirely and land on the same shared test, while any non-zero state
 * other than 2 or 3 returns 0.
 *
 * The shortcut is not an early return: it jumps *into* the middle of the function, to
 * the `+0x1a07` test. Two of the three decodes therefore change which gates run rather
 * than whether the function proceeds.
 *
 * ## The thrust multiplier gate is a floor of 0.7
 *
 * `+0x2468 < 0.7` returns 0. Combined with `+0x30c < 6`, the switch needs both a
 * short-enough timer and enough speed -- so a stationary player cannot resolve a
 * pending switch at all.
 *
 * ## The last gate is a *different* obfuscated field
 *
 * `+0x1a17` with the 255/3/divide parameters, low byte, must be zero. That is the
 * weapon-layer flags field `playerGetWeaponEffectAnimLayerFlags` reads -- so the same
 * byte gates both the layer flags and the switch resolution, which is what keeps a
 * switch from completing while its effect layer is mid-transition.
 *
 * ## The tail sets `+0x754` to 2, not 1
 *
 * Every other writer of that field in this cluster stores 1. Two is this function's
 * alone, and it is written **before** the vtable transition to state 34 -- so the
 * callee sees the 2.
 */
int playerTryResolvePendingWeaponSwitchState_Metropolis(unsigned char *p)
{
    unsigned int state;
    int (*transition)(unsigned char *, int, int, int, int);

    state = decodeA5(p + P_MARKER_A);
    if (state != STATE_SWITCH_2) {
        state = decodeA5(p + P_MARKER_A);
        if (state != STATE_SWITCH_3) {
            if (decodeA5(p + P_MARKER_A) != 0) {
                return 0;
            }
        }
    }

    if (p[P_SWITCH_PENDING] == 0) {
        return 0;
    }
    if (*(int *)(p + P_SWITCH_TIMER) >= 6) {
        return 0;
    }
    if (*(float *)(p + P_THRUST_MUL) < 0.7f) {
        return 0;
    }
    if ((unsigned char)decodeA3Div(p + P_LAYER_MARKER) != 0) {
        return 0;
    }

    playerResolvePendingWeaponSwitch_Metropolis(p);
    *(int *)(p + 0x0754) = 2;

    transition = *(int (**)(unsigned char *, int, int, int, int))(
        *(unsigned char **)(p + 0x14) + 0x34);
    transition(p, 34, 1, 0, 1);
    return 1;
}
