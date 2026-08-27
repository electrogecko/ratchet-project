/* Recovered match-HUD score-event slot allocation (Task 18, gui/hud/matchHud cluster
 * -- not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

/* One 20-byte record per score-event slot, based at 0x34f320 + 428. The word four
 * bytes below slot 0 (`+424`, i.e. 0x34f4c8) is the shared row cursor that
 * `matchHudDrawTimedTextMessagesCallback` also reads. */
#define SE_BASE      0x34f320
#define SE_STRIDE    20
#define SE_ROWCURSOR 424
#define SE_ARG0      428
#define SE_ARG1      432
#define SE_ARG2      436
#define SE_TIMER     440
#define SE_TIMER2    444

extern int *g_playerCountPtr;    /* **0x2412a0 -- built two ways here */

extern void *vaGetMissionDef_Metropolis(int index);   /* 0x4dfbe8 */

/* matchHudPushScoreEvent_Metropolis  0x535f88  368 bytes / 92 instructions
 * name     : TSV name retained.
 * contract : (int actor, int arg1, int arg2) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `arg1`/`arg2` are stored and not read here. "Local player" for the
 *            longer-timer arm is inferred from `vaGetMissionDef(0)->+9540`, which the
 *            hand-off records as a *player* record despite the function's name.
 *
 * ## THE ROW CURSOR IS INCREMENTED FIRST AND THEN CLAMPED TO A PLAYER-COUNT LIMIT
 *
 *     lw    $3,424($8) / addiu $3,$3,1 / sw $3,424($8)     ; published immediately
 *     lw    $2,0($7) / slti $2,$2,3
 *     beqz  $2,three_or_more
 *     slti  $2,$3,4 / bnez $2,done / sw $2,424($8)         ; 1-2 players: cap 3
 *   three_or_more:
 *     slti  $2,$3,3 / bnez $2,done / sw $2,424($8)         ; 3+ players:  cap 2
 *
 * The incremented value is stored **before** the clamp is even evaluated, so a reader
 * between the two stores sees an out-of-range cursor. And the cap depends on the live
 * player count, which is read through a **double indirection** (`**0x2412a0`).
 *
 * ## THE PLAYER-COUNT POINTER IS BUILT TWO DIFFERENT WAYS IN ONE FUNCTION
 *
 *     lui $7,0x24 / lw $7,4768($7)      ; absolute, for the clamp
 *     lw  $5,-28320($28)                ; $gp-relative, for the search loop
 *
 * Same pointer, two addressing modes, and both are then dereferenced again. Sixth
 * sighting of that pattern in this cluster.
 *
 * ## THE SEARCH IS A MINIMUM SCAN THAT ENTERS THROUGH ITS OWN TAIL TEST
 *
 *     beqz $0,0x536048         ; unconditional jump INTO the loop's condition
 *     lw   $5,-28320($28)      ; delay slot
 *
 * so the bound is evaluated before the first body. The bound itself is `< 3` for one
 * or two players and `< 2` for three or more -- computed by two `slti`s where the
 * first's result is discarded on the three-or-more path:
 *
 *     bnez $2,0x53605c
 *     slti $2,$4,3             ; delay slot: the 1-2 player bound
 *     slti $2,$4,2             ; the 3+ bound, overwriting it
 *
 * The stride, 20, is materialised in the loop-back branch's delay slot -- so the
 * `mult $2,$4,$2` at the top of each iteration reads a register the *previous*
 * iteration set up.
 *
 * ## THE SCAN SKIPS SLOT 0 ENTIRELY IF ITS TIMER IS NOT POSITIVE
 *
 *     lw   $6,440($8)          ; slot 0's timer, read before the loop
 *     blez $6,allocate
 *
 * `$6` doubles as the running minimum, seeded from slot 0. So slot 0 is never compared
 * against itself, and a non-positive slot 0 means index 0 is taken without looking at
 * the others. `$17` (the chosen index) stays 0 in that case.
 *
 * ## THE `beqzl` MAKES THE INCREMENT CONDITIONAL AND THE FALL-THROUGH DUPLICATES IT
 *
 *     beqzl $2,0x536048
 *     addiu $4,$4,1            ; annulled unless taken
 *     daddu $6,$3,$0 / daddu $17,$4,$0
 *     addiu $4,$4,1            ; the other copy
 *
 * Two `addiu $4,$4,1`, one per arm, exactly one of which runs.
 *
 * ## THE LOCAL PLAYER GETS THREE TIMES THE TIMER
 *
 *   | actor | `+444` | `+440` |
 *   |---|---|---|
 *   | equals `vaGetMissionDef(0)->+9540` | 45 | 180 |
 *   | anything else | 15 | 120 |
 *
 * `$16` is seeded to -1 and only replaced when the record pointer is non-null -- the
 * load is in a `bnezl` delay slot -- so a null record makes every actor "not local".
 *
 * ## THE SLOT ADDRESS IS RECOMPUTED THREE TIMES
 *
 * `$17 * 20 + 0x34f320` is built once per timer arm and once more for the three
 * payload stores, with the `ld` restores of `$16`-`$18` and `$31` interleaved between
 * the third computation and its uses. The payload stores each get their own base copy
 * (`$4`, `$5`, `$3`) as well.
 */
void matchHudPushScoreEvent_Metropolis(int actor, int arg1, int arg2)
{
    char *base = (char *)SE_BASE;
    int cursor = *(int *)(base + SE_ROWCURSOR) + 1;
    int best = 0;
    int timer = *(int *)(base + SE_TIMER);
    int i;
    void *rec;
    int localActor = -1;

    *(int *)(base + SE_ROWCURSOR) = cursor;      /* published before the clamp */
    if (*g_playerCountPtr < 3) {
        if (cursor >= 4) {
            *(int *)(base + SE_ROWCURSOR) = 3;
        }
    } else {
        if (cursor >= 3) {
            *(int *)(base + SE_ROWCURSOR) = 2;
        }
    }

    if (timer > 0) {
        i = 0;
        while (i < ((*g_playerCountPtr < 3) ? 3 : 2)) {
            int v = *(int *)(base + i * SE_STRIDE + SE_TIMER);

            if (v < timer) {
                timer = v;
                best = i;
            }
            i++;
        }
    }

    rec = vaGetMissionDef_Metropolis(0);
    if (rec != 0) {
        localActor = *(int *)((char *)rec + 9540);
    }

    if (actor == localActor) {
        *(int *)(base + best * SE_STRIDE + SE_TIMER2) = 45;
        *(int *)(base + best * SE_STRIDE + SE_TIMER) = 180;
    } else {
        *(int *)(base + best * SE_STRIDE + SE_TIMER2) = 15;
        *(int *)(base + best * SE_STRIDE + SE_TIMER) = 120;
    }

    *(int *)(base + best * SE_STRIDE + SE_ARG0) = actor;
    *(int *)(base + best * SE_STRIDE + SE_ARG1) = arg1;
    *(int *)(base + best * SE_STRIDE + SE_ARG2) = arg2;
}
