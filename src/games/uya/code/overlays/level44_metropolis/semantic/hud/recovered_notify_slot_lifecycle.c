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
int hudTextureFindMessageIndex_Metropolis(int messageId)
{
    unsigned char *e = g_hudMessageTable;
    int index = 0;
    unsigned int id = *(unsigned short *)e;

    if (id != 0xffffu && id != (unsigned int)messageId) {
        for (;;) {
            e += 8;
            id = *(unsigned short *)e;
            index++;                       /* delay slot: runs on the exit too */
            if (id == 0xffffu || id == (unsigned int)messageId) {
                break;
            }
        }
    }
    return (1023 < index) ? -1 : index;
}

/* hudNotifyLoadSlotMessage_Metropolis  0x45d430  120 bytes / 30 instructions
 * name     : TSV name retained.
 * contract : (void *slot, int messageId) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the three resolved fields are named by width and source offset, not by
 *            meaning; nothing in this batch consumes them.
 *
 * ## IT CLAMPS A -1 IT CAN NEVER RECEIVE
 *
 *     slt  $3,$3,$2             ; $3 = -1;  -1 < index
 *     movz $2,$0,$3             ; index = 0 when that is false
 *
 * Again `movz`-writes-on-zero: a result of -1 or below becomes 0. Given the callee
 * above, this arm is dead in practice. It is still the reason a "not found" never
 * produces an out-of-range table read -- keep it.
 *
 * ## THE TABLE BASE IS RELOADED FOR EVERY FIELD
 *
 * Three `lw` of `0x24837c`, one per field read, with the byte offset recomputed each
 * time from the same `$5 = index << 3`. Same aliasing-driven reload as the GUI
 * channel setters. A single cached base emits one load and cannot match.
 *
 * Table entry layout, as read: `+0` u16 id, `+4` u16, `+6` u8. `+2` is not touched.
 * They land in the slot as a **word** (`+0`), a **byte** (`+0x42`) and a **word**
 * zero-extended from a halfword (`+0x44`); the index itself is stored as a
 * **halfword** at `+0x40`. Four different widths in five instructions.
 */
void hudNotifyLoadSlotMessage_Metropolis(void *slot, int messageId)
{
    char *s = (char *)slot;
    int index = hudTextureFindMessageIndex_Metropolis(messageId);

    if (index < 0) {
        index = 0;
    }
    *(short *)(s + S_TABLE_INDEX) = (short)index;
    *(unsigned int *)(s + S_MESSAGE_ID) =
        *(unsigned short *)(g_hudMessageTable + index * 8 + 0);
    *(unsigned char *)(s + S_TABLE_BYTE6) =
        *(unsigned char *)(g_hudMessageTable + index * 8 + 6);
    *(unsigned int *)(s + S_TABLE_WORD4) =
        *(unsigned short *)(g_hudMessageTable + index * 8 + 4);
}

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

/* hudNotifyRequestSlot_Metropolis  0x45d240  264 bytes / 66 instructions
 * name     : TSV name retained.
 * contract : (int packed, int messageId, void *callback, int arg7, int arg8,
 *             int arg9, int arg10) -> int token
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the four opaque payload words are named by the register that carries
 *            them. An earlier draft of this file named them `t0`/`t1`/`a2`/`a3` and
 *            got two of them one register apart, which swapped `+0x28` and `+0x2c`
 *            in the body. Corrected against `sw $10,40($16)` / `sw $9,44($16)`.
 *            The gate
 *            global `0x2412a8` is compared against 5 and is not read elsewhere in
 *            this batch, so "mode" is the TSV's framing, not a reading.
 *
 * ## SEVEN INTEGER ARGUMENTS, AND THE EXPORT WILL SHOW FOUR
 *
 * `$4`-`$7` then `$8`-`$10`. Ghidra stops counting at `$7`; `$8`, `$9` and `$10` are
 * all stored into the pending block and all compared in the dedup chain, so they are
 * unambiguously live parameters. Read the marshalling at the call sites.
 *
 * ## THE FIRST ARGUMENT IS TWO FIELDS IN ONE WORD
 *
 *     andi $11,$4,0xf          ; slot index
 *     andi $12,$4,0xfff0       ; flags, NOT shifted down
 *
 * The flags keep their bit positions -- `FLAG_ACTIVATE_NOW` is `0x20` in the packed
 * word and `0x20` in the field it is stored to. The high 16 bits are discarded.
 *
 * ## THIRTEEN SLOTS, SIXTEEN ADDRESSABLE
 *
 * The index mask is `0xf` and the stride is 144, so indices 13, 14 and 15 address
 * `0x3b6310 + 1872 .. 0x3b6310 + 2159` -- past the table that
 * `hudNotifyCancelByMessageId` bounds at `slti $2,$4,13`. No caller in this batch
 * passes one; nothing prevents it either.
 *
 * ## THE MODE-5 GATE USES A BRANCH-LIKELY, AND ITS DELAY SLOT IS ANNULLED
 *
 *     bne  $4,$2,0x45d28c      ; gate != 5 -> normal path
 *     ...
 *     beql $11,$2,0x45d290     ; BRANCH LIKELY: index == 2
 *     lw   $2,44($16)          ; runs ONLY when taken
 *     bnez $11,0x45d338        ; index != 0 -> bail out
 *     daddu $2,$0,$0           ; delay slot: return 0
 *
 * When the gate is 5, only slots 0 and 2 are servable; every other index returns 0
 * without touching the slot. The `beql`'s load is annulled on fall-through, and the
 * same load is re-issued at `0x45d28c` for the index-0 path -- read the fall-through
 * as though the load happened and index 0 gets a doubled load that is not there.
 *
 * ## THE DEDUP CHAIN COMPARES ALL SEVEN PAYLOAD WORDS
 *
 * `+0x2c`, `+0x28`, `+0x20`, `+0x24`, `+0x30`, `+0x34`, `+0x38` against `$9`, `$10`,
 * `$5`, `$12`, `$6`, `$7`, `$8`. All seven equal means the request is a duplicate:
 * the function returns the **existing** token at `+0x64` and does not touch the
 * counter, the dirty flag, or the callback.
 *
 * Each of the seven `bne`s carries `lw $2,544($28)` in its delay slot -- the token
 * counter, loaded seven times, so that whichever comparison fails has it ready. Six
 * of the seven loads are dead on any given path. All seven must be emitted.
 *
 * ## THE COUNTER IS READ `$gp`-RELATIVE AND WRITTEN ABSOLUTELY
 *
 *     lw $2,544($28)            ; 0x248360
 *     ...
 *     lui $1,0x25 / sw $2,-31904($1)   ; 0x248360
 *
 * The **same** address, two addressing modes, inside one function. This is not the
 * split-symbol tell -- it is one symbol, and it is the case the hand-off records as
 * Ghidra normalising addressing modes (`weaponPickupIsEnabledForGameMode`). The
 * export will show one form; the objdump has both, and byte-exactness needs both.
 *
 * ## IMMEDIATE ACTIVATION IS GATED ON THE *PREVIOUS* FLAGS
 *
 *     lw   $3,4($16)            ; the ACTIVE flags, from the last activation
 *     and  $3,$12,$3            ; ANDed with the new request's flags
 *     andi $3,$3,0x20
 *     beqz $3,skip
 *     sw   $0,112($16)          ; delay slot -- cleared either way
 *     jal  0x45d348
 *
 * `+0x04` is loaded at `0x45d2e4`, before `+0x24` is overwritten at `0x45d31c`, so
 * it genuinely is the old value. A first-ever request on a zeroed slot therefore
 * cannot self-activate, whatever flags it carries.
 */
int hudNotifyRequestSlot_Metropolis(int packed, int messageId, void *callback,
                                    int arg7, int arg8, int arg9, int arg10)
{
    int index = packed & 0xf;
    int flags = packed & 0xfff0;
    char *s = (char *)(SLOT_BASE + index * SLOT_STRIDE);
    int token, gate;

    if (g_hudNotifyGateMode == 5 && index != 2 && index != 0) {
        return 0;
    }

    if (*(int *)(s + P_WORD2C)      == arg9  &&
        *(int *)(s + P_WORD28)      == arg10 &&
        *(int *)(s + P_MESSAGE_ID)  == messageId &&
        *(int *)(s + P_FLAGS)       == flags &&
        *(void **)(s + P_CALLBACK)  == callback &&
        *(int *)(s + P_WORD34)      == arg7 &&
        *(int *)(s + P_WORD38)      == arg8) {
        return *(int *)(s + S_TOKEN);          /* duplicate: existing token */
    }

    /* Read before the pending flags are overwritten below. */
    gate = flags & *(int *)(s + S_WORD04) & FLAG_ACTIVATE_NOW;

    token = g_hudNotifyTokenCounter;
    *(int *)(s + S_TOKEN) = token;
    g_hudNotifyTokenCounter = token + 1;

    *(int *)(s + P_WORD2C)     = arg9;
    *(int *)(s + P_WORD28)     = arg10;
    *(int *)(s + P_MESSAGE_ID) = messageId;
    *(void **)(s + P_CALLBACK) = callback;
    *(int *)(s + P_WORD34)     = arg7;
    *(int *)(s + P_WORD38)     = arg8;
    *(int *)(s + S_DIRTY)      = 1;
    *(int *)(s + P_FLAGS)      = flags;
    *(int *)(s + S_UNK7C)      = 0;
    *(int *)(s + S_UNK70)      = 0;

    if (gate != 0) {
        hudNotifyActivateSlot_Metropolis(s);
    }
    return *(int *)(s + S_TOKEN);
}

/* hudNotifyCancelByMessageId_Metropolis  0x45d3b0  124 bytes / 31 instructions
 * name     : TSV name retained. The name is off: the argument is matched against
 *            `+0x64`, the **token**, not against a message id. Recorded, not
 *            renamed, per the house precedent.
 * contract : (int token) -> int      (1 if a slot was found and cleared, else 0)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * ## CANCELLING IS RE-REQUESTING THE SLOT WITH MESSAGE 0xffff AND NO PAYLOAD
 *
 *     daddu $6,$0,$0 / $7 / $8 / $9 / $10 = 0
 *     jal   0x45d240
 *     ...  with $4 = the found index and $5 = 0xffff
 *
 * There is no separate teardown path. `$4` is the raw loop index, so the flags field
 * of the packed argument is zero and the request cannot self-activate. `$5 = 0xffff`
 * is set in the delay slot of an ordinary `bnez`, so it is loaded on both arms.
 *
 * ## THE SEARCH SPLITS SLOT 0 OUT OF THE LOOP
 *
 *     lw   $2,100($3)          ; slot 0, before any bound check
 *     beq  $2,$5,found
 *     daddu $4,$0,$0
 *     addiu $3,$3,100          ; $3 now points at slot[0].token
 *     addiu $4,$4,1
 *   L: slti $2,$4,13
 *     beqz $2,notfound
 *     addiu $3,$3,144          ; delay slot: advance to the next token
 *     lw   $2,0($3)
 *     bnel $2,$5,L             ; BRANCH LIKELY
 *     addiu $4,$4,1            ; runs only when looping
 *
 * The `bnel`'s delay slot is annulled on the match, so `$4` holds the matching index
 * rather than one past it. Written as a plain `bne` with an unconditional increment,
 * every cancel would target the wrong slot.
 *
 * Slot 0 is compared before the `slti`, so the bound check guards indices 1..12
 * only -- consistent, since index 0 is always in range.
 *
 * ## THE BOUND IS RE-TESTED AFTER THE LOOP
 *
 *     found: slti $2,$4,13
 *            bnez $2,proceed
 *
 * A second `slti $2,$4,13` on the fall-through, which is reachable both from a match
 * and from slot 0's early exit. Redundant on both -- the loop already refused to
 * leave with `$4 >= 13` except through `notfound`. Emit it anyway.
 */
int hudNotifyCancelByMessageId_Metropolis(int token)
{
    int *p = (int *)(SLOT_BASE + S_TOKEN);
    int index = 0;

    if (*p != token) {
        index = 1;
        for (;;) {
            if (index >= SLOT_COUNT) {
                return 0;
            }
            p = (int *)((char *)p + SLOT_STRIDE);
            if (*p == token) {
                break;                    /* bnel: the increment is annulled */
            }
            index++;
        }
    }
    if (index >= SLOT_COUNT) {            /* re-tested; redundant on every path */
        return 0;
    }
    hudNotifyRequestSlot_Metropolis(index, 0xffff, 0, 0, 0, 0, 0);
    return 1;
}
