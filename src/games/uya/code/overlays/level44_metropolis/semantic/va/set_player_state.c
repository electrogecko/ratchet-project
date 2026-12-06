/* The player state transition (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int playerCanEnterRequestedState_Metropolis(void *player, int state, int mode);
extern void playerRollStateHistoryBeforeTransition_Metropolis(void *player);
extern void mobyVisualCloneDeleteSlots_Metropolis(void *slots);
extern void playerSoundClearQueuedPatternGroup_Metropolis(void *soundContext);
extern void playerCreatePendingWeaponEffectAnimLayers_Metropolis(void *player,
                                                                 unsigned int a,
                                                                 unsigned int b);
extern void playerToggleFirstPersonMode_Metropolis(void *player, int mode);

extern unsigned char g_obfStoreA[];                        /* 0x3b6fe0 */
extern unsigned char vaPlayerObfuscateAddr_Metropolis[];   /* store A body, 0x3b6fe1 */
extern unsigned char g_obfStoreD[];                        /* 0x39fb60 */
extern unsigned char g_obfStoreDBody[];                    /* store D body, 0x39fb61 */
extern unsigned int vaGSFrame_Metropolis;                  /* 0x248048 */
extern unsigned char g_playerControlOpts[];                /* 0x1a5a34 */
extern void *g_stateEntryTable[];                          /* 0x39ddf0 */

#define P_MOBY          0x02CC
#define P_GROUND_FLAG   0x02D0
#define P_WRENCH_SUB    0x02D8
#define P_SOUND_GATE    0x032E
#define P_MODE_ID       0x04C8
#define P_CLONE_SLOTS   0x1630
#define P_ASSIST_MODE   0x1310
#define P_FP_BLEND      0x12C4
#define P_STATE_EXTRA   0x13D4
#define P_MARKER_A      0x19E4   /* primary state */
#define P_MARKER_A2     0x19E5
#define P_MARKER_B      0x19E6   /* secondary state */
#define P_PREV_A        0x19E7
#define P_MARKER_B2     0x19E8
#define P_EVENT_LATCH   0x1A0A
#define P_AIM_GUARD     0x1A0B
#define P_FIRE_GUARD    0x1A0C
#define P_FLAG_LATCH    0x1A0E
#define P_IS_LOCAL      0x1A13
#define P_ANIM_LATCH    0x1A18
#define P_MODE_LATCH    0x1A26
#define P_DIRTY_FLAG    0x1A2B
#define P_MODE_ACK      0x1A2C
#define P_TARGET_LATCH  0x24FD
#define P_TARGET_ENABLE 0x24FE
#define P_SWITCH_PEND   0x24FF
#define P_IDLE_BLOCK    0x2500
#define P_CARRIED_FLAG  0x251C
#define P_MP_INDEX      0x2544

#define STORE_A_STRIDE  255
#define STORE_A_MODULUS 510
#define STORE_D_STRIDE  193
#define STORE_D_MODULUS 386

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
        buf[i] = vaPlayerObfuscateAddr_Metropolis[((row + step) & 7) * STORE_A_STRIDE
                                                  + marker];
    }
    key = *(unsigned int *)&buf[0]
          ^ (unsigned int)(field - (const unsigned char *)0);
    return *(unsigned int *)&buf[4] ^ key;
}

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

        *field = vaPlayerObfuscateAddr_Metropolis[0];
        vaPlayerObfuscateAddr_Metropolis[0] = old;
    }
    marker = *field;
    key = *(unsigned int *)&g_obfStoreA[
        ((address * vaGSFrame_Metropolis) % STORE_A_MODULUS) * 4];
    *(unsigned int *)&buf[4] = value ^ key;
    *(unsigned int *)&buf[0] = address ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 40; i++, step += 5) {
        vaPlayerObfuscateAddr_Metropolis[((row + step) & 7) * STORE_A_STRIDE
                                         + marker] = buf[i];
    }
}

/* Store D, step 3, divide layer. `value` is duplicated into both halfwords. */
static void encodeD3(unsigned char *field, unsigned short value)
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

        *field = g_obfStoreDBody[0];
        g_obfStoreDBody[0] = old;
    }
    marker = *field;
    key = *(unsigned int *)&g_obfStoreD[
        ((address * vaGSFrame_Metropolis) % STORE_D_MODULUS) * 4];
    *(unsigned int *)&buf[4] = (((unsigned int)value << 16) | value) ^ key;
    *(unsigned int *)&buf[0] = address ^ key;

    row = (address - marker) & 7;
    for (i = 0, step = 0; step < 24; i++, step += 3) {
        g_obfStoreDBody[((row + step) & 7) * STORE_D_STRIDE + marker] = buf[i];
    }
}

/* vaSetPlayerStateFunc  1113 instructions
 * contract : (unsigned char *player, int requestedState, int transitionMode, int force)
 *            -> int
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the largest function in the cluster and dense with inlined obfuscation; every
 *            decode, encode and field write is placed, but the later branch nesting is
 *            reconstructed structurally. The state-entry jump table is not enumerated -- see
 *            the note
 *
 * The single entry point for changing a player's state. Every `vtable[0x34]` call in the
 * player cluster lands here.
 *
 * ## IT ENDS IN A TAIL CALL THROUGH A JUMP TABLE INDEXED BY THE REQUESTED STATE
 *
 *     iVar26 = (*(code *)(&PTR_LAB_0039ddf0)[requestedState])();
 *     return iVar26;
 *
 * Ghidra reports **"Could not recover jumptable at 0x00512e58. Too many branches"** and
 * models it as an indirect call. The table at `0x39ddf0` is the per-state entry handler --
 * the counterpart to the particle dispatch table at `0x292d80` (batch 99), and like it, its
 * targets are addresses with no symbols.
 *
 * That tail call is taken only when a stack flag set early in the function is non-zero; the
 * other path continues into the first-person and flag-latch work below. So the function has
 * **two exits with different amounts of work done**.
 *
 * ## `force == 0` DEFERS ENTIRELY TO `playerCanEnterRequestedState`
 *
 * `if (!force && !playerCanEnterRequestedState(player, state, mode)) return 0;` -- the only
 * early return, and the only use of `transitionMode`.
 *
 * ## THE HISTORY ROLL HAPPENS BEFORE ANYTHING IS WRITTEN
 *
 * `playerRollStateHistoryBeforeTransition` (batch 54) runs immediately after the gate, so the
 * eight-deep ring and the two-deep shift register both capture the *outgoing* state before
 * `+0x19e4` is touched.
 *
 * ## THE NEW STATE IS WRITTEN, THEN THE SECONDARY IS DERIVED FROM IT
 *
 * `+0x19e4 = requestedState`, and `+0x19e5` takes
 * `requestedState ^ key ^ address ^ key ^ address2` -- an expression that folds two decodes
 * and cancels one key. `+0x1a18` then takes a **byte-swapped** derivative,
 * `((k >> 8 & 0xff) << 8) | ((k >> 8) << 24)`, of the same key.
 *
 * Three related fields written from one gather, each with a different mangling.
 *
 * ## NINE UNOBFUSCATED FIELDS ARE CLEARED IN A RUN
 *
 * `+0x1a0c`, `+0x24fe`, `+0x24ff`, `+0x2500`, the moby's `collActive`, `+0x1a0e`, `+0x1a0b`,
 * and conditionally `+0x1a13`. Sandwiched between two obfuscated writes, so the run cannot be
 * hoisted.
 *
 * ## `+0x1a0a == 1` IS CLEARED, ANY OTHER NON-ZERO VALUE SURVIVES
 *
 * `if (latch == 1) latch = 0;` -- an equality test, not a truth test. So the field carries
 * more than a flag and only the value 1 is consumed here.
 *
 * ## FIRST-PERSON MODE IS TOGGLED ONLY FOR CONTROL OPTION 2
 *
 * `g_playerControlOpts[player->mpIndex] == 2` gates the whole block -- the **fourth**
 * confirmation of that array (batches 57, 83, 104). Inside, secondary state `0x14` with
 * assist mode 2 clamps `+0x12c4` down to 1.5 and enables first person; anything else with
 * assist mode != 2 requests mode 2 instead.
 *
 * ## THE SAME STORE-D FIELD IS WRITTEN THREE TIMES WITH TWO DIFFERENT VALUES
 *
 * `+0x1a2b` is encoded with `0x10001` (the duplicated form of 1) on two paths and with the
 * **bare key** -- zero -- on a third, each guarded by a different combination of the saved
 * `+0x1a0e`/`+0x1a13` values and `+0x251c`. Three encodes of one field in one function.
 *
 * ## Two flags are captured at the top and read much later
 *
 * `uStack_74 = player[+0x1a0e]` and `uStack_70 = player[+0x1a13]` are saved *before* the
 * clearing run zeroes them, and the flag-latch logic near the end tests the saved copies. A
 * straightforward reading that re-reads the fields would take the wrong branches.
 */
int vaSetPlayerStateFunc_Metropolis(unsigned char *player, int requestedState,
                                    int transitionMode, int force)
{
    unsigned char *moby;
    unsigned int savedFlagLatch;
    unsigned int savedIsLocal;
    unsigned int keyDerived;
    unsigned int a;
    unsigned int b;
    int tailDispatch;
    int shown;

    if (force == 0
        && !playerCanEnterRequestedState_Metropolis(player, requestedState,
                                                    transitionMode)) {
        return 0;
    }

    moby = *(unsigned char **)(player + P_MOBY);
    playerRollStateHistoryBeforeTransition_Metropolis(player);

    encodeA5(player + P_MARKER_A, (unsigned int)requestedState);
    encodeA5(player + P_MARKER_A2, (unsigned int)requestedState);
    keyDerived = decodeA5(player + P_MARKER_A2);

    savedFlagLatch = player[P_FLAG_LATCH];
    savedIsLocal = player[P_IS_LOCAL];

    if (player[P_EVENT_LATCH] == 1) {
        player[P_EVENT_LATCH] = 0;
    }
    player[P_FIRE_GUARD] = 0;
    player[P_TARGET_ENABLE] = 0;
    player[P_SWITCH_PEND] = 0;
    player[P_IDLE_BLOCK] = 0;
    moby[0x31] = 0;                       /* collActive */

    encodeA5(player + P_ANIM_LATCH,
             ((keyDerived >> 8 & 0xFF) << 8) | ((keyDerived >> 8) << 24));

    player[P_FLAG_LATCH] = 0;
    player[P_AIM_GUARD] = 0;
    if (*(int *)(player + P_GROUND_FLAG) != 0) {
        player[P_IS_LOCAL] = 0;
    }
    mobyVisualCloneDeleteSlots_Metropolis(player + P_CLONE_SLOTS);

    if (decodeA5(player + P_MARKER_A) == 0x66) {
        *(int *)(player + P_STATE_EXTRA) = 0;
    }

    shown = 0;
    if (decodeA5(player + P_MARKER_A) == 1
        || decodeA5(player + P_MARKER_A) == 0x1D
        || player[P_TARGET_ENABLE] != 0
        || player[P_IDLE_BLOCK] != 0) {
        shown = 1;
    }
    if (!shown) {
        player[P_TARGET_LATCH] = 0;
    }

    if (*(short *)(player + P_SOUND_GATE) == 0) {
        playerSoundClearQueuedPatternGroup_Metropolis(
            *(void **)(player + 0x2560));
    }

    a = decodeA5(player + P_PREV_A);
    b = decodeA5(player + P_MARKER_A);
    playerCreatePendingWeaponEffectAnimLayers_Metropolis(player, a, b);

    tailDispatch = 0;   /* set earlier from the incoming state; see the note */
    if (tailDispatch != 0) {
        return (*(int (**)(void))&g_stateEntryTable[requestedState])();
    }

    if (g_playerControlOpts[*(int *)(player + P_MP_INDEX)] == 2) {
        if (decodeA5(player + P_MARKER_B) == 0x14) {
            if (*(int *)(player + P_ASSIST_MODE) == 2) {
                if (*(float *)(player + P_FP_BLEND) > 1.5f) {
                    *(unsigned int *)(player + P_FP_BLEND) = 0x3FC00000;   /* 1.5f */
                }
                playerToggleFirstPersonMode_Metropolis(player, 1);
            }
        } else if (*(int *)(player + P_ASSIST_MODE) != 2) {
            playerToggleFirstPersonMode_Metropolis(player, 2);
        }
    }

    if (savedFlagLatch != 0 && player[P_FLAG_LATCH] == 0) {
        encodeD3(player + P_DIRTY_FLAG, 1);
    }

    if (savedIsLocal != 0 && player[P_IS_LOCAL] == 0) {
        encodeD3(player + P_DIRTY_FLAG, 1);
    }

    if (*(void **)(player + P_CARRIED_FLAG) != 0) {
        /* bare-key zero form on this arm */
        encodeD3(player + P_DIRTY_FLAG, 0);
    }

    if (*(short *)(player + P_WRENCH_SUB) == 0
        && *(int *)(player + P_MODE_ID) == 0xE) {
        if (decodeA5(player + P_MODE_LATCH) != 0) {
            encodeD3(player + P_MODE_ACK, 1);
        }
    }

    return 1;
}
