/* Player attached-moby visibility, jump transition and weapon event pop (Task 13,
 * semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int playerResolveMovementInputQuadrant_Metropolis(unsigned char *p);
extern int playerGetMovementInputPadRingOffset_Metropolis(unsigned char *p);
extern int padMapMaskForControlScheme_Metropolis(int mask, int scheme);
extern int padRingSawTwoMasksClose_Metropolis(int maskA, int window, int a, int b,
                                              void *pad);
extern int vaPadRingBitsOn_Metropolis(int mask, int a, int b, void *pad);
extern void playerTryConsumeGuardedWeaponAmmo_Metropolis(unsigned char *p, int id,
                                                         int one);
extern void memCopy_Metropolis(void *dst, const void *src, int bytes);

extern unsigned char g_obfStoreA[];    /* 0x3b6fe0 */
extern unsigned char g_netSession[];   /* 0x1a5e50 */
#define SESSION_TIME_BASE   0x128
#define SESSION_VARIANT_BASE 0x5990

#define OBF_STRIDE 255
#define OBF_STEP   5

#define P_MARKER_A       0x19E4
#define P_ATTACHED_MOBY  0x0424
#define P_SLOT_MOBY_A    0x0450
#define P_SLOT_MOBY_B    0x0454
#define P_SLOT_WEAPON_ID 0x0478
#define P_TWEAKER_2      0x0540
#define P_TWEAKER_3      0x0544
#define P_JUMP_LOCK      0x0320
#define P_JUMP_COUNT     0x02F0
#define P_CARRIED_FLAG   0x251C
#define P_HELD_FLAG      0x2480
#define P_ATTACH_FLAG    0x1A10
#define P_ATTACH_FLAG_2  0x1A0B
#define P_SESSION_BLOCK  0x2544
#define P_SUBSTRUCT_B    0x2534
#define P_IS_LOCAL       0x1A14
#define SLOT_STRIDE      0x50
#define WEAPON_SLOTS     6

#define STATE_MAGIC_TELEPORT_LIKE 0x90
#define STATE_JUMP_READY          0x0E

/* playerClearAttachedMobyFlagBit0  112 instructions
 * contract : (unsigned char *p) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Recomputes bit 0 -- the hidden flag -- across every moby the player owns. Clears
 * first, then sets it back on for the ones that should be hidden.
 *
 * ## Clear-then-restore, not a single decision per moby
 *
 * The attached moby at `+0x424` and all six weapon slots' two mobys have bit 0
 * cleared unconditionally; only afterwards do three conditions put it back. So a moby
 * that satisfies none of the conditions ends visible, and the function is idempotent
 * in a way a per-moby if/else would not be.
 *
 * ## State 0x90 restores a class default instead
 *
 * When the decoded primary marker is 0x90, `attached->+0x98` takes
 * `attached->class->+0x10` rather than zero. Every other state leaves it at zero. So
 * 0x90 is the only state where that field is class-driven -- and it is one below
 * `PLAYER_STATE_MAGIC_TELEPORT` (0x92), which suggests a small family rather than an
 * isolated value.
 *
 * ## Three restore conditions, and two of them set bit 6 as well
 *
 * | condition | mobys affected | bits |
 * |---|---|---|
 * | carrying a flag **and** weapon id 10 | slot 0's two mobys | 0 |
 * | `+0x2480` non-zero | the two tweaker mobys | 0 and 6 |
 * | `+0x1a10` set and weapon id **not** 10, and `+0x1a0b` set | slot 0's first moby | 0 and 6 |
 *
 * Bit 6 appears only with bit 0, never alone. And the third row's weapon test is the
 * negation of the first's, so a flag-carrying player holding weapon 10 takes the
 * first path and is excluded from the third.
 *
 * ## The six-slot loop is bounded by an address
 *
 * `cursor < p + 0x1e0` stepping 0x50 -- six iterations, the same pointer-comparison
 * form `playerDetachPrimaryTweakers` uses, and here the arithmetic works out exactly.
 */
void playerClearAttachedMobyFlagBit0_Metropolis(unsigned char *p)
{
    unsigned char buf[8];
    const unsigned char *field = p + P_MARKER_A;
    unsigned char *attached = *(unsigned char **)(p + P_ATTACHED_MOBY);
    unsigned char *cursor;
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    unsigned int value = 0;
    int i;
    int step;

    *(unsigned short *)(attached + 0x34) &= (unsigned short)~1;

    marker = *field;
    if (marker != 0) {
        row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
        for (i = 0, step = 0; step < 40; i++, step += OBF_STEP) {
            buf[i] = g_obfStoreA[((row + step) & 7) * OBF_STRIDE + marker + 1];
        }
        key = *(unsigned int *)&buf[0]
              ^ (unsigned int)(field - (const unsigned char *)0);
        value = *(unsigned int *)&buf[4] ^ key;
    }
    if (value == STATE_MAGIC_TELEPORT_LIKE) {
        *(int *)(attached + 0x98) =
            *(const int *)(*(const unsigned char *const *)(attached + 0x24) + 0x10);
    } else {
        *(int *)(attached + 0x98) = 0;
    }

    for (cursor = p; cursor < p + 0x1E0; cursor += SLOT_STRIDE) {
        unsigned char *a = *(unsigned char **)(cursor + P_SLOT_MOBY_A);
        unsigned char *b = *(unsigned char **)(cursor + P_SLOT_MOBY_B);

        if (a != 0) {
            *(unsigned short *)(a + 0x34) &= (unsigned short)~1;
        }
        if (b != 0) {
            *(unsigned short *)(b + 0x34) &= (unsigned short)~1;
        }
    }

    if (*(int *)(p + P_CARRIED_FLAG) != 0
        && *(int *)(p + P_SLOT_WEAPON_ID) == 10) {
        unsigned char *a = *(unsigned char **)(p + P_SLOT_MOBY_A);
        unsigned char *b = *(unsigned char **)(p + P_SLOT_MOBY_B);

        if (a != 0) {
            *(unsigned short *)(a + 0x34) |= 1;
        }
        if (b != 0) {
            *(unsigned short *)(b + 0x34) |= 1;
        }
    }

    if (*(short *)(p + P_HELD_FLAG) != 0) {
        unsigned char *t2 = *(unsigned char **)(p + P_TWEAKER_2);
        unsigned char *t3 = *(unsigned char **)(p + P_TWEAKER_3);

        if (t2 != 0) {
            *(unsigned short *)(t2 + 0x34) |= 0x41;
        }
        if (t3 != 0) {
            *(unsigned short *)(t3 + 0x34) |= 0x41;
        }
    }

    if (p[P_ATTACH_FLAG] != 0 && *(int *)(p + P_SLOT_WEAPON_ID) != 10
        && p[P_ATTACH_FLAG_2] != 0) {
        unsigned char *a = *(unsigned char **)(p + P_SLOT_MOBY_A);

        if (a != 0) {
            *(unsigned short *)(a + 0x34) |= 0x41;
        }
    }
}

/* playerTryJumpOrSnapJumpTransition  113 instructions
 * contract : (unsigned char *p) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Decides whether a jump starts this frame, and which of two kinds it is.
 *
 * ## The state gate is an *equality* against 0x0e, and it returns 0
 *
 * A decoded primary marker of 0x0e means "already jumping" and the function bails.
 * The eleventh consumer of the obfuscated family and the fourth distinct comparison
 * value after 0x10, 0x14, 0x37, 0x90 and 0x92 -- so the field is a dense state
 * enumeration, not a small set of flags.
 *
 * ## Two jump kinds behind two different pad tests
 *
 * The **snap** jump needs the movement quadrant to be 2 or 3, the session variant
 * byte to be 2, and `padRingSawTwoMasksClose` -- a double-tap detector taking a
 * window of `quadrantOffset + 5`. It calls the vtable's `+0x34` with state 11.
 *
 * The **plain** jump needs `+0x2f0` to be at least 7 and `vaPadRingBitsOn` with mask
 * 9, and calls the same slot with state 7.
 *
 * So the two share one exit and one vtable slot, differing only in the state they
 * request and in how the input is recognised. The `+0x2f0 < 7` test guards the plain
 * jump only -- a snap jump can start at any count.
 *
 * ## The double-tap window is derived, not constant
 *
 * `playerGetMovementInputPadRingOffset` returns 12 or 0, and the window is that plus
 * 5. So a quadrant-2 input gets a 5-frame window and everything else 17 -- the
 * quadrant helper's two-valued return, which looked arbitrary in isolation, is a
 * timing parameter.
 *
 * ## A locked jump returns 1, not 0
 *
 * `+0x320` non-zero returns **1** immediately. So "already committed" and "just
 * started" report the same thing to the caller, and only the failing paths return 0.
 */
int playerTryJumpOrSnapJumpTransition_Metropolis(unsigned char *p)
{
    unsigned char buf[8];
    const unsigned char *field = p + P_MARKER_A;
    unsigned int marker;
    unsigned int row;
    unsigned int key;
    unsigned int value = 0;
    int quadrant;
    int window;
    int mask;
    int i;
    int step;
    int (*transition)(unsigned char *, int, int, int, int);

    if (*(short *)(p + P_JUMP_LOCK) != 0) {
        return 1;
    }

    marker = *field;
    if (marker != 0) {
        row = ((unsigned int)(field - (const unsigned char *)0) - marker) & 7;
        for (i = 0, step = 0; step < 40; i++, step += OBF_STEP) {
            buf[i] = g_obfStoreA[((row + step) & 7) * OBF_STRIDE + marker + 1];
        }
        key = *(unsigned int *)&buf[0]
              ^ (unsigned int)(field - (const unsigned char *)0);
        value = *(unsigned int *)&buf[4] ^ key;
    }
    if (value == STATE_JUMP_READY) {
        return 0;
    }

    quadrant = playerResolveMovementInputQuadrant_Metropolis(p);
    window = playerGetMovementInputPadRingOffset_Metropolis(p);
    mask = padMapMaskForControlScheme_Metropolis(8, *(int *)(p + P_SESSION_BLOCK));

    transition = *(int (**)(unsigned char *, int, int, int, int))(
        *(unsigned char **)(p + 0x14) + 0x34);

    if ((*(int *)(*(unsigned char **)(p + P_SUBSTRUCT_B) + 0x1A0) & mask) != 0
        && window > 0) {
        const unsigned char *variant =
            g_netSession + SESSION_VARIANT_BASE + *(int *)(p + P_SESSION_BLOCK);

        if (variant[0xA4] == 2 && (unsigned int)(quadrant - 2) >= 2u) {
            mask = padMapMaskForControlScheme_Metropolis(
                64, *(int *)(p + P_SESSION_BLOCK));
            if (padRingSawTwoMasksClose_Metropolis(
                    mask, 0x1F000, window + 5, window,
                    *(void **)(p + P_SUBSTRUCT_B)) != 0) {
                return transition(p, 11, 0, 0, 0);
            }
        }
    }

    if (*(int *)(p + P_JUMP_COUNT) < 7) {
        return 0;
    }
    mask = padMapMaskForControlScheme_Metropolis(64,
                                                 *(int *)(p + P_SESSION_BLOCK));
    if (vaPadRingBitsOn_Metropolis(mask, 9, 0,
                                   *(void **)(p + P_SUBSTRUCT_B)) == 0) {
        return 0;
    }
    transition(p, 7, 1, 0, 1);
    return 1;
}

/* playerWeaponEventQueuePopReadyEvent  113 instructions
 * contract : (unsigned char *q, int slot, int requireFlags, void *outCopy) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The consuming counterpart of `playerWeaponEventQueueHasReadyEvent`. The two share
 * their entire search and readiness logic; the differences are what make this one
 * worth reading separately.
 *
 * ## It tracks the predecessor, which the peeking version does not
 *
 * `$a3` is carried through the walk as the previous entry, so the unlink can be done
 * without a second pass. The peek version leaves that register unused.
 *
 * ## Unlinking a head and a non-head are two different stores
 *
 * `prev == NULL` writes the successor into the queue's `+0x364`; otherwise into
 * `prev->+0x20`. Both then decrement the count byte at `+0x360` and stamp the removed
 * entry's `+0x02` with 255.
 *
 * Note the 255 stamp happens **before** the local-player branch, so an entry is
 * marked consumed even on paths that then reject it -- and one of those paths returns
 * 0 after the entry has already been unlinked. A caller that retries will not see it
 * again.
 *
 * ## A local player consuming an event of kind 8 spends ammo
 *
 * `playerTryConsumeGuardedWeaponAmmo(player, entry->kind, 1)` -- so ammo is deducted
 * at *pop* time, not at fire time, and only locally. Remote players' queues drain
 * without touching ammo, which is what keeps the two sides from double-counting.
 *
 * ## The slot's weapon id must still match after the ammo call
 *
 * `player->slot[slot].+0x478 == entry->kind` or the function returns 0 -- checked
 * after the ammo has been consumed. So a weapon swapped between the event being
 * queued and popped loses the ammo anyway.
 */
int playerWeaponEventQueuePopReadyEvent_Metropolis(unsigned char *q, int slot,
                                                   int requireFlags, void *outCopy)
{
    unsigned char *entry = *(unsigned char **)(q + 0x364);
    unsigned char *prev = 0;
    unsigned char *p;
    int kind;

    slot &= 0xFF;

    while (entry != 0) {
        if (entry[0x02] == slot) {
            if (requireFlags == 0 || (entry[0x03] & 0x0C) != 0) {
                break;
            }
        }
        prev = entry;
        entry = *(unsigned char **)(entry + 0x20);
    }
    if (entry == 0) {
        return 0;
    }
    if (*(int *)(g_netSession + SESSION_TIME_BASE) < *(int *)(entry + 0x04)) {
        return 0;
    }

    p = *(unsigned char **)(q + 0x368);
    kind = *(short *)entry;

    if (p[P_IS_LOCAL] == 0) {
        if (kind == 6 || kind == 12) {
            const unsigned char *remote = *(const unsigned char *const *)(p + 0x2558);
            int stamp = entry[0x2D];
            int current = *(const int *)(remote + 0xC34);

            if (current < stamp) {
                if (stamp - current < 100) {
                    return 0;
                }
            } else if (stamp < current) {
                if (stamp - (current - 256) < 100) {
                    return 0;
                }
            }
            remote = *(const unsigned char *const *)(p + 0x2558);
            if (*(const int *)(remote + 0xC34) == stamp
                && entry[0x2C] < remote[0xC31]) {
                return 0;
            }
        }
    }

    if (prev == 0) {
        *(unsigned char **)(q + 0x364) = *(unsigned char **)(entry + 0x20);
    } else {
        *(unsigned char **)(prev + 0x20) = *(unsigned char **)(entry + 0x20);
    }
    q[0x360] = (unsigned char)(q[0x360] - 1);
    entry[0x02] = 255;

    p = *(unsigned char **)(q + 0x368);
    if (p[P_IS_LOCAL] != 0 && entry[0x03] == 8) {
        playerTryConsumeGuardedWeaponAmmo_Metropolis(p, *(short *)entry, 1);
        p = *(unsigned char **)(q + 0x368);
        if (*(int *)(p + slot * SLOT_STRIDE + P_SLOT_WEAPON_ID)
            != *(short *)entry) {
            return 0;
        }
    }

    if (outCopy != 0) {
        memCopy_Metropolis(outCopy, entry, 80);
        ((unsigned char *)outCopy)[0x02] = (unsigned char)slot;
    }
    return entry[0x03];
}
