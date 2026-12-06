/* Player roster HUD (Task 17, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern const char *matchHudGetEndStateActorLabelString_Metropolis(int team,
                                                                 int k);   /* 0x531d88 */

extern unsigned char *g_effectControllerGameState;   /* 0x2417c0 -- pointer */
extern void          *g_rosterPlayerPtrs_Metropolis[8];  /* 0x2494a0 */

/* Three parallel per-player tables based at 0x34f2e0, walked with three
 * separate cursors at strides 1, 4 and 2 -- so they are distinct arrays that
 * happen to share a neighbourhood, not one record type.
 */
extern unsigned char g_rosterFlagByte_Metropolis[8];     /* 0x34f328, stride 1 */
extern short         g_rosterScorePair_Metropolis[8][2]; /* 0x34f2f8, stride 4 */
extern short         g_rosterPenalty_Metropolis[8];      /* 0x34f478, stride 2 */

/* 28-byte roster row, built by this function and consumed by the renderer. */
typedef struct UiRosterRow_Metropolis {
    void *player;   /* +0   &gameState[i*16] */
    int   score;    /* +4 */
    int   deaths;   /* +8 */
    int   diff;     /* +12  score - deaths, and the linked-list sort key */
    int   index;    /* +16  the player slot this row came from */
    int   team;     /* +20 */
    struct UiRosterRow_Metropolis *next;  /* +24  per-team list link */
} UiRosterRow_Metropolis;

/* 24-byte team slot. */
typedef struct {
    const char *label;              /* +0 */
    int         score;              /* +4   sum over the team */
    int         deaths;             /* +8   sum over the team */
    int         diff;               /* +12 */
    int         teamId;             /* +16  -1 until claimed */
    UiRosterRow_Metropolis *head;   /* +20  descending-by-diff list */
} UiRosterTeam_Metropolis;

/* ==========================================================================
 * uiBuildPlayerRosterRows_Metropolis  0x4a3b80  996 bytes / 249 words
 * proposed: name retained == TSV_symbol 0x4a3b80
 * contract: (UiRosterTeam_Metropolis *teams, UiRosterRow_Metropolis *rows) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 249 of 249 words)
 *
 * ---------------------------------------------------------------------------
 * A CORRECTION TO WHAT I WROTE ABOUT `sq` IN BATCH 57.
 *
 * I recorded that `uiBuildPauseMenuChrome`'s `sq`/`lq` prologue means that
 * translation unit was compiled with different flags.  That was stated too
 * strongly.  THIS function saves its callee-saved registers with `sd` and then
 * spills `$7`..`$10` with `sq` around the call at 0x4a3d08:
 *
 *     4a3cf8:  sq $7,48($29)   ...   4a3d34:  lq $7,48($29)
 *
 * So `sq` is ordinary output for a spill that must preserve 128 bits, and its
 * presence alone does not imply a flag difference.  What is still unexplained
 * about 0x4abbf8 is that it uses `sq` for the PROLOGUE saves of callee-saved
 * registers while every neighbour uses `sd` -- that remains worth establishing
 * before attempting a byte match there, but "different flags" is a hypothesis,
 * not a finding.  The batch 57 note has been amended.
 * ---------------------------------------------------------------------------
 * THREE PARALLEL TABLES, THREE CURSORS, THREE STRIDES.
 *
 * The loop advances `$10` by 1, `$8` by 4 and `$12` by 2 per iteration, all
 * from bases a few hundred bytes apart.  Different strides over the same index
 * mean these are separate arrays, not fields of one record -- a single record
 * type would give one cursor and one stride.
 * ---------------------------------------------------------------------------
 * TWO SORTS, NEITHER OF THEM THE SAME KIND.
 *
 * Rows are bucketed into per-team singly-linked lists kept in descending
 * `diff` order, inserted by walking `next` (+24).  Then the TEAM array is
 * insertion-sorted in place, descending by `score` with ties broken ascending
 * by `deaths`:
 *
 *     4a3ec0:  slt $2,$3,$5     ; prev.score < key.score  -> shift
 *     4a3ecc:  bne $3,$5,...    ; scores differ           -> stop
 *     4a3ed8:  slt $2,$2,$3     ; key.deaths < prev.deaths-> shift
 *
 * The tie-break runs the OPPOSITE direction from the primary key.  Writing
 * both descending is the obvious slip and reorders equal-score teams.
 * ---------------------------------------------------------------------------
 *
 * The 24-byte moves are `ldl`/`ldr` + `sdl`/`sdr` triples -- GCC expanding a
 * struct copy whose alignment it cannot prove, the standing non-tell, here
 * three times in one function (load key, shift down, store key).
 *
 * The per-player enable test is `beqzl`, so the `sw $0,20($7)` that clears the
 * team head runs ONLY for absent players; present players reach the same store
 * by falling through to 0x4a3c70.  Two stores of the same zero to the same
 * field on two paths.
 *
 * Returns the number of teams that received at least one row.
 */
int uiBuildPlayerRosterRows_Metropolis(UiRosterTeam_Metropolis *teams,
                                       UiRosterRow_Metropolis *rows)
{
    UiRosterRow_Metropolis  *row, *cur, *prev;
    UiRosterTeam_Metropolis *slot;
    UiRosterTeam_Metropolis  key;
    unsigned char *state;
    int  useFlagByte;
    int  i, t, nRows, nTeams, j;

    state       = g_effectControllerGameState;
    useFlagByte = 0;
    if (state != 0)
        useFlagByte = (*(int *)(state + 384) == 1);

    row   = rows;
    nRows = 0;
    for (i = 0; i < 8; i++) {
        if (g_rosterPlayerPtrs_Metropolis[i] != 0) {
            row->player = state + i * 16;
            row->next   = 0;
            if (useFlagByte) {
                row->deaths = g_rosterFlagByte_Metropolis[i];
                row->score  = g_rosterFlagByte_Metropolis[i];
            } else {
                row->deaths = g_rosterScorePair_Metropolis[i][1];
                row->score  = g_rosterScorePair_Metropolis[i][0]
                            - g_rosterPenalty_Metropolis[i];
            }
            row->index = i;
            nRows++;
            row->team = *(int *)((char *)g_rosterPlayerPtrs_Metropolis[i] + 9544);
            row->diff = row->score - row->deaths;
            row++;
        }
        teams[i].head   = 0;
        teams[i].teamId = -1;
    }

    nTeams = 0;
    for (t = 0; t < 8; t++) {
        for (j = 0; j < nRows; j++) {
            UiRosterRow_Metropolis *r = &rows[j];

            if (r->team != t)
                continue;

            slot = &teams[nTeams];
            if (slot->head == 0) {
                slot->label  = matchHudGetEndStateActorLabelString_Metropolis(t, 0);
                slot->head   = r;
                slot->deaths = r->deaths;
                slot->score  = r->score;
                slot->teamId = t;
                slot->diff   = r->diff;
                continue;
            }

            slot->deaths += r->deaths;
            slot->score  += r->score;

            cur = slot->head;
            if (cur->diff < r->diff) {
                r->next    = cur;
                slot->head = r;
                continue;
            }
            prev = cur;
            while (prev->next != 0 && prev->next->diff >= r->diff)
                prev = prev->next;
            r->next    = prev->next;
            prev->next = r;
        }
        if (teams[nTeams].head != 0)
            nTeams++;                 /* movn on the head pointer */
    }

    /* Insertion sort: descending by score, ties ASCENDING by deaths. */
    for (i = 1; i < nTeams; i++) {
        key = teams[i];               /* ldl/ldr + sdl/sdr, 24 bytes */
        j   = i;
        while (j > 0
               && (teams[j - 1].score < key.score
                   || (teams[j - 1].score == key.score
                       && key.deaths < teams[j - 1].deaths))) {
            teams[j] = teams[j - 1];
            j--;
        }
        if (j != i)
            teams[j] = key;
    }

    return nTeams;
}

extern void  uiMenuLifecycleNoop_Metropolis(int a);                        /* 0x4d4e70 */
extern int   vaCreateWidgetFrameContainer_Metropolis(int id);              /* 0x4d6c88 */
extern int   uiEnsureFrameWidget30_Metropolis(int id);                     /* 0x49bf58 */
extern int   uiEnsureTextWidget64_Metropolis(int id);                      /* 0x49dec8 */
extern void  vaWidgetSetFrameContainerFlags_Metropolis(int id, int a, int b);/* 0x4d54a8 */
extern void  vaWidgetSetText_Metropolis(int id, const char *text);         /* 0x4d58e0 */
extern void  vaWidgetSetColor_Metropolis(int id, unsigned int rgba);       /* 0x4d59c0 */
extern void  vaWidgetSetPosition_Metropolis(int id, float x, float y);     /* 0x4d4e78 */
extern void  vaAddFrameToContainer_Metropolis(int container, int frame);   /* 0x4d60d8 */
extern void  vaSetLayerInActiveGroup_Metropolis(int layer, int id);        /* 0x4d5ed0 */
extern void  uiSetMenuHandleState_Metropolis(void *handle, int state);     /* 0x4d4a28 */
extern void  uiHidePlayerRosterHud_Metropolis(void);                       /* 0x4a3448 */
extern const char *vaUiMsgStringFunc_Metropolis(int messageId);            /* 0x45b988 */

extern unsigned char g_uiRosterHudActive_Metropolis;   /* 0x243a64, gp-18140 */

/* ==========================================================================
 * uiEnterPlayerRosterHud_Metropolis  0x4a36d0  1200 bytes / 300 words
 * proposed: name retained == TSV_symbol 0x4a36d0
 * contract: (void *menuHandle) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 300 of 300 words)
 *
 * ---------------------------------------------------------------------------
 * THREE HEADER COLUMNS STRAIGHT-LINE, FORTY-EIGHT CELLS IN A LOOP.
 *
 * Widgets 0x60005, 0x60006 and 0x60007 get the same six calls each, but with
 * different message ids (4914, 4918, 4919) and different x positions (0.28,
 * 0.62, 0.83), so they are written out.  Widgets 0x60008..0x60037 get five
 * calls each with NOTHING varying but the id, and those ARE a loop -- one
 * body, three id bases (+8, +0x18, +0x28), sixteen iterations.
 *
 * So this function contains both shapes side by side, and the backward branch
 * at 0x4a3a60 is the only thing that distinguishes them.  The standing test,
 * with both answers visible in one function.
 * ---------------------------------------------------------------------------
 *
 * The loop counter increments in the DELAY SLOT of the `jal` that opens the
 * third block (0x4a3a08), i.e. in the middle of the iteration, not at the end.
 * Nothing downstream in the body reads it, so the placement is free -- but it
 * is not where a reader expects to find it.
 *
 * The three cell columns are parented to three different containers (0x60002,
 * 0x60003, 0x60004) which are themselves added to 0x60000 only at the very
 * end, after the footer.
 *
 * `uiMenuLifecycleNoop` is called with 1 at entry and 0 at exit -- a bracket
 * around the whole construction.
 */
void uiEnterPlayerRosterHud_Metropolis(void *menuHandle)
{
    int i, id;

    g_uiRosterHudActive_Metropolis = 1;
    uiMenuLifecycleNoop_Metropolis(1);

    vaCreateWidgetFrameContainer_Metropolis(0x60000);
    uiEnsureFrameWidget30_Metropolis(0x60001);
    uiEnsureFrameWidget30_Metropolis(0x60002);
    uiEnsureFrameWidget30_Metropolis(0x60003);
    uiEnsureFrameWidget30_Metropolis(0x60004);

    uiEnsureTextWidget64_Metropolis(0x60005);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60005, 1, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60005, 64, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60005, 8192, 1);
    vaWidgetSetText_Metropolis(0x60005, vaUiMsgStringFunc_Metropolis(4914));
    vaWidgetSetColor_Metropolis(0x60005, 0x8066ccffu);
    vaWidgetSetPosition_Metropolis(0x60005, 0.28f, 0.25f);
    vaAddFrameToContainer_Metropolis(0x60001, 0x60005);

    uiEnsureTextWidget64_Metropolis(0x60006);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60006, 1, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60006, 64, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60006, 8192, 1);
    vaWidgetSetText_Metropolis(0x60006, vaUiMsgStringFunc_Metropolis(4918));
    vaWidgetSetColor_Metropolis(0x60006, 0x8066ccffu);
    vaWidgetSetPosition_Metropolis(0x60006, 0.62f, 0.25f);
    vaAddFrameToContainer_Metropolis(0x60001, 0x60006);

    uiEnsureTextWidget64_Metropolis(0x60007);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60007, 1, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60007, 64, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60007, 8192, 1);
    vaWidgetSetText_Metropolis(0x60007, vaUiMsgStringFunc_Metropolis(4919));
    vaWidgetSetColor_Metropolis(0x60007, 0x8066ccffu);
    vaWidgetSetPosition_Metropolis(0x60007, 0.83f, 0.25f);
    vaAddFrameToContainer_Metropolis(0x60001, 0x60007);

    for (i = 0; i < 16; i++) {
        id = 0x60008 + i;
        uiEnsureTextWidget64_Metropolis(id);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 64, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 8192, 1);
        vaWidgetSetColor_Metropolis(id, 0x8066ccffu);
        vaAddFrameToContainer_Metropolis(0x60002, id);

        id = 0x60018 + i;
        uiEnsureTextWidget64_Metropolis(id);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 64, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 8192, 1);
        vaWidgetSetColor_Metropolis(id, 0x8066ccffu);
        vaAddFrameToContainer_Metropolis(0x60003, id);

        id = 0x60028 + i;
        uiEnsureTextWidget64_Metropolis(id);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 64, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 8192, 1);
        vaWidgetSetColor_Metropolis(id, 0x8066ccffu);
        vaAddFrameToContainer_Metropolis(0x60004, id);
    }

    uiEnsureTextWidget64_Metropolis(0x60038);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60038, 1, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60038, 64, 1);
    vaWidgetSetText_Metropolis(0x60038, vaUiMsgStringFunc_Metropolis(4773));
    vaWidgetSetColor_Metropolis(0x60038, 0x8066ccffu);
    vaWidgetSetPosition_Metropolis(0x60038, 0.5f, 0.84380f);  /* 0x3f580347 */
    vaAddFrameToContainer_Metropolis(0x60001, 0x60038);

    vaAddFrameToContainer_Metropolis(0x60000, 0x60001);
    vaAddFrameToContainer_Metropolis(0x60000, 0x60002);
    vaAddFrameToContainer_Metropolis(0x60000, 0x60003);
    vaAddFrameToContainer_Metropolis(0x60000, 0x60004);

    vaSetLayerInActiveGroup_Metropolis(24, 0x60000);
    uiSetMenuHandleState_Metropolis(menuHandle, 1);
    uiHidePlayerRosterHud_Metropolis();
    uiMenuLifecycleNoop_Metropolis(0);
}

extern void *uiGetPlayerRosterHudHandle_Metropolis(int group);             /* 0x4a4980 */
extern int   uiGetMenuHandleState_Metropolis(void *handle);                /* 0x4d4a20 */
extern void *vaGetMissionDef_Metropolis(int group);                        /* 0x4dfbe8 */
extern int   uiGetActiveGroupIndex_Metropolis(void);                       /* 0x4d5e90 */
extern unsigned int matchHudGetPackedPlayerColor_Metropolis(int teamId);   /* 0x531d38 */
extern void  vaWidgetSetScale_Metropolis(int id, float w, float h);        /* 0x4d5d40 */
extern int   sprintfLike(char *dst, const char *format, ...);              /* 0x120048 */
extern int   metropolisBaseCall_001321c8(float v);   /* 0x1321c8, base ELF, unnamed */
extern int  *g_activeCameraCount;                    /* pointer at 0x2412a0 */

extern int           g_uiRosterHudHoldTicks_Metropolis[4]; /* 0x243a50, gp-18160 */
extern unsigned char g_uiRosterHudHidden_Metropolis[4];    /* 0x243a60, gp-18144 */
extern unsigned char g_uiRosterFooterEnabled_Metropolis[]; /* 0x248b60 */
extern unsigned char g_obfuscationTable_Metropolis[];      /* 0x3b6fe0 */
extern char          g_uiRosterScratchA_Metropolis[];      /* 0x2b2270, stride 10 */
extern char          g_uiRosterScratchB_Metropolis[];      /* 0x2b2310, stride 10 */
extern char          g_uiRosterFooterText_Metropolis[];    /* 0x2b2170, stride 64 by group */

/* ==========================================================================
 * uiUpdatePlayerRosterHud_Metropolis  0x4a3f68  2548 bytes / 637 words
 * proposed: name retained == TSV_symbol 0x4a3f68
 * contract: (void) -> void
 * confidence: medium-high -- see the caveat on the obfuscated read
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 637 of 637 words)
 *
 * ---------------------------------------------------------------------------
 * AN OBFUSCATED-STORAGE READ, EXPANDED INLINE THREE TIMES.
 *
 * Two mission-def fields (+6628 and +796) are not stored as plain values.
 * Reading one costs eight table lookups and an XOR fold:
 *
 *     4a41c8:  addu  $3,$7,$5          ; $7 = (&field - *field) & 7
 *     4a41cc:  andi  $3,$3,0x7
 *     4a41d0:  addiu $5,$5,3           ; step 3 here, 5 at the other site
 *     4a41d4:  sll   $2,$3,0x8
 *     4a41dc:  subu  $2,$2,$3          ; ($3 << 8) - $3  ==  $3 * 255
 *     4a41e0:  addu  $2,$8,$2          ; $8 = *field + 1
 *     4a41e4:  addu  $2,$2,$11         ; table at 0x3b6fe0
 *     4a41e8:  lbu   $3,0($2)
 *
 * -- eight bytes gathered at a stride of 255 from rows selected by
 * `(base + step*k) & 7`, where `base` is derived from the FIELD'S OWN ADDRESS.
 * The eight bytes are then read back as two words, XOR-folded against that
 * same address, and for the +796 field put through
 *
 *     hi = v >> 16;  v ^= hi;  v = (v << 16) + 1;  result = hi / v;
 *
 * This is anti-tamper storage: the value depends on where it lives, so moving
 * the field breaks it.  **The algebra must be preserved exactly** -- every
 * step, including the `(x << 8) - x` spelling of `x * 255` and the `divu`
 * whose divisor is derived from its own dividend.
 *
 * The step differs between the two fields (5 for +6628, 3 for +796) and both
 * are coprime with 8, so each pass visits all eight rows in a different order.
 * Both site expansions are inline in the image -- almost certainly a macro in
 * the source, since a function would not have been expanded three times with
 * different constants.  Written out three times here for the same reason.
 *
 * **Confidence caveat**: the arithmetic is transcribed with certainty; what
 * the recovered numbers MEAN is not established.  The +796 value is compared
 * as a signed short and, when positive, divided by 60.0f and formatted with
 * `"%.1f %s"` against message 4797 -- consistent with a duration in seconds,
 * but that reading is inference, not evidence.
 * ---------------------------------------------------------------------------
 * THE +796 FIELD IS DECODED TWICE.
 *
 * Site B (0x4a41c8) decodes it to test the sign; site C (0x4a42c8) decodes it
 * again, identically, to use the value.  Nothing between them changes it.  The
 * duplication is in the image and both expansions must be present.
 * ---------------------------------------------------------------------------
 * THE $17 TRAP, THIRD SIGHTING IN THIS CLUSTER.
 *
 *     4a4010:  addiu $2,$0,1
 *     4a4014:  bnel  $17,$2,...        ; return unless the handle state is 1
 *     ...
 *     4a4080:  bne   $3,$17,0x4a40b8   ; mode == $17, i.e. mode == 1
 *
 * The second comparison is against the menu-state register, not a fresh
 * constant.  It reads as "mode equals the state", and the state is 1 on every
 * path that reaches it.  Same shape as `uiUpdatePlayerPauseOptionsMenu`.
 * ---------------------------------------------------------------------------
 *
 * The hold counter and the hidden flag are per-group arrays four entries wide;
 * the counter decrements every frame and the hide fires on the frame it would
 * have gone negative.
 *
 * Rows are emitted into three widget columns (0x60008, 0x60018, 0x60028) with
 * a shared running index, so a team header and its player rows consume the
 * same id space.  Whatever is left of the sixteen rows is hidden at the end.
 *
 * The two scratch string buffers advance by 10 bytes per emitted row, and the
 * cursor into the first is kept on the stack while the second is recomputed
 * from `$30` -- two ways of walking the same stride, in one loop.
 */
void uiUpdatePlayerRosterHud_Metropolis(void)
{
    UiRosterTeam_Metropolis  teams[8];
    UiRosterRow_Metropolis   rows[8];
    unsigned char            buf[8];
    UiRosterRow_Metropolis  *row;
    unsigned char *field;
    void  *def;
    char  *cursor;
    unsigned int base7, seed, w0, w1, hi;
    unsigned int color;
    float  y, pitch, rowStep, indent, scale;
    int    group, state, mode, nTeams, t, r, k, idx, secs;

    group = uiGetActiveGroupIndex_Metropolis();
    if (g_uiRosterHudHoldTicks_Metropolis[group] != 0) {
        g_uiRosterHudHoldTicks_Metropolis[group]--;
    } else {
        uiHidePlayerRosterHud_Metropolis();
        g_uiRosterHudHidden_Metropolis[group] = 1;
    }
    if (g_uiRosterHudHidden_Metropolis[group] != 0)
        return;

    state = uiGetMenuHandleState_Metropolis(
                uiGetPlayerRosterHudHandle_Metropolis(group));
    if (state != 1)
        return;

    def = vaGetMissionDef_Metropolis(group);

    if (g_effectControllerGameState != 0) {
        mode = *(int *)(g_effectControllerGameState + 384);
        if (mode == 2) {
            vaWidgetSetText_Metropolis(0x60006, vaUiMsgStringFunc_Metropolis(4918));
            vaWidgetSetText_Metropolis(0x60007, vaUiMsgStringFunc_Metropolis(4919));
        } else if (mode == state) {          /* state is 1 here */
            vaWidgetSetText_Metropolis(0x60006, vaUiMsgStringFunc_Metropolis(7027));
            vaWidgetSetText_Metropolis(0x60007, vaUiMsgStringFunc_Metropolis(7028));
        }
    }

    if (g_uiRosterFooterEnabled_Metropolis[group] == 0) {
        vaWidgetSetFrameContainerFlags_Metropolis(0x60038, 1, 0);
    } else {
        /* ---- obfuscated read of def[+6628], step 5 ---- */
        field = (unsigned char *)def + 6628;
        w1 = 0;
        if (*field != 0) {
            seed  = *field + 1;
            base7 = ((unsigned int)field - *field) & 7;
            for (k = 0; k < 8; k++) {
                idx = (base7 + 5 * k) & 7;
                buf[k] = g_obfuscationTable_Metropolis[seed + (idx << 8) - idx];
            }
            w0 = ((unsigned int *)buf)[0] ^ (unsigned int)field;
            w1 = ((unsigned int *)buf)[1] ^ w0;
            ((unsigned int *)buf)[0] = w0;
            ((unsigned int *)buf)[1] = w1;
        }

        if ((w1 ^ 0x90) != 0) {
            vaWidgetSetFrameContainerFlags_Metropolis(0x60038, 1, 0);
        } else {
            vaWidgetSetFrameContainerFlags_Metropolis(0x60038, 1, 1);

            /* ---- obfuscated read of def[+796], step 3 -- SITE B ---- */
            field = (unsigned char *)def + 796;
            secs  = 0;
            if (*field != 0) {
                seed  = *field + 1;
                base7 = ((unsigned int)field - *field) & 7;
                for (k = 0; k < 8; k++) {
                    idx = (base7 + 3 * k) & 7;
                    buf[k] = g_obfuscationTable_Metropolis[seed + (idx << 8) - idx];
                }
                w0 = ((unsigned int *)buf)[0] ^ (unsigned int)field;
                w1 = ((unsigned int *)buf)[1] ^ w0;
                ((unsigned int *)buf)[0] = w0;
                hi = w1 >> 16;
                w1 = (w1 ^ hi);
                w1 = (w1 << 16) + 1;
                ((unsigned int *)buf)[1] = hi / w1;
                secs = (unsigned short)((unsigned int *)buf)[1];
            }

            if ((short)secs > 0) {
                /* ---- the SAME read again -- SITE C ---- */
                field = (unsigned char *)def + 796;
                secs  = 0;
                if (*field != 0) {
                    seed  = *field + 1;
                    base7 = ((unsigned int)field - *field) & 7;
                    for (k = 0; k < 8; k++) {
                        idx = (base7 + 3 * k) & 7;
                        buf[k] = g_obfuscationTable_Metropolis[seed + (idx << 8) - idx];
                    }
                    w0 = ((unsigned int *)buf)[0] ^ (unsigned int)field;
                    w1 = ((unsigned int *)buf)[1] ^ w0;
                    ((unsigned int *)buf)[0] = w0;
                    hi = w1 >> 16;
                    w1 = (w1 ^ hi);
                    w1 = (w1 << 16) + 1;
                    ((unsigned int *)buf)[1] = hi / w1;
                    secs = (unsigned short)((unsigned int *)buf)[1];
                }
                cursor = &g_uiRosterFooterText_Metropolis[group * 64];
                sprintfLike(cursor, "%.1f %s",
                            metropolisBaseCall_001321c8((float)(short)secs / 60.0f),
                            vaUiMsgStringFunc_Metropolis(4797));
                vaWidgetSetText_Metropolis(0x60038, cursor);
            } else {
                vaWidgetSetText_Metropolis(0x60038,
                                           vaUiMsgStringFunc_Metropolis(4773));
            }

            if (*g_activeCameraCount >= 3)      scale = 0.6f;
            else if (*g_activeCameraCount >= 2) scale = 0.8f;
            else                                scale = 1.0f;
            vaWidgetSetScale_Metropolis(0x60038, scale, scale);
        }
    }

    pitch  = 0.25f;
    rowStep = 0.06f;
    indent  = 0.0f;
    vaWidgetSetPosition_Metropolis(0x60005, 0.28f, 0.25f);
    vaWidgetSetPosition_Metropolis(0x60006, 0.62f, 0.25f);
    vaWidgetSetPosition_Metropolis(0x60007, 0.83f, 0.25f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60005, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60006, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x60007, 1, 1);

    nTeams = uiBuildPlayerRosterRows_Metropolis(teams, rows);

    if (*(char *)(g_effectControllerGameState + 413) != 0)
        indent = 0.13f;

    r = 0;
    for (t = 0; t < nTeams; t++) {
        if (*(char *)(g_effectControllerGameState + 413) != 0) {
            y = rowStep + pitch;
            sprintfLike(&g_uiRosterScratchA_Metropolis[r * 10], "%d", teams[t].score);
            sprintfLike(&g_uiRosterScratchB_Metropolis[r * 10], "%d", teams[t].deaths);
            vaWidgetSetText_Metropolis(0x60008 + r, teams[t].label);
            vaWidgetSetText_Metropolis(0x60018 + r,
                                       &g_uiRosterScratchA_Metropolis[r * 10]);
            vaWidgetSetText_Metropolis(0x60028 + r,
                                       &g_uiRosterScratchB_Metropolis[r * 10]);
            vaWidgetSetFrameContainerFlags_Metropolis(0x60008 + r, 512, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x60008 + r, 1024, 0);
            vaWidgetSetPosition_Metropolis(0x60008 + r, 0.28f - indent, y);
            vaWidgetSetPosition_Metropolis(0x60018 + r, 0.62f, y);
            vaWidgetSetPosition_Metropolis(0x60028 + r, 0.83f, y);
            vaWidgetSetFrameContainerFlags_Metropolis(0x60008 + r, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x60018 + r, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x60028 + r, 1, 1);
            color = matchHudGetPackedPlayerColor_Metropolis(teams[t].teamId);
            vaWidgetSetColor_Metropolis(0x60008 + r, color);
            vaWidgetSetColor_Metropolis(0x60018 + r, color);
            vaWidgetSetColor_Metropolis(0x60028 + r, color);
            rowStep += 0.04f;
            r++;
        }

        for (row = teams[t].head; row != 0; row = row->next) {
            y = rowStep + pitch;
            sprintfLike(&g_uiRosterScratchA_Metropolis[r * 10], "%d", row->score);
            sprintfLike(&g_uiRosterScratchB_Metropolis[r * 10], "%d", row->deaths);
            vaWidgetSetText_Metropolis(0x60008 + r, (const char *)row->player);
            vaWidgetSetText_Metropolis(0x60018 + r,
                                       &g_uiRosterScratchA_Metropolis[r * 10]);
            vaWidgetSetText_Metropolis(0x60028 + r,
                                       &g_uiRosterScratchB_Metropolis[r * 10]);
            vaWidgetSetPosition_Metropolis(0x60008 + r, 0.28f, y);
            vaWidgetSetPosition_Metropolis(0x60018 + r, 0.62f, y);
            vaWidgetSetPosition_Metropolis(0x60028 + r, 0.83f, y);
            vaWidgetSetFrameContainerFlags_Metropolis(0x60008 + r, 512, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x60008 + r, 1024, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x60008 + r, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x60018 + r, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x60028 + r, 1, 1);

            if (row->team == *(int *)((char *)def + 9540)) {
                vaWidgetSetColor_Metropolis(0x60008 + r, 0x8000ff00u);
                vaWidgetSetColor_Metropolis(0x60018 + r, 0x8000ff00u);
                vaWidgetSetColor_Metropolis(0x60028 + r, 0x8000ff00u);
            } else {
                vaWidgetSetColor_Metropolis(0x60008 + r, 0x8066ccffu);
                vaWidgetSetColor_Metropolis(0x60018 + r, 0x8066ccffu);
                vaWidgetSetColor_Metropolis(0x60028 + r, 0x8066ccffu);
            }
            rowStep += 0.04f;
            r++;
        }
    }

    for (; r < 16; r++) {
        vaWidgetSetFrameContainerFlags_Metropolis(0x60008 + r, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60018 + r, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x60028 + r, 1, 0);
    }
}

/* --------------------------------------------------------------------------
 * The quick-select wheel's slot fields.  These names come from the gui/hud
 * cluster's `hud/recovered_notify_quickselect_wheel.c`, which owns the same
 * 144-byte slot record; SL_X/SL_Y/SL_WIDTH/SL_HEIGHT/SL_ALIGN are new here and
 * are named by OFFSET, not by the register they arrive in.
 */
#define SLOT_BASE    0x3b6310
#define SLOT_STRIDE  144
#define SL_X       80    /* int  -- anchor x, before alignment resolve */
#define SL_Y       84    /* int  -- anchor y */
#define SL_WIDTH   88    /* int  -- also this function's return value */
#define SL_HEIGHT  92    /* int */
#define SL_ALIGN   96    /* flag word; byte 96 is its low byte */
#define SL_HOLD   112    /* byte -- confirm countdown */
#define SL_REPEAT 113    /* byte -- frames the selection has been unchanged */
#define SL_SEL    116    /* int  -- selected item index, -1 = none */

/* The 28-byte quick-select item record (same file). */
#define IT_ENABLED  0
#define IT_ACTION  24

/* The item array for one player, recomputed at every use exactly as retail does
 * it.  Copied verbatim from the hud cluster so the two readings cannot drift.
 */
#define QS_ITEMS(p) \
    ((char *)((void **)g_hudNotifyPromptTable[(p)])[g_quickSelectItemSelector[(p)]])

extern int    g_quickSelectItemSelector[];   /* 0x2466a0 -- gp-6816, one word/player */
extern void  *g_hudNotifyPromptTable[];      /* 0x2483c8 -- one word/player */
extern int    g_quickSelectItemCount;        /* 0x2483c0 -- int */
extern unsigned char g_weaponClasses[];      /* 0x3ba090 -- 128-byte entries */
extern unsigned char g_missionDefGateTable[];/* 0x3a18a0 -- 28-byte records */
extern unsigned char g_obfStoreB[];          /* 0x3a1200 -- stride 209 */
extern unsigned char g_obfStoreE[];          /* 0x3b9b40 -- stride 129 */
extern void  *g_guiMissionDefBlock;          /* 0x242bd0 -- gp-21872 */
extern int    g_localPlayerIndex_Metropolis; /* 0x241298 */

/* The wheel's split-screen layout words.  Named by ADDRESS -- nothing in the
 * function tells us what they mean beyond which coordinate they land in.  The
 * value after each `=` is what the shipped image holds (read with rd.py).
 */
extern int   g_qsWord_2466cc;   /* =      0   name x, 2 players  */
extern int   g_qsWord_2466d0;   /* =    -85   name y, 2 players  */
extern int   g_qsWord_2466d4;   /* =    -50   name x, 3+ players */
extern int   g_qsWord_2466d8;   /* =    -67   name y, 3+ players */
extern char  g_qsFmtDecimal[];  /* 0x2466e0 = "%d" */
extern int   g_qsWord_2466e4;   /* =   -110 */
extern int   g_qsWord_2466e8;   /* =   -117 */
extern int   g_qsWord_2466ec;   /* =    -90 */
extern int   g_qsWord_2466f0;   /* =    -97 */
extern int   g_qsWord_2466f4;   /* =    -50 */
extern int   g_qsWord_2466f8;   /* =    -50 */
extern int   g_qsWord_246700;   /* =     19   ammo-count box left  */
extern int   g_qsWord_246704;   /* =     -1   ammo-count box top   */
extern int   g_qsWord_246708;   /* =    -20   ammo-count box right */
extern int   g_qsWord_24670c;   /* =      1   ammo-count box bottom*/
extern int   g_qsWord_246710;   /* =    -46   ammo bar left   */
extern int   g_qsWord_246714;   /* =    -25   ammo bar top    */
extern int   g_qsWord_246718;   /* =    -46   ammo bar origin */
extern int   g_qsWord_24671c;   /* =    -20   ammo bar bottom */
extern int   g_qsWord_246720;   /* =     40   name fit width, 3+ players */
extern float g_qsFloat_246724;  /* =   0.5f   name size,      3+ players */
extern int   g_qsWord_246728;   /* =     40   name fit width, 2 players  */
extern float g_qsFloat_24672c;  /* =   0.5f   name size,      2 players  */
extern int   g_qsWord_246730;   /* =      0   one-line drop, 3+ players */
extern int   g_qsWord_246734;   /* =      0   one-line drop, 2 players  */

extern void  metropolisRecoveredDirectCall_0045d4a8(void *slot, int *x, int *y);
extern float angleAddWrapPi_Metropolis(float a, float b);                /* 0x452f08 */
extern void  guiPlayerHudBundleSetSpecialIcon_Metropolis(void *bundle, int visible,
                                                         float scalar);  /* 0x4ca3e0 */
extern int   uiPlayerRosterVisibilityStateIsVisible_Metropolis(int player);/* 0x53c488 */
extern int   playerHasWeaponUpgradeBit_Metropolis(void *rec, int weapon); /* 0x50c898 */
extern unsigned int vaColorLerpFunc_Metropolis(float t, unsigned int a,
                                               unsigned int b);          /* 0x453028 */
extern void  fontPrintCenteredFitWidth_Metropolis(int x, int y, unsigned int rgba,
                                                  const char *text, int maxChars,
                                                  int fitWidth, float size);
                                                                         /* 0x456890 */
extern void  renderDrawSolidRect_Metropolis(int top, int bottom, int left,
                                            int right, unsigned int rgba);/* 0x44c990 */
extern void  fontDisableColorEscapes_Metropolis(void);                   /* 0x4560c0 */
extern void  fontEnableColorEscapes_Metropolis(void);                    /* 0x4560a0 */
/* 0x120884 lives in the base executable, so its body is not in this image.  It
 * takes one `char *` and returns a count that is used only as a scan bound and
 * as an emptiness test -- strlen, by use.  Named like the cluster's other base
 * calls so nobody mistakes the identification for a disassembled one.
 */
extern int   strlenLike(const char *s);                                  /* 0x120884 */

/* ==========================================================================
 * uiRenderPlayerRosterCallback_Metropolis  0x53b538  3800 bytes / 950 words
 * proposed: name retained == TSV_symbol 0x53b538
 * contract: (char *slot) -> int          returns *(int *)(slot + SL_WIDTH)
 * confidence: high on structure, medium on the two colour words
 * matchable: yes, with the reservations under RISKS below
 * elisions: 1 marker, 2 words at 0x53be94; verified zero with rd.py -- two
 *           `nop`s ahead of the `div.s` at 0x53be9c.  948 listed + 2 = 950.
 *
 * ---------------------------------------------------------------------------
 * THIS IS NOT A ROSTER FUNCTION.  IT IS THE WEAPON QUICK-SELECT WHEEL.
 *
 * The TSV name says "PlayerRoster" and the only thing in it that touches the
 * roster is `uiPlayerRosterVisibilityStateIsVisible`.  What the body actually
 * does is drive the wheel that `hudNotifyProcessSlotCallback` (0x53ac70, task
 * 18's file) *updates*: same 144-byte slot record, same `SLOT_BASE`/144 exact
 * divide, same `player = index - 8`, same `QS_ITEMS(player)` accessor.  0x53ac70
 * is the input half; this is the draw half.  The name is retained because it is
 * the TSV symbol, but a reader who trusts it will look in the wrong place.
 * ---------------------------------------------------------------------------
 * THE WHEEL ANGLE IS COMPUTED EVERY ITERATION AND THROWN AWAY.
 *
 *     53b708:  add.s $f12,$f20,$f20      ; 2*i
 *     53b70c:  mul.s $f12,$f12,$f23      ; * PI
 *     53b710:  div.s $f12,$f12,$f0       ; / (float)g_quickSelectItemCount
 *     53b714:  jal   0x452f08            ; angleAddWrapPi
 *     53b718:  sub.s $f12,$f12,$f23      ; delay slot: - PI
 *
 * `angleAddWrapPi` is 18 instructions of pure FPU arithmetic -- no loads, no
 * stores, nothing but `$f0`.  I read all of it to be sure.  Its result is never
 * touched again: the next instruction is `lw $3,104($29)`, and the icon call
 * further down passes `$f20` (the loop counter as a float), not `$f0`.  So the
 * whole segment position calculation is dead, in a loop, at eleven instructions
 * a turn.  GCC 3.2 cannot delete it because the callee is not annotated pure.
 *
 * This matters for matching: the C must still contain the call, as a statement
 * whose value is discarded, or the eleven instructions vanish.
 * ---------------------------------------------------------------------------
 * A GUARD THAT CANNOT FAIL, WRITTEN WITH `movz`.
 *
 *     53b8f8:  bgez  $6,0x53b908
 *     53b8fc:  addiu $3,$0,1          ; delay slot, always runs
 *     53b900:  slti  $2,$6,-4
 *     53b904:  movz  $3,$0,$2         ; $3 = 0 when (action < -4) is FALSE
 *     53b908:  beqz  $3,0x53bf18
 *     53b910:  blez  $6,0x53bf18
 *
 * `$3` is zero exactly when `-4 <= action < 0`.  Then `blez` throws away every
 * remaining `action <= 0`, which includes all of that range.  The first test
 * decides nothing.  I have written the C as the surviving `action <= 0` test
 * and left the dead one here rather than inventing a spelling for it: a plain
 * `action > 0` will not emit the `movz`, so whoever attempts the byte match has
 * to find the redundant guard the original author wrote.  I do not know what it
 * was.
 * ---------------------------------------------------------------------------
 * THE `missionDef + 6721` PROBE IS USED HERE.  THE SIBLING SAID IT WAS DEAD.
 *
 * `guiPlayerHudBundleUpdateMissionDef` (0x4ca4a0, task 18) documents three
 * obfuscated decodes and records that the third one -- Store B at
 * `missionDef + 6721`, stride 209, step 3 -- writes its quotient to a frame
 * slot that is overwritten before anything reads it, "twenty-three instructions
 * that compute nothing".  That reading is right about *that* function.
 *
 * In this one the same decode's quotient is consumed:
 *
 *     53be58:  sll  $2,$2,0x10 / sra $2,$2,0x10   ; signed short
 *     53be60:  srav $2,$2,$11                     ; >> action
 *     53be64:  andi $2,$2,0x1
 *     53be70:  lui  $1,0x4040 / mtc1 $1,$f1       ; set -> ammo bar full (3.0)
 *
 * So the probe is a per-weapon bit set: bit `action` of the decoded halfword
 * forces the ammo bar to full.  Two functions, one decode, dead in one and
 * load-bearing in the other.  Neither note is wrong; the pair is the finding.
 *
 * All three of this function's decodes are the sibling's shapes exactly:
 *
 *   | site                                    | table       | stride | step |
 *   |---|---|---|---|
 *   | `missionDef + action + 6738` (ammo)     | `0x3a1200`  | 209    | 3    |
 *   | `missionDef + action + 6754` (bar)      | `0x3b9b40`  | 129    | 3    |
 *   | `missionDef + 6721` (probe)             | `0x3a1200`  | 209    | 3    |
 *
 * with the same modulus layer and the same word-store/halfword-reload round
 * trip through the frame.  Note the key: the XOR folds in the **address of the
 * field**, not its value, so a decode cannot be moved without changing what it
 * produces.
 * ---------------------------------------------------------------------------
 * ONE CALL SITE INDEXES THE ITEM LIST WITH 0 INSTEAD OF THE SELECTOR.
 *
 * Six of the seven `QS_ITEMS` expansions are the full six instructions:
 *
 *     lw $3,0($21 + 0x2466a0)    ; g_quickSelectItemSelector[player]
 *     lw $5,0($21 + 0x2483c8)    ; g_hudNotifyPromptTable[player]
 *     sll $3,$3,0x2 / addu $3,$3,$5 / lw $2,0($3)
 *
 * The ammo-bar block at 0x53bca0 and its continuation at 0x53bd84 do NOT:
 *
 *     53bcac:  addu $2,$21,$4        ; only 0x2483c8
 *     53bcb4:  lw   $4,0($2)
 *     53bcc0:  lw   $2,0($4)         ; [0], not [selector]
 *
 * The selector load is absent, not folded -- there is nothing for the compiler
 * to have proved.  So the source really does subscript with a literal 0 in two
 * places and with the selector in the other five.  I have written it that way.
 * Smoothing the two into `QS_ITEMS` would read better and would be wrong.
 * ---------------------------------------------------------------------------
 * SINGLE PLAYER DRAWS THE WEAPON NAME AT SIZE 0.0f.
 *
 *     53c1ec:  mtc1  $0,$f20              ; size = 0.0f
 *     53c1f8:  bnez  $2,0x53c21c          ; taken when playerCount < 2
 *     53c1fc:  addiu $21,$0,80            ; delay slot: fit width = 80
 *
 * The two-player and three-player arms both overwrite `$f20` from
 * `0x24672c`/`0x246724`, which the image holds as 0.5f.  The one-player arm
 * does not, so `$f20` stays at the zero it was initialised to.
 *
 * I chased where the size goes.  `fontPrintCenteredFitWidth` (0x456890) hands
 * its `$f12` straight to 0x455ff0 along with the text, the character limit and
 * the fit width, and the result becomes `$f14`/`$f15` -- the glyph scale -- for
 * 0x453b80.  There is no clamp between the two.  So either 0x455ff0 treats a
 * zero size as "use the default" (I have not read it; it is outside this task's
 * extent) or single-player never reaches this code.  Recorded as a question,
 * not as a defect: I have not established which.
 * ---------------------------------------------------------------------------
 * THE SAME WORD IS STORED ONCE PER ENABLED ITEM WITH THE SAME VALUE.
 *
 * Inside the wheel loop, every item whose `IT_ENABLED` is set re-stores
 * `g_guiMissionDefBlock + 0x20000 + 19876` -- the word
 * `guiMemoryMapBundleWrappers` zeroes.  Neither the value nor the visibility
 * test it is gated on depends on `i`, so with eight enabled items the loop
 * performs eight identical stores.  Both arms of the visibility test store
 * (0x53b810 in a delay slot with the computed value, 0x53b814 with zero), which
 * is the two-stores-of-one-field shape this cluster keeps meeting.
 * ---------------------------------------------------------------------------
 * SPLIT ADDRESSING, SIGHTINGS SEVEN AND EIGHT.
 *
 *     53bc20:  lw $6,-6720($28)      ; 0x246700, gp-relative
 *     53bc14:  lw $4,26372($4)       ; 0x246704, lui $4,0x24
 *     53bc2c:  lw $7,26376($7)       ; 0x246708, lui
 *     53bc1c:  lw $5,26380($5)       ; 0x24670c, lui
 *
 * and the identical pattern twelve words later for 0x246710/14/18/1c.  Four
 * consecutive words of one table, the first through `$gp` and the other three
 * absolute, inside twelve instructions.  The gui cluster records the same thing
 * happening to 0x2466a0's neighbours.  Whatever decides this, it is not
 * distance from `$gp`.
 * ---------------------------------------------------------------------------
 * RISKS, for whoever attempts the byte match.
 *
 * - The colour parameter of `fontPrintCenteredFitWidth` reaches it two ways in
 *   the same function.  The shadow pass zero-extends (`dsll32`/`dsrl32`); the
 *   text pass sign-extends by round-tripping through `sd 136($29)` / `ld`.  One
 *   C declaration cannot produce both, so the two arguments do not have the
 *   same type in the original.  I have declared `unsigned int` throughout,
 *   which is the cluster's convention and is wrong for at least one of them.
 * - `renderDrawSolidRect`'s first two arguments both carry `y + k` here and the
 *   last two both carry `x + k`.  That agrees with
 *   `render/screen_insert_and_visibomb.c`'s `(top, bottom, left, right, rgba)`
 *   and contradicts `mode/carousel_draw_and_upload.c`'s `(x0, x1, y0, y1)`.
 *   Third independent sighting for the render/ reading.  Neither of those files
 *   is mine to correct.
 * - The per-player icon slice is `player * 2896 + 6304` inlined at 0x53b6d8.
 *   That is NOT the stride of `guiMemoryMapPlayerSlice` (0x4cba30), which is
 *   1560.  Two different per-player arrays inside the same block; do not merge.
 * - `hold * repeat` is materialised three times (0x53b90c, 0x53b944, and again
 *   before each `vaColorLerpFunc`), twice into delay slots of branches that
 *   leave for 0x53bf18.  Written once in the C.
 * - `0x2466a0`'s owner (`hud/recovered_notify_quickselect_wheel.c`) calls
 *   `*0x2412a0` `g_playerCountPtr`; this file already calls the same symbol
 *   `g_activeCameraCount`, from the camera cluster.  I have reused this file's
 *   spelling so the translation unit stays consistent, not because it is the
 *   better name.
 * - The shipped layout words make the 2-player and 3+-player arms identical for
 *   the name size and fit width (both 40 / 0.5f, 0x246720..0x24672c) and for the
 *   one-line drop (both 0, 0x246730/34).  The branches are still there.  Do not
 *   fold them.
 */
int uiRenderPlayerRosterCallback_Metropolis(char *slot)
{
    char           text[80];         /* $29+0  -- the sprintf target */
    unsigned int   gather[2];        /* $29+80 -- the obfuscated gather buffer */
    int            x, y;             /* $29+96, $29+100 */
    int            holdScaled;       /* $29+112 -- stored with swc1, read with lwc1 */
    int            layoutX, layoutY; /* $29+116, $29+120 */
    unsigned int   colorHi;          /* $29+124 */
    unsigned int   nameColor;        /* $29+128, re-stored 64-bit at $29+136 */
    void          *missionDef;
    unsigned char *field;
    unsigned char *desc;
    const char    *name;
    const char    *line2;
    int            player, i, k, sel, action, weapon;
    int            ammo, capacity, probe, barRaw;
    int            len, prefixLen, twoLineForced;
    int            fitWidth, textY, lineY, drop;
    unsigned int   seed, base7, w0, w1, hi;
    unsigned int   textColor, shadowColor;
    float          hold, repeat, t, iconArg, bar, size;

    /* Exact divide by 144 -- the low word of a multiply by inv(9) mod 2^32,
     * then `sra 4`.  Identical prologue to 0x53ac70. */
    player = (int)(slot - (char *)SLOT_BASE) / SLOT_STRIDE - 8;
    missionDef = vaGetMissionDef_Metropolis(player);
    if (player != g_localPlayerIndex_Metropolis)
        return *(int *)(slot + SL_WIDTH);

    hold = (float)(int)(unsigned char)slot[SL_HOLD] * 0.125f;
    if (1.0f < hold)
        hold = 1.0f;
    else if (hold < 0.0f)                 /* bc1tl onto its own fall-through */
        hold = 0.0f;

    repeat = (float)(int)(unsigned char)slot[SL_REPEAT] * 0.125f;
    if (1.0f < repeat)
        repeat = 1.0f;
    else if (repeat < 0.0f)
        repeat = 0.0f;

    x = *(int *)(slot + SL_X);
    y = *(int *)(slot + SL_Y);
    holdScaled = (int)(hold * 128.0f);
    metropolisRecoveredDirectCall_0045d4a8(slot, &x, &y);

    for (i = 0; i < g_quickSelectItemCount; i++) {
        /* Dead: the result is never read.  See the header. */
        angleAddWrapPi_Metropolis(((float)i + (float)i) * 3.14159274f
                                      / (float)g_quickSelectItemCount
                                  - 3.14159274f,
                                  1.5707964f);

        if (*(int *)(slot + SL_SEL) == i) {
            char *item = QS_ITEMS(player) + i * 28;

            if (*(int *)(item + IT_ENABLED) != 0 && g_guiMissionDefBlock != 0) {
                iconArg = (float)i;
                if (7.0f < iconArg)
                    iconArg -= 8.0f;
                guiPlayerHudBundleSetSpecialIcon_Metropolis(
                    (char *)g_guiMissionDefBlock + 0x1fca8
                        + player * 2896 + 6304,
                    1, iconArg);
            }
        }

        {
            char *item = QS_ITEMS(player) + i * 28;

            if (*(int *)(item + IT_ENABLED) != 0 && g_guiMissionDefBlock != 0) {
                char *map = (char *)g_guiMissionDefBlock + 0x20000;
                int   v   = 0;

                if (uiPlayerRosterVisibilityStateIsVisible_Metropolis(player)) {
                    v = (int)((float)holdScaled * 0.5f);
                    *(int *)(map + 19876) = v;
                } else {
                    *(int *)(map + 19876) = v;
                }
            }
        }
    }

    layoutX = 0;
    layoutY = 0;
    if (*g_activeCameraCount >= 2) {
        if (*g_activeCameraCount >= 3) {
            layoutX = g_qsWord_2466d4;
            layoutY = g_qsWord_2466d8;
        } else {
            layoutX = g_qsWord_2466cc;
            layoutY = g_qsWord_2466d0;
        }
    }

    sel = *(int *)(slot + SL_SEL);
    if (sel < 0)
        return *(int *)(slot + SL_WIDTH);

    /* One accessor, two fields -- the only place in the function where the six
     * instructions are not re-emitted for the second read. */
    if (*(int *)(QS_ITEMS(player) + sel * 28 + IT_ENABLED) == 0)
        return *(int *)(slot + SL_WIDTH);
    if (*(int *)(&g_missionDefGateTable[*(int *)((char *)missionDef + 9540) * 28])
        != 0)
        return *(int *)(slot + SL_WIDTH);

    action = *(int *)(QS_ITEMS(player) + sel * 28 + IT_ACTION);
    t = hold * repeat;

    if (action > 0) {                       /* plus the dead movz guard */
        desc = &g_weaponClasses[action * 128];
        if (desc[8] != 0 || action == 12) {
            if (*(short *)(desc + 30) != 0) {
                /* --- Store B decode: ammo count -------------------------- */
                ammo = 0;
                field = (unsigned char *)missionDef + action + 6738;
                if (*field != 0) {
                    seed  = *field + 1;
                    base7 = ((unsigned int)field - *field) & 7;
                    for (k = 0; k < 24; k += 3)
                        ((unsigned char *)gather)[k / 3] =
                            g_obfStoreB[((base7 + k) & 7) * 209 + seed];
                    w0 = gather[0] ^ (unsigned int)field;
                    w1 = gather[1] ^ w0;
                    gather[0] = w0;
                    hi = w1 >> 16;
                    gather[1] = hi / (((w1 ^ hi) << 16) + 1);
                    ammo = (short)gather[1];
                }

                weapon = *(int *)(QS_ITEMS(player) + sel * 28 + IT_ACTION);
                if (playerHasWeaponUpgradeBit_Metropolis(missionDef, weapon))
                    desc = &g_weaponClasses[
                        (int)(signed char)g_weaponClasses[weapon * 128 + 33] * 128];
                else
                    desc = &g_weaponClasses[weapon * 128];
                capacity = *(short *)(desc + 30);

                sprintfLike(text, g_qsFmtDecimal, ammo);

                textColor = ammo != 0
                    ? vaColorLerpFunc_Metropolis(t, 0x8066ccffu, 0x8066ccffu)
                    : vaColorLerpFunc_Metropolis(t, 0x004040ffu, 0x804040ffu);

                /* --- the ammo readout, three-player layout only ---------- */
                {
                    int a = 0, b = 0, c = 0, d = 0;

                    if (*g_activeCameraCount >= 2) {
                        if (*g_activeCameraCount >= 3) {
                            a = g_qsWord_2466ec;
                            b = g_qsWord_2466f0;
                            c = g_qsWord_2466f4;
                            d = g_qsWord_2466f8;
                        } else {
                            a = g_qsWord_2466e4;
                            b = g_qsWord_2466e8;
                        }
                    }

                    colorHi = textColor & 0xff000000u;

                    if (*g_activeCameraCount >= 3) {
                        shadowColor = colorHi & 0x80000000u;
                        a += 100;
                        c += 105;
                        fontPrintCenteredFitWidth_Metropolis(
                            x + c, y + a + 20, shadowColor, text, -1, 30, 0.5f);
                        b += 100;
                        fontPrintCenteredFitWidth_Metropolis(
                            x + c, y + a + 18, textColor, text, -1, 30, 0.5f);

                        d += 105;
                        sprintfLike(text, g_qsFmtDecimal, capacity);
                        fontPrintCenteredFitWidth_Metropolis(
                            x + d, y + b + 38, shadowColor, text, -1, 30, 0.5f);
                        fontPrintCenteredFitWidth_Metropolis(
                            x + d, y + b + 36, textColor, text, -1, 30, 0.5f);

                        renderDrawSolidRect_Metropolis(
                            y + g_qsWord_246704 + 136, y + g_qsWord_24670c + 136,
                            x + g_qsWord_246700 + 107, x + g_qsWord_246708 + 107,
                            shadowColor);
                        renderDrawSolidRect_Metropolis(
                            y + g_qsWord_246704 + 134, y + g_qsWord_24670c + 134,
                            x + g_qsWord_246700 + 105, x + g_qsWord_246708 + 105,
                            textColor);
                    }
                }

                /* --- the ammo bar ---------------------------------------- */
                /* [0], not [selector] -- see the header. */
                weapon = *(int *)((char *)((void **)g_hudNotifyPromptTable[player])[0]
                                  + sel * 28 + IT_ACTION);
                if (g_weaponClasses[weapon * 128 + 8] != 0) {

                    /* Store E decode: the bar's raw value. */
                    barRaw = 0;
                    field = (unsigned char *)missionDef + weapon + 6754;
                    if (*field != 0) {
                        seed  = *field + 1;
                        base7 = ((unsigned int)field - *field) & 7;
                        for (k = 0; k < 24; k += 3)
                            ((unsigned char *)gather)[k / 3] =
                                g_obfStoreE[((base7 + k) & 7) * 129 + seed];
                        w0 = gather[0] ^ (unsigned int)field;
                        w1 = gather[1] ^ w0;
                        gather[0] = w0;
                        hi = w1 >> 16;
                        gather[1] = hi / (((w1 ^ hi) << 16) + 1);
                        barRaw = (unsigned short)gather[1];
                    }
                    bar = (float)(short)barRaw;

                    /* Store B decode again, at the fixed probe offset. */
                    weapon = *(int *)(
                        (char *)((void **)g_hudNotifyPromptTable[player])[0]
                        + sel * 28 + IT_ACTION);
                    probe = 0;
                    field = (unsigned char *)missionDef + 6721;
                    if (*field != 0) {
                        seed  = *field + 1;
                        base7 = ((unsigned int)field - *field) & 7;
                        for (k = 0; k < 24; k += 3)
                            ((unsigned char *)gather)[k / 3] =
                                g_obfStoreB[((base7 + k) & 7) * 209 + seed];
                        w0 = gather[0] ^ (unsigned int)field;
                        w1 = gather[1] ^ w0;
                        gather[0] = w0;
                        hi = w1 >> 16;
                        gather[1] = hi / (((w1 ^ hi) << 16) + 1);
                        probe = (unsigned short)gather[1];
                    }

                    if (((short)probe >> weapon) & 1)
                        bar = 3.0f;
                    if (3.0f < bar)
                        bar = 3.0f;
                    bar = bar / 3.0f;

                    renderDrawSolidRect_Metropolis(
                        y + g_qsWord_246714 + 134,
                        y + g_qsWord_24671c + 134,
                        x + g_qsWord_246710 + 105,
                        x + g_qsWord_246718 + 105 + (int)(bar * 92.0f),
                        colorHi | 0x6ec8ffu);
                }
            }
        }
    }

    /* ---- the weapon name --------------------------------------------- */
    nameColor = vaColorLerpFunc_Metropolis(t, 0x8066ccffu, 0x8066ccffu);

    prefixLen     = 0;
    twoLineForced = 0;
    action = *(int *)(QS_ITEMS(player) + sel * 28 + IT_ACTION);
    switch (action) {
    case -1:
        name = vaUiMsgStringFunc_Metropolis(4451);
        break;
    case -2:
        twoLineForced = 1;
        name = vaUiMsgStringFunc_Metropolis(4951);
        break;
    case -3:
        twoLineForced = 1;
        name = vaUiMsgStringFunc_Metropolis(4952);
        break;
    case -4:
        twoLineForced = 1;
        name = vaUiMsgStringFunc_Metropolis(4953);
        break;
    default:
        weapon = *(int *)(QS_ITEMS(player) + sel * 28 + IT_ACTION);
        if (playerHasWeaponUpgradeBit_Metropolis(missionDef, weapon))
            desc = &g_weaponClasses[
                (int)(signed char)g_weaponClasses[weapon * 128 + 33] * 128];
        else
            desc = &g_weaponClasses[weapon * 128];
        name = vaUiMsgStringFunc_Metropolis(*(short *)(desc + 2));
        break;
    }

    if (name == 0)
        return *(int *)(slot + SL_WIDTH);
    if (strlenLike(name) == 0)          /* first call: emptiness only */
        return *(int *)(slot + SL_WIDTH);
    len = strlenLike(name);             /* second call: the scan bound */

    /* Break the name into two lines at a '-' (kept on line one) or, failing
     * that, at a ' ' (dropped).  Both scans start at index 1, so a leading
     * delimiter is never a break.  When neither is found `line2` is left
     * pointing into the string and is never read. */
    line2 = name;
    if (len > 0) {
        const char *p = name + 1;
        k = 0;
        while (*p != '-') {
            k++;
            if (k >= len)
                break;
            p++;
        }
        if (*p == '-') {
            prefixLen = k + 2;
            line2 = p + 1;
        }
    }
    if (prefixLen == 0) {
        line2 = name;
        if (0 < len) {
            const char *p = name + 1;
            k = 0;
            while (*p != ' ') {
                k++;
                if (k >= len)
                    break;
                p++;
            }
            if (*p == ' ') {
                prefixLen = k + 1;
                line2 = p + 1;
            }
        }
    }

    textY = y + 100;
    if (twoLineForced) {
        textY -= 35;
    } else {
        weapon = *(int *)(QS_ITEMS(player) + sel * 28 + IT_ACTION);
        capacity = 0;
        if (weapon > 0) {
            if (playerHasWeaponUpgradeBit_Metropolis(missionDef, weapon))
                desc = &g_weaponClasses[
                    (int)(signed char)g_weaponClasses[weapon * 128 + 33] * 128];
            else
                desc = &g_weaponClasses[weapon * 128];
            capacity = *(short *)(desc + 30);
        }
        if (capacity != 0)
            textY -= 35;
        else if (prefixLen == 0)
            textY -= 35;
        else
            textY -= 25;
    }

    fitWidth = 80;
    size     = 0.0f;                    /* single player -- see the header */
    if (*g_activeCameraCount >= 2) {
        if (*g_activeCameraCount >= 3) {
            fitWidth = g_qsWord_246720;
            size     = g_qsFloat_246724;
        } else {
            fitWidth = g_qsWord_246728;
            size     = g_qsFloat_24672c;
        }
    }

    shadowColor = (nameColor & 0xff000000u) & 0x80000000u;

    if (prefixLen != 0) {
        fontDisableColorEscapes_Metropolis();
        lineY = textY + layoutY;
        fontPrintCenteredFitWidth_Metropolis(x + layoutX + 105 + 2, lineY + 2,
                                             shadowColor, name, prefixLen,
                                             fitWidth, size);
        fontEnableColorEscapes_Metropolis();
        fontPrintCenteredFitWidth_Metropolis(x + layoutX + 105, lineY,
                                             nameColor, name, prefixLen,
                                             fitWidth, size);

        /* bnezl: +16 for one player, +12 for two or more.  The `slti $2,$2,3`
         * at 0x53c2b4 on the not-taken path computes nothing. */
        textY += (*g_activeCameraCount < 2) ? 16 : 12;

        fontDisableColorEscapes_Metropolis();
        lineY = textY + layoutY;
        fontPrintCenteredFitWidth_Metropolis(x + layoutX + 105 + 2, lineY + 2,
                                             shadowColor, line2, -1,
                                             fitWidth, size);
        fontEnableColorEscapes_Metropolis();
        fontPrintCenteredFitWidth_Metropolis(x + layoutX + 105, lineY,
                                             nameColor, line2, -1,
                                             fitWidth, size);
        return *(int *)(slot + SL_WIDTH);
    }

    drop = 12;
    if (*g_activeCameraCount >= 2)
        drop = (*g_activeCameraCount >= 3) ? g_qsWord_246730 : g_qsWord_246734;

    fontDisableColorEscapes_Metropolis();
    lineY = textY + layoutY + drop;
    fontPrintCenteredFitWidth_Metropolis(x + layoutX + 105 + 2, lineY + 2,
                                         shadowColor, name, -1, fitWidth, size);
    fontEnableColorEscapes_Metropolis();
    fontPrintCenteredFitWidth_Metropolis(x + layoutX + 105, lineY,
                                         nameColor, name, -1, fitWidth, size);
    return *(int *)(slot + SL_WIDTH);
}
