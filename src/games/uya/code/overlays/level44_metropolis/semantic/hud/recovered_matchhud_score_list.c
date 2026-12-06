/* Recovered match-HUD score-event list draw callback (Task 18, gui/hud/matchHud
 * cluster -- not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define SE_BASE    0x34f320
#define SE_STRIDE  20
#define SE_ARG0    428
#define SE_ARG1    432
#define SE_TIMER   440
#define SE_TIMER2  444

#define MSGID_TABLE 0x34f494   /* 20-byte stride, word 0 is a message id */

extern int g_hudSuppressOneFrame;      /* 0x248398 */
extern int *g_playerCountPtr;          /* **0x2412a0 */
extern int g_matchHudListMode;         /* 0x2415f0 -- saved and restored around the draw */
extern unsigned char *g_matchHudActorNames; /* 0x2417c0 -- 16 bytes per actor */
extern int g_matchHudEventStrings[];   /* 0x246568 -- gp-7128 */
extern int g_matchHudPseudoStrings[];  /* 0x2465a8 -- gp-7064 */
extern unsigned char g_matchHudListFormat[]; /* 0x2465b8 */

extern void *vaUiMsgStringFunc_Metropolis(int id);                       /* 0x45b988 */
extern int sprintfLike(char *d, const char *f, ...);                     /* 0x120048 */
extern int strlenLike(const char *s);                                    /* 0x120884 */
extern void fontPrintScaled_Metropolis(unsigned int color, const char *t, int len,
                                       float size, float y, float scale); /* 0x4566b0 */
extern int matchHudMapPseudoPlayerIdToLabelIndex_Metropolis(int pseudoId);
extern void matchHudListModeSet_0x4534e8(int mode);
extern void matchHudListModeEnd_0x4534d0(void);
extern void guiListDrawTail_0x4c1548(int a, int b);

/* matchHudDrawScoreEventListCallback_Metropolis  0x535228  764 bytes / 191 instructions
 * name     : TSV name retained.
 * contract : (void) -> int      (always 0)
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x4534e8`/`0x4534d0`/`0x4c1548` are outside this task's scope and named
 *            from call shape. The 20-byte table at `0x34f494` is 56 bytes below the
 *            score-event records and is read only at word 0; whether the two arrays
 *            are related is not established.
 *
 * ## THE LAYOUT IS A FOUR-WAY SPLIT ON PLAYER COUNT, AND THE DEFAULT IS THE 5+ CASE
 *
 *   | players | first row Y | row step | text scale |
 *   |---|---|---|---|
 *   | 1 | 360 | 15 | 1.0f |
 *   | 2 | 162 | 12 | 0.68f |
 *   | 3-4 | 184 | 8 | 0.6f |
 *   | 0, or 5+ | 390 | 15 | 1.0f |
 *
 * The 390/15/1.0 defaults are established before the dispatch and survive on the paths
 * that set nothing, so the "5 or more players" case shares a layout with a count of
 * zero. Each arm's constant lands in a branch delay slot, so reading the arms in
 * isolation attributes `$22 = 15` and `$18 = 360` to the wrong cases.
 *
 * ## THE MODE GLOBAL IS SAVED, CONDITIONALLY CHANGED, AND ALWAYS RESTORED
 *
 *     lw $2,5616($2)           ; 0x2415f0
 *     sw $2,512($29)           ; saved to the frame
 *     ... if playerCount >= 2: jal 0x4534e8 with $4 = 1
 *     ... loop ...
 *     jal 0x4534e8 / lw $4,512($29)      ; restored unconditionally
 *     jal 0x4534d0
 *
 * The setter is called with the *saved* value on the way out even when it was never
 * called on the way in -- so a single-player frame still issues the restore. Two
 * different `lui` bases reach `0x2415f0` on the two paths into the save.
 *
 * ## TWO SLOT GUARDS, AND THE FIRST ONE SKIPS ON *POSITIVE*
 *
 *     lw    $2,444($3)
 *     bgtzl $2,next            ; TIMER2 > 0 -> skip this slot
 *     lw    $3,440($2)
 *     beqz  $3,next            ; TIMER == 0 -> skip
 *
 * `matchHudPushScoreEvent` (batch 22) writes both: 45/180 for the local player, 15/120
 * otherwise. So `+444` counting down to zero is what makes a slot *eligible* to draw,
 * and `+440` still being nonzero is what keeps it alive. A slot is drawn only in the
 * window between them.
 *
 * ## TWO DRAW PATHS, SELECTED BY THE SIGN OF EITHER ARGUMENT
 *
 * Both arguments non-negative: both actor names come from `0x2417c0 + arg * 16`.
 * Either negative: `arg0` is a **pseudo-player id**, run through
 * `matchHudMapPseudoPlayerIdToLabelIndex` (batch 11) to reach a string table at
 * `0x2465a8`, while `arg1` still indexes `0x2417c0`. A map result below zero **returns
 * from the whole callback**, abandoning the remaining slots -- not just this one.
 *
 * The negative path also re-tests `slti $2,$4,-1`, so `arg0 == -1` exactly falls out to
 * the skip rather than being mapped.
 *
 * The two paths then share an identical eight-instruction tail -- `sprintf`, `strlen`,
 * `fontPrintScaled` with the same six lanes -- written out twice.
 *
 * ## `0x90ffffff` IS BUILT `lui`/`ori` DESPITE HAVING ITS TOP BIT SET
 *
 *     lui $4,0x90ff / ori $4,$4,0xffff
 *
 * This does **not** contradict the project's sign-extension rule. That rule is about
 * constants that must be correct as 64-bit values: `lui`/`ori` leaves `$4` sign-extended
 * to `0xffffffff90ffffff`, which is fine because the callee uses only the low 32 bits.
 * The `dli`/`dsll`/`ori` form is required when the *upper* half must be zero -- as in
 * `matchHudDrawTimedTextMessagesCallback`, where `0xb080ffff` is built the long way for
 * the same argument position. Both appear in this cluster; the difference is what the
 * consumer reads, not the bit pattern.
 *
 * ## THE LOOP BOUND IS TWO OR THREE SLOTS, AND THE COUNT IS RE-READ TO DECIDE
 *
 *     lw $3,4768($3) / lw $2,0($3) / slti $2,$2,3
 *     bnez $2,join / addiu $2,$21,60      ; < 3 players: three slots
 *     addiu $2,$21,40                     ; 3+ players:  two slots
 *   join: slt $2,$20,$2 / bnez $2,top
 *
 * Evaluated at the **bottom** of every iteration through the same double indirection
 * the layout dispatch used at the top, so a callee changing the player count mid-list
 * changes how many entries are drawn.
 *
 * Two independent cursors advance by 20 each pass: `$19` into the score-event records
 * at `0x34f320 + 428` and `$20` into a separate 20-byte table at `0x34f494`. Only the
 * bound is on `$20`.
 */
int matchHudDrawScoreEventListCallback_Metropolis(void)
{
    char text[512];
    char *rec = (char *)SE_BASE;
    int *ids = (int *)MSGID_TABLE;
    int y = 390, step = 15;
    float scale = 1.0f;
    int savedMode;
    int i;

    if (g_hudSuppressOneFrame != 0) {
        return 0;
    }

    if (*g_playerCountPtr == 2) {
        y = 162; scale = 0.68000001f; step = 12;
    } else if (*g_playerCountPtr >= 3) {
        if (*g_playerCountPtr < 5) {
            y = 184; scale = 0.60000002f; step = 8;
        }
    } else if (*g_playerCountPtr == 1) {
        y = 360;
    }

    savedMode = g_matchHudListMode;
    if (*g_playerCountPtr >= 2) {
        matchHudListModeSet_0x4534e8(1);
    }

    for (i = 0; ; i++) {
        char *r = rec + i * SE_STRIDE;
        int arg0, arg1;

        if (*(int *)(r + SE_TIMER2) <= 0 && *(int *)(r + SE_TIMER) != 0) {
            arg1 = *(int *)(r + SE_ARG1);
            arg0 = *(int *)(r + SE_ARG0);

            if (arg1 >= 0 && arg0 >= 0) {
                void *msg = vaUiMsgStringFunc_Metropolis(
                    g_matchHudEventStrings[ids[i * 5]]);

                sprintfLike(text, (const char *)g_matchHudListFormat,
                            g_matchHudActorNames + arg0 * 16, msg,
                            g_matchHudActorNames + arg1 * 16);
                fontPrintScaled_Metropolis(0x90ffffffu, text, strlenLike(text),
                                           15.0f, (float)y, scale);
                y += step;
            } else if (arg0 < -1) {
                int label = matchHudMapPseudoPlayerIdToLabelIndex_Metropolis(arg0);
                void *name, *msg;

                if (label < 0) {
                    return 0;              /* abandons the whole list */
                }
                name = vaUiMsgStringFunc_Metropolis(g_matchHudPseudoStrings[label]);
                msg = vaUiMsgStringFunc_Metropolis(g_matchHudEventStrings[ids[i * 5]]);
                sprintfLike(text, (const char *)g_matchHudListFormat, name, msg,
                            g_matchHudActorNames + arg1 * 16);
                fontPrintScaled_Metropolis(0x90ffffffu, text, strlenLike(text),
                                           15.0f, (float)y, scale);
                y += step;
            }
        }
        if (i + 1 >= ((*g_playerCountPtr < 3) ? 3 : 2)) {
            break;
        }
    }

    matchHudListModeSet_0x4534e8(savedMode);
    matchHudListModeEnd_0x4534d0();
    guiListDrawTail_0x4c1548(71, 0x0005340b);
    return 0;
}
