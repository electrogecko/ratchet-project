/* Player attached-moby visibility restore and the flip-jump input path (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int playerCanUseControlAssist_Metropolis(unsigned char *p);
extern int playerGetEquippedWeaponSlot_Metropolis(const unsigned char *p);
extern int playerResolveMovementInputQuadrant_Metropolis(unsigned char *p);
extern int playerGetMovementInputPadRingOffset_Metropolis(unsigned char *p);
extern int padMapMaskForControlScheme_Metropolis(int mask, int scheme);
extern int vaPadRingBitsOn_Metropolis(int mask, int a, int b, void *pad);
extern int padRingSawTwoMasksClose_Metropolis(int mask, int window, int a, int b,
                                              void *pad);

extern unsigned char g_obfStoreA[];    /* 0x3b6fe0 */
extern unsigned char g_netSession[];   /* 0x1a5e50 */
extern unsigned char g_matchRoster[];  /* 0x259180 */
extern int g_matchMode;                /* 0x2412a8 */
extern int g_attachRestoreGate;        /* %gp_rel -0x6e98 */

#define P_ATTACHED_MOBY  0x0424
#define P_SLOT_MOBY_A    0x0450
#define P_SLOT_MOBY_B    0x0454
#define P_SLOT_WEAPON_ID 0x0478
#define P_ASSIST_TIMER   0x03E4
#define P_QUADRANT_MODE  0x03E7
#define P_MARKER_A       0x19E4
#define P_THRUST_MUL     0x2468
#define P_FP_MODE        0x1310
#define P_SESSION_BLOCK  0x2544
#define P_SUBSTRUCT_B    0x2534
#define SLOT_STRIDE      0x50
#define WEAPON_SLOTS     6

#define STATE_ATTACH_1D 0x1D
#define STATE_ATTACH_01 0x01
#define STATE_STRAFE    0x10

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

/* playerSetAttachedMobyFlagBit0  157 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the roster block at 0x259180 is named from this use alone
 *
 * The counterpart to `playerClearAttachedMobyFlagBit0`, and structurally its mirror:
 * that one clears bit 0 everywhere then restores it on three conditions; this one
 * **sets** it on the attached moby unconditionally and then decides how far the
 * setting spreads.
 *
 * ## Two states abort before anything spreads
 *
 * The decoded primary marker of 0x1d or 0x01 returns after the attached moby's bit
 * is already set. So those two states leave exactly one moby hidden and the weapon
 * slots untouched -- the early exits are *after* the first store, not before it.
 *
 * ## Control assist gates a field clear that has nothing to do with visibility
 *
 * `playerCanUseControlAssist` returning zero clears the attached moby's `+0x98`.
 * A non-zero return skips it and goes straight to the slot loop. So one predicate
 * drives two unrelated jobs, and the clear is the only write to `+0x98` in either
 * direction.
 *
 * ## The slot loop can stop early on a match-mode scan
 *
 * For each of six slots: when the match mode is 2 and the roster's `+0x44` count is
 * positive, the roster's pointer array at `+0x1a0` is scanned for an entry whose
 * `+0xaa` oClass is **zero**, and a hit **ends the whole loop**. Otherwise both of
 * the slot's mobys get bit 0 set.
 *
 * That scan runs per slot with the same result each time, so it is six identical
 * searches whose only effect is to stop at the first one. Reproduced; hoisting it
 * would be equivalent and would hide that the loop counter advances differently on
 * the two paths.
 *
 * ## The tail clears two bits, not one, and only for weapon 10
 *
 * `+0x34 &= ~0x41` on slot 0's first moby -- bits 0 and 6 together, the same pair
 * `playerClearAttachedMobyFlagBit0` sets together. Gated on weapon id 10, a non-NULL
 * moby, a zero gp flag and a non-zero `+0x20` byte. Four conditions to clear two
 * bits.
 */
void playerSetAttachedMobyFlagBit0_Metropolis(unsigned char *p)
{
    unsigned char *attached = *(unsigned char **)(p + P_ATTACHED_MOBY);
    unsigned char *moby;
    int slot;

    *(unsigned short *)(attached + 0x34) |= 1;

    if (decodeA5(p + P_MARKER_A) == STATE_ATTACH_1D) {
        return;
    }
    if (decodeA5(p + P_MARKER_A) == STATE_ATTACH_01) {
        return;
    }
    if (playerCanUseControlAssist_Metropolis(p) != 0) {
        return;
    }
    *(int *)(*(unsigned char **)(p + P_ATTACHED_MOBY) + 0x98) = 0;

    for (slot = 0; slot < WEAPON_SLOTS; slot++) {
        unsigned char *s;

        if (slot != 0 && playerCanUseControlAssist_Metropolis(p) == 2) {
            break;
        }
        if (g_matchMode == 2 && *(const short *)(g_matchRoster + 0x44) > 0) {
            int count = *(const short *)(g_matchRoster + 0x44);
            int found = 0;
            int i;

            for (i = 0; i < count; i++) {
                const unsigned char *entry =
                    *(const unsigned char *const *)(g_matchRoster + 0x1A0 + i * 4);

                if (*(const short *)(entry + 0xAA) == 0) {
                    found = 1;
                }
            }
            if (found) {
                break;
            }
        }

        s = p + slot * SLOT_STRIDE;
        if (*(unsigned char **)(s + P_SLOT_MOBY_A) != 0) {
            *(unsigned short *)(*(unsigned char **)(s + P_SLOT_MOBY_A) + 0x34) |= 1;
        }
        if (*(unsigned char **)(s + P_SLOT_MOBY_B) != 0) {
            *(unsigned short *)(*(unsigned char **)(s + P_SLOT_MOBY_B) + 0x34) |= 1;
        }
    }

    if (*(int *)(p + P_SLOT_WEAPON_ID) != 10) {
        return;
    }
    moby = *(unsigned char **)(p + P_SLOT_MOBY_A);
    if (moby == 0 || g_attachRestoreGate != 0 || moby[0x20] == 0) {
        return;
    }
    *(unsigned short *)(moby + 0x34) &= (unsigned short)~0x41;
}

/* playerTryHandleFlipJumpOrJumpInput  153 instructions
 * contract : (unsigned char *p, int window, int suppressPlain) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The richer sibling of `playerTryJumpOrSnapJumpTransition`: same two jump kinds,
 * more ways in, and it returns 1 only when a transition actually starts.
 *
 * ## Three routes to state 11 and one to state 7
 *
 * | route | conditions |
 * |---|---|
 * | A | pad ring bits 64 on, then a double-tap of mask 64 inside `quadrant + window` |
 * | B | the assist timer is zero, mode 1, ring bits 40 not on, weapon not 10, state 0x10, thrust > 0.9, quadrant not 2 and not 3, variant byte 2 |
 * | C | falls out of B when the variant byte is **not** 2 |
 * | plain | `suppressPlain` zero -> state 7 |
 *
 * Routes B and C both reach the same vtable call with state 11; they differ only in
 * whether the variant check passed, and C skips the quadrant-3 rejection. So the
 * variant byte does not decide *whether* to flip-jump, only which further test
 * applies.
 *
 * ## The first pad test writes a scratch word the rest ignores
 *
 * `vaPadRingBitsOn(mask, window, &scratch, pad)` is given a stack address as its
 * third argument and nothing reads it. So the call is made for its return value
 * alone and the buffer exists because the callee's signature demands one.
 *
 * ## The double-tap window is quadrant-derived again
 *
 * `playerGetMovementInputPadRingOffset` (12 or 0) plus the caller's `window`, exactly
 * as in the snap jump. Two functions now derive their timing from that helper's
 * two-valued return, which is what confirms it is a timing parameter rather than an
 * index.
 *
 * ## `suppressPlain` blocks only the plain jump
 *
 * Non-zero returns 0 without touching state, but only after all three flip routes
 * have failed. So a caller can allow flip-jumps while forbidding ordinary ones, which
 * is presumably why the argument exists.
 */
int playerTryHandleFlipJumpOrJumpInput_Metropolis(unsigned char *p, int window,
                                                  int suppressPlain)
{
    int scratch;
    int mask;
    int quadrant;
    int offset;
    int (*transition)(unsigned char *, int, int, int, int);

    mask = padMapMaskForControlScheme_Metropolis(64,
                                                 *(int *)(p + P_SESSION_BLOCK));
    if (vaPadRingBitsOn_Metropolis(mask, window, (int)(long)&scratch,
                                   *(void **)(p + P_SUBSTRUCT_B)) == 0) {
        return 0;
    }

    transition = *(int (**)(unsigned char *, int, int, int, int))(
        *(unsigned char **)(p + 0x14) + 0x34);

    offset = playerGetMovementInputPadRingOffset_Metropolis(p);
    mask = padMapMaskForControlScheme_Metropolis(8, *(int *)(p + P_SESSION_BLOCK));

    if ((*(int *)(*(unsigned char **)(p + P_SUBSTRUCT_B) + 0x1A0) & mask) != 0
        && offset > 0) {
        const unsigned char *variant =
            g_netSession + 0x5990 + *(int *)(p + P_SESSION_BLOCK);

        if (variant[0xA4] != 2 || p[P_QUADRANT_MODE] != 3) {
            mask = padMapMaskForControlScheme_Metropolis(
                64, *(int *)(p + P_SESSION_BLOCK));
            if (padRingSawTwoMasksClose_Metropolis(
                    mask, 0x1F000, window + offset, offset,
                    *(void **)(p + P_SUBSTRUCT_B)) != 0) {
                return transition(p, 11, 0, 0, 0);
            }
        }
    }

    if (*(short *)(p + P_ASSIST_TIMER) == 0
        && *(int *)(p + P_FP_MODE) == 1
        && vaPadRingBitsOn_Metropolis(40, 2, 0,
                                      *(void **)(p + P_SUBSTRUCT_B)) != 0
        && playerGetEquippedWeaponSlot_Metropolis(p) != 10
        && decodeA5(p + P_MARKER_A) == STATE_STRAFE
        && 0.9f < *(float *)(p + P_THRUST_MUL)) {
        quadrant = playerResolveMovementInputQuadrant_Metropolis(p);
        if (quadrant != 2) {
            const unsigned char *variant =
                g_netSession + 0x5990 + *(int *)(p + P_SESSION_BLOCK);

            if (variant[0xA4] != 2 || quadrant != 3) {
                return transition(p, 11, 0, 0, 0);
            }
        }
    }

    if (suppressPlain != 0) {
        return 0;
    }
    transition(p, 7, 1, 0, 1);
    return 1;
}
