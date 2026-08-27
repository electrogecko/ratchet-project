/* Pending weapon-selection refresh: quick-select order fixup (Task 13, semantic
 * reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char g_obfStoreB[];   /* 0x3a1200 -- stride 209, mod 418 */
extern unsigned char g_obfStoreD[];   /* 0x39fb60 -- stride 193, mod 386 */
extern unsigned int g_obfClock;       /* 0x248048 */

#define P_WEAPON_ID     0x0478
#define P_SELECT_HI     0x031E
#define P_FALLBACK_ID   0x18D0
#define P_DEATH_LATCH   0x1A13
#define P_SWITCH_LATCH  0x1A15   /* store D */
#define P_QUICK_HEAD    0x1A19   /* store D */
#define P_POSE_VARIANT  0x1A1F   /* store D */
#define P_QUICK_ORDER   0x1A32   /* eight obfuscated bytes, store B */
#define P_IS_LOCAL      0x1A14
#define P_SELECT_A      0x24A6
#define P_SELECT_B      0x24A8
#define P_SELECT_PEND   0x24AA

#define QUICK_SLOTS 8

static unsigned int decodeDiv(const unsigned char *store, int stride,
                              const unsigned char *field)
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
        buf[i] = store[((row + step) & 7) * stride + marker + 1];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    value = *(unsigned int *)&buf[4] ^ key;
    hi = value >> 16;
    return hi / (((value ^ hi) << 16) + 1);
}

static void encodeDiv(unsigned char *store, int stride, int modulus,
                      unsigned char *field, unsigned short value)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int raw;
    unsigned int row;
    int i;
    int step;

    if (*field == 0) {
        *field = ++store[0];
    } else {
        unsigned char old = *field;
        *field = store[1];
        store[1] = old;
    }
    marker = *field;
    raw = ((unsigned int)value << 16) | ((unsigned int)value & 0xFFFF);
    key = *(unsigned int *)&store[((address * g_obfClock) % modulus) * 4];
    *(unsigned int *)&buf[0] = address ^ key;
    *(unsigned int *)&buf[4] = raw ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        store[((row + step) & 7) * stride + marker + 1] = buf[i];
    }
}

/* Zero is encoded by storing the *bare key* -- no halfword duplication, no `xori`. */
static void encodeZeroD(unsigned char *field)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int i;
    int step;

    if (*field == 0) {
        *field = ++g_obfStoreD[0];
    } else {
        unsigned char old = *field;
        *field = g_obfStoreD[1];
        g_obfStoreD[1] = old;
    }
    marker = *field;
    key = *(unsigned int *)&g_obfStoreD[((address * g_obfClock) % 386) * 4];
    *(unsigned int *)&buf[0] = address ^ key;
    *(unsigned int *)&buf[4] = key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        g_obfStoreD[((row + step) & 7) * 193 + marker + 1] = buf[i];
    }
}

#define decB(f)     decodeDiv(g_obfStoreB, 209, (f))
#define decD(f)     decodeDiv(g_obfStoreD, 193, (f))
#define encB(f, v)  encodeDiv(g_obfStoreB, 209, 418, (f), (v))
#define encD(f, v)  encodeDiv(g_obfStoreD, 193, 386, (f), (v))

/* playerApplyPendingWeaponSelectionRefresh  1097 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the branch nesting in the middle third is reconstructed structurally --
 *            every decode and encode is placed, but the source's `if`/`else` shape is
 *            inferred from the branch targets
 *
 * Consumes the pending-selection flag and repairs the quick-select order to match the
 * equipped weapon.
 *
 * ## SIXTEEN DECODES AND ELEVEN ENCODES -- ~1050 OF 1097 INSTRUCTIONS
 *
 * The function's actual content is: clear a flag and three fields, compare two encoded
 * values, shift a seven-element list down by one, and write three or four entries. All of
 * it through the obfuscation.
 *
 * Together with `playerUpdateWalkInputAndAnimation` (batch 51) this is the second
 * function whose *entire* body is obfuscation machinery around a list operation.
 *
 * ## Zero is encoded by storing the bare key
 *
 * `+0x1a1f = 0` writes `buf[4..7] = K` with no halfword duplication and no `xori` --
 * exactly the shape `playerCreateRemoteForSession` uses to seed the state marker. So the
 * divide-layer fields have **two** encode forms: duplicated-halfword for a value, bare
 * key for zero. Both decode correctly (the divide collapses to `0 / 1`), but only the
 * duplicated form carries the tamper check.
 *
 * That is worth stating: a zero in a divide-layer field is *not* protected.
 *
 * ## Weapon 10 takes a two-line path and returns
 *
 * `+0x1a19 = +0x18d0`, then if the head now equals `+0x1a1f`, clear `+0x1a1f`. Four full
 * gathers and two scatters for what is one compare and one store.
 *
 * ## The list shift is seven iterations of decode-then-encode
 *
 * `order[i] = order[i+1]` for `i` in 0..6, each element costing 24 gathered bytes and 24
 * scattered ones. The loop bound is `slti $3, 7` on the *incremented* index, so element 7
 * is left holding its old value rather than being cleared.
 *
 * ## The head is written from two different slots on two paths
 *
 * `+0x1a19 = decode(order[0])` on one branch and `= decode(order[1])` on another, with
 * `+0x1a15` taking `decode(order[1])` on a third. Three sources for two destinations, and
 * the paths are selected by `+0x1a14` (local) and `+0x1a13`.
 *
 * ## Weapon 11 has its own precondition
 *
 * The middle block runs only when `order[1]` decodes to zero, the weapon is 11, and
 * `order[0]` decodes non-zero -- an "exactly one entry left" test spelled as two decodes
 * with an integer compare between them.
 */
void playerApplyPendingWeaponSelectionRefresh_Metropolis(unsigned char *p)
{
    int i;

    if (p[P_SELECT_PEND] == 0) {
        return;
    }
    p[P_SELECT_PEND] = 0;
    *(short *)(p + P_SELECT_A) = 0;
    *(short *)(p + P_SELECT_B) = 0;
    *(short *)(p + P_SELECT_HI) = 0;

    if (*(int *)(p + P_WEAPON_ID) == 10) {
        if (p[P_IS_LOCAL] == 0) {
            return;
        }
        encD(p + P_QUICK_HEAD, (unsigned short)*(int *)(p + P_FALLBACK_ID));
        if (decD(p + P_QUICK_HEAD) == decD(p + P_POSE_VARIANT)) {
            encodeZeroD(p + P_POSE_VARIANT);
        }
        return;
    }

    if ((unsigned char)decB(p + P_QUICK_ORDER + 1) == 0) {
        if (*(int *)(p + P_WEAPON_ID) != 11) {
            return;
        }
        if ((unsigned char)decB(p + P_QUICK_ORDER) == 0) {
            return;
        }
    }

    if (p[P_IS_LOCAL] != 0) {
        if (p[P_DEATH_LATCH] != 0) {
            if ((unsigned char)decB(p + P_QUICK_ORDER + 1) != 0) {
                encD(p + P_SWITCH_LATCH,
                     (unsigned short)decB(p + P_QUICK_ORDER + 1));
                goto shift;
            }
        }

        if (*(int *)(p + P_WEAPON_ID) == 11) {
            encD(p + P_QUICK_HEAD, (unsigned short)decB(p + P_QUICK_ORDER));
            return;
        }
        encD(p + P_QUICK_HEAD, (unsigned short)decB(p + P_QUICK_ORDER + 1));
    }

shift:
    if ((unsigned short)decB(p + P_QUICK_ORDER) != 0) {
        return;
    }
    if ((unsigned char)decB(p + P_QUICK_ORDER) == 9) {
        return;
    }

    for (i = 0; i < 7; i++) {
        encB(p + P_QUICK_ORDER + i,
             (unsigned char)decB(p + P_QUICK_ORDER + i + 1));
    }

    {
        unsigned char slot1 = (unsigned char)decB(p + P_QUICK_ORDER + 1);
        unsigned char slot2;

        encB(p + P_QUICK_ORDER, slot1);

        slot2 = (unsigned char)decB(p + P_QUICK_ORDER + 2);
        if (slot2 != 0) {
            encB(p + P_QUICK_ORDER + 1,
                 (unsigned char)decB(p + P_QUICK_ORDER + 2));
            encB(p + P_QUICK_ORDER + 2, slot1);
            return;
        }
        encB(p + P_QUICK_ORDER + 1, slot1);
    }
}
