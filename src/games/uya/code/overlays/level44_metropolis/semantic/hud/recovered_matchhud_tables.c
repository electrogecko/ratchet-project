/* Recovered match-HUD lookup tables, pseudo-player id mapping and the timed-text
 * queue (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define MSG_TIMED_TEXT_FORMAT 6263
#define TIMED_TEXT_TICKS      1800
#define TIMED_TEXT_STRIDE     48

extern unsigned char g_teamColorBytes[];   /* 0x246448 -- 3 bytes/slot, shared with
                                            * teamControl, vehicle and ui code */
extern int g_matchHudEndStateLabels[];     /* 0x246488 -- int[] message ids */
extern char g_matchHudTimedText[];         /* 0x34f4f8 -- 48 bytes per message */
extern int g_matchHudTimedTextTimers[];    /* 0x249600 */
extern int g_matchHudTimedTextCount;       /* 0x249620 -- gp+5344 AND absolute */

extern void *vaUiMsgStringFunc_Metropolis(int messageId);   /* 0x45b988 */
extern int sprintfLike(char *dst, const char *format, ...); /* 0x120048 */

/* matchHudGetEndStateActorLabelString_Metropolis  0x531d88  44 bytes / 11 instructions
 * name     : TSV name retained.
 * contract : (int index) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * `vaUiMsgStringFunc(g_matchHudEndStateLabels[index])`, with the table load in the
 * `jal`'s delay slot -- so the index scaling, the base materialisation and the load
 * are all issued before the call and only the load is in the slot. No bounds check.
 *
 * The table at `0x246488` is `int[]`, distinct from the byte table 64 bytes below it
 * that the colour getter uses. Two neighbouring tables of different element widths;
 * do not merge them.
 */
void *matchHudGetEndStateActorLabelString_Metropolis(int index)
{
    return vaUiMsgStringFunc_Metropolis(g_matchHudEndStateLabels[index]);
}

/* matchHudGetPackedPlayerColor_Metropolis  0x531d38  80 bytes / 20 instructions
 * name     : TSV name retained.
 * contract : (int slot) -> unsigned int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the byte order is read off the shifts; which channel is which is a
 *            convention claim, not a reading. The alpha is literally `0x80`.
 *
 * ## THREE READS OF ONE TABLE THROUGH THREE SEPARATELY BUILT BASES
 *
 *     lui $2,0x24 / addiu $2,$2,25673      ; 0x246449  -> byte +1
 *     lui $3,0x24 / addiu $3,$3,25674      ; 0x24644a  -> byte +2
 *     addiu $6,$28,-7416                   ; 0x246448  -> byte +0
 *
 * One table at `0x246448` with a stride of 3, and retail builds a **separate base per
 * component**, two of them absolutely and the third `$gp`-relative. The index scaling
 * `slot * 3` is computed once (`sll` + `addu`) and added to all three.
 *
 * This is the same table `teamControlRefreshLinkedMobyColors`,
 * `vehicleChildUpdateOwnerColor`, `oClass0cbeDrawPrepCallback` and
 * `uiUpdatePlayerScoreStatusHud` use -- seven other sites, all of which build it as
 * `0x240000 + 25672`. It is a shared team-colour table, not a match-HUD one.
 *
 * ## THE ALPHA IS FOLDED INTO THE MIDDLE BYTE'S SHIFT
 *
 *     sll $4,$4,0x8
 *     or  $4,$4,$3             ; $3 = 0x80000000, built by `lui` alone
 *     sll $2,$2,0x10
 *     or  $2,$2,$4
 *     jr  $31
 *     or  $2,$2,$3             ; $3 has been REUSED for byte +0 by now
 *
 * `$3` holds `0x80000000` for the first `or` and the low colour byte for the last --
 * the same register, two unrelated values, with the `lbu` that overwrites it sitting
 * between them at 0x531d78. Reading `$3` as one value gets the result wrong twice.
 *
 * `0x80000000` is built with `lui` alone and never ORed with a low half, so the
 * sign-extension rule does not apply here.
 */
unsigned int matchHudGetPackedPlayerColor_Metropolis(int slot)
{
    unsigned char *e = g_teamColorBytes + slot * 3;

    return 0x80000000u | ((unsigned int)e[2] << 16) | ((unsigned int)e[1] << 8)
           | (unsigned int)e[0];
}

/* matchHudMapActorOClassToPseudoPlayerId_Metropolis  0x534b78  104 bytes / 26 instructions
 * matchHudMapPseudoPlayerIdToLabelIndex_Metropolis   0x534be0  104 bytes / 26 instructions
 * name     : TSV names retained.
 * contract : (int) -> int      (-1 for anything unmapped)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none -- every arm is transcribed.
 *
 * ## THEY ARE THE TWO HALVES OF ONE MAPPING, AND THE PSEUDO IDS ARE NEGATIVE
 *
 *   | oClass | pseudo id | label index |
 *   |---|---|---|
 *   | 4255 (`0x109f`) | -10 | 0 |
 *   | 4250 (`0x109a`) |  -9 | 1 |
 *   | 4253 (`0x109d`) |  -8 | 2 |
 *   | 6683 (`0x1a1b`) |  -7 | 3 |
 *   | anything else   |  -1 | -1 |
 *
 * Negative ids keep these environmental killers out of the real player index space --
 * `playerRequestDeath` calls the first one and `matchHudDrawScoreEventListCallback`
 * the second, so a death attributed to lava or a crusher carries a pseudo id where a
 * player index would otherwise sit.
 *
 * ## BOTH ARE THREE-WAY SPLITS WITH THE PIVOT TESTED FIRST
 *
 *     addiu $2,$0,4253
 *     beq   $4,$2,ret_m8
 *     slti  $2,$4,4254         ; delay slot: the pivot comparison
 *     beqz  $2,upper
 *     addiu $2,$0,4250         ; delay slot: the lower arm's first constant
 *
 * The equality against the pivot, the ordering test, and the *next* arm's constant
 * all overlap in three instructions. The second function has exactly the same shape
 * with the pivot at -9 and `slti $2,$4,-8`.
 *
 * ## EVERY RETURN IS ITS OWN `jr`, AND THE -1 PATHS SHARE A `beqz $0`
 *
 * Four two-instruction return blocks at the bottom, each `jr $31` with the constant in
 * the delay slot, plus a fifth that returns whatever `$2` already holds. The two -1
 * paths reach it through `beqz $0` -- an unconditional branch -- having set `$2 = -1`
 * in the *preceding* branch's delay slot. So `-1` is materialised twice, in two
 * different delay slots, and returned through a block that sets nothing.
 */
int matchHudMapActorOClassToPseudoPlayerId_Metropolis(int oclass)
{
    if (oclass == 4253) {
        return -8;
    }
    if (oclass < 4254) {
        if (oclass == 4250) {
            return -9;
        }
        return -1;
    }
    if (oclass == 4255) {
        return -10;
    }
    if (oclass == 6683) {
        return -7;
    }
    return -1;
}

int matchHudMapPseudoPlayerIdToLabelIndex_Metropolis(int pseudoId)
{
    if (pseudoId == -9) {
        return 1;
    }
    if (pseudoId < -8) {
        if (pseudoId == -10) {
            return 0;
        }
        return -1;
    }
    if (pseudoId == -8) {
        return 2;
    }
    if (pseudoId == -7) {
        return 3;
    }
    return -1;
}

/* matchHudQueueTimedTextMessage_Metropolis  0x5359d0  136 bytes / 34 instructions
 * name     : TSV name retained.
 * contract : (int arg) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x120048` is below the overlay base; it is called as
 *            `(dst, format, arg)` and named for that shape. The single `arg` is
 *            whatever the format string consumes.
 *
 * ## THE TIMER ARRAY HAS EXACTLY EIGHT SLOTS AND THE COUNT SITS IN THE NINTH
 *
 *     0x249600  timers[0..7]
 *     0x249620  the count
 *
 * `0x249600 + 8 * 4 == 0x249620`. There is **no bounds check** on the count before
 * `timers[count] = 1800` -- so the ninth queued message writes 1800 into the count
 * variable itself, and the tenth writes at `0x249624`. Reproduce this; it is a real
 * defect, and it is the kind that stays invisible because eight simultaneous match
 * messages is not a state anyone reaches by accident.
 *
 * The message buffers are 48 bytes each at `0x34f4f8`, indexed by the same unchecked
 * count, so the text overruns in parallel.
 *
 * ## THE SLOT ADDRESS IS COMPUTED IN THE `jal` DELAY SLOT OF AN UNRELATED CALL
 *
 *     mult  $16,$16,$3         ; count * 48
 *     addiu $4,$0,6263
 *     jal   0x45b988           ; fetch the format string
 *     addu  $16,$16,$2         ; delay slot: slot = base + count*48
 *
 * So the destination is finished while the string lookup is in flight, and `$16`
 * carries it across.
 *
 * ## THE COUNT IS LOADED TWICE AND STORED THROUGH A THIRD ADDRESSING MODE
 *
 *     lui $16,0x25 / lw $16,-27104($16)    ; absolute, for the slot address
 *     lui $3,0x25  / lw $3,-27104($3)      ; absolute again, after the sprintf
 *     lui $1,0x25  / sw $3,-27104($1)      ; absolute
 *
 * -- while `matchStateUpdateFrameAndHudQueues` writes the same word as
 * `sw $4,5344($28)`. Fifth sighting in this cluster of one global carrying two
 * addressing modes across functions.
 *
 * ## THE INCREMENT IS PUBLISHED BEFORE THE TIMER IS WRITTEN
 *
 *     sw $3,-27104($1)         ; count = count + 1
 *     ...
 *     sw $5,0($2)              ; timers[old count] = 1800, in the `jr` delay slot
 *
 * with three `ld` restores interleaved between them. Anything that observed the count
 * between those two stores would see a slot whose timer has not been set yet.
 */
void matchHudQueueTimedTextMessage_Metropolis(int arg)
{
    int index = g_matchHudTimedTextCount;
    char *slot = g_matchHudTimedText + index * TIMED_TEXT_STRIDE;
    void *format = vaUiMsgStringFunc_Metropolis(MSG_TIMED_TEXT_FORMAT);

    sprintfLike(slot, (const char *)format, arg);

    index = g_matchHudTimedTextCount;
    g_matchHudTimedTextCount = index + 1;          /* published first */
    g_matchHudTimedTextTimers[index] = TIMED_TEXT_TICKS;   /* unchecked */
}
