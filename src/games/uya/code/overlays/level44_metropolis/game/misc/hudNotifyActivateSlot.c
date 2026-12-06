/* shelf-compile-profile: opt_stack */
/* Subsystem: misc | Shelf: hudNotifyActivateSlot */

/* Recovered HUD notification slot lifecycle: request, dedup, activate, cancel
 * (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

/* The slot table. Base and stride are read out of `hudNotifyRequestSlot`; the
 * count of 13 comes from `hudNotifyCancelByMessageId`'s `slti $2,$4,13`. Those two
 * numbers disagree with each other -- see "THIRTEEN SLOTS, SIXTEEN ADDRESSABLE". */
#define SLOT_BASE   0x3b6310
#define SLOT_STRIDE 144
#define SLOT_COUNT  13

/* Active block -- written by hudNotifyActivateSlot from the pending block, uniformly
 * from `pending - 0x20`.
 *
 * These were first named after the MIPS register each field is loaded from, and two
 * of them came out one register apart, which swapped two payload words in the
 * reconstruction. Offset-based names now, because an offset cannot be off by one
 * register: `+0x28` takes `$10` and `+0x2c` takes `$9`, per `sw $10,40($16)` and
 * `sw $9,44($16)` at 0x45d2f4 and 0x45d2f0. */
#define S_MESSAGE_ID   0x00   /* word, zero-extended from the table entry's u16 */
#define S_WORD04       0x04   /* flags */
#define S_WORD08       0x08
#define S_WORD0C       0x0c
#define S_CALLBACK     0x10
#define S_WORD14       0x14
#define S_WORD18       0x18
/* Pending block -- written by hudNotifyRequestSlot from its arguments. */
#define P_MESSAGE_ID   0x20   /* $5 */
#define P_FLAGS        0x24   /* packed & 0xfff0 */
#define P_WORD28       0x28   /* $10 */
#define P_WORD2C       0x2c   /* $9  */
#define P_CALLBACK     0x30   /* $6  */
#define P_WORD34       0x34   /* $7  */
#define P_WORD38       0x38   /* $8  */
/* Resolved from the message table by hudNotifyLoadSlotMessage. */
#define S_TABLE_INDEX  0x40   /* halfword */
#define S_TABLE_BYTE6  0x42   /* byte */
#define S_TABLE_WORD4  0x44   /* word, zero-extended from a u16 */
#define S_TOKEN        0x64
#define S_DIRTY        0x68
#define S_UNK70        0x70
#define S_UNK7C        0x7c

#define FLAG_ACTIVATE_NOW 0x20

extern unsigned char *g_hudMessageTable;   /* 0x24837c -- 8-byte entries, 0xffff term */
extern int g_hudNotifyTokenCounter;        /* 0x248360 -- gp+544 AND absolute; see below */
extern int g_hudNotifyGateMode;            /* 0x2412a8 */

extern int hudTextureFindMessageIndex_Metropolis(int messageId);            /* 0x45cce0 */
extern void hudNotifyLoadSlotMessage_Metropolis(void *slot, int messageId); /* 0x45d430 */
extern void hudNotifyActivateSlot_Metropolis(void *slot);                   /* 0x45d348 */
extern int hudNotifyRequestSlot_Metropolis(int packed, int messageId, void *callback,
                                           int arg7, int arg8, int arg9,
                                           int arg10);                      /* 0x45d240 */

/* hudTextureFindMessageIndex_Metropolis  0x45cce0  84 bytes / 21 instructions
 * name     : TSV name retained.
 * contract : (int messageId) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none. Every branch below is transcribed.
 *
 * ## IT DOES NOT RETURN -1 WHEN THE MESSAGE IS ABSENT
 *
 * The scan stops on either a match or the `0xffff` terminator, and the **same**
 * index is returned in both cases. The only route to -1 is the tail:
 *
 *     addiu $3,$0,1023
 *     addiu $2,$0,-1
 *     slt   $3,$3,$6            ; 1023 < index
 *     jr    $31
 *     movz  $2,$6,$3            ; movz WRITES WHEN $3 IS ZERO
 *
 * `movz` writes when its condition register is **zero**, so the index is returned
 * when `1023 < index` is false. -1 survives only for an index above 1023 -- which,
 * on a table terminated well before that, never happens. A caller that treats -1 as
 * "not found" is testing a condition this function does not produce.
 *
 * An empty table (`table[0].id == 0xffff`) returns **0**, not -1, because `$6` is
 * zeroed in that branch's delay slot.
 *
 * ## THE INDEX IS INCREMENTED IN THE TERMINATOR CHECK'S DELAY SLOT
 *
 *     L: lhu  $2,0($3)
 *        beq  $2,$5,end         ; ordinary beq -- the delay slot runs
 *        addiu $6,$6,1          ; so the index advances even on the exit
 *        nop
 *        bne  $2,$4,L
 *        addiu $3,$3,8
 *
 * Which is what makes the terminator's own index the returned value. Entry 0 is
 * tested before the loop, so the loop covers entries 1 upward.
 *
 * ## `dli` FOR 0xffff, TWICE
 *
 * `dli $3,0xffff` and `dli $5,0xffff` rather than `addiu $x,$0,0xffff`: bit 15 is
 * set, so an `addiu` immediate would sign-extend to `0xffffffff` and the comparison
 * against an `lhu` result would never fire. The rule holds at 16-bit width too.
 * The constant is materialised twice, once before the loop and once inside it.
 */

/* hudNotifyActivateSlot_Metropolis  0x45d348  104 bytes / 26 instructions
 * name     : TSV name retained.
 * contract : (void *slot) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * ## SIX LOADS THEN SIX STORES -- THE PENDING BLOCK IS PROMOTED WHOLESALE
 *
 * `+0x24..+0x38` copy down to `+0x04..+0x18`, and `+0x20` is consumed separately by
 * the message lookup. The copy is scheduled as all loads then all stores, and the
 * source/destination pairs are **not in address order**:
 *
 *   | from | to |
 *   |---|---|
 *   | `+0x24` | `+0x04` |
 *   | `+0x34` | `+0x14` |
 *   | `+0x38` | `+0x18` |
 *   | `+0x2c` | `+0x0c` |
 *   | `+0x28` | `+0x08` |
 *   | `+0x30` | `+0x10` |
 *
 * Every pair is a uniform `-0x20`, so the mapping is regular even though the order
 * is not. Writing it as a memcpy would be semantically right and would not match.
 *
 * ## THE MESSAGE ARGUMENT IS LOADED IN THE `jal` DELAY SLOT
 *
 *     jal  0x45d430
 *     lw   $5,32($16)
 *
 * so `hudNotifyLoadSlotMessage` runs **before** the promotion, on the pending
 * message id. Ordering matters: it writes `+0x00`, `+0x40`, `+0x42` and `+0x44`,
 * none of which the promotion touches.
 *
 * ## THE CALLBACK IS STORED IN THE GUARD'S DELAY SLOT
 *
 *     beqz $7,skip
 *     sw   $7,16($16)          ; ordinary beqz -- stored even when null
 *     jalr $7
 *     daddu $4,$16,$0
 *
 * A null callback is still written to `+0x10`, clearing whatever was there. Then
 * `+0x68` is cleared unconditionally, after any callback has run -- so a callback
 * that re-requests this slot has its dirty flag cleared out from under it.
 */
void hudNotifyActivateSlot_Metropolis(void *slot)
{
    char *s = (char *)slot;
    void (*callback)(void *);

    hudNotifyLoadSlotMessage_Metropolis(slot, *(int *)(s + P_MESSAGE_ID));

    callback = *(void (**)(void *))(s + P_CALLBACK);
    *(int *)(s + S_WORD04) = *(int *)(s + P_FLAGS);
    *(int *)(s + S_WORD14) = *(int *)(s + P_WORD34);
    *(int *)(s + S_WORD18) = *(int *)(s + P_WORD38);
    *(int *)(s + S_WORD0C) = *(int *)(s + P_WORD2C);
    *(int *)(s + S_WORD08) = *(int *)(s + P_WORD28);
    *(void **)(s + S_CALLBACK) = (void *)callback;   /* stored even when null */

    if (callback != 0) {
        callback(slot);
    }
    *(int *)(s + S_DIRTY) = 0;
}