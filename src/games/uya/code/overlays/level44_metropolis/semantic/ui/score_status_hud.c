/* Player score-status HUD: construction and the three-mode refresh
 * (Task 17, semantic reconstruction -- not linked).
 *
 * ---------------------------------------------------------------------------
 * A RETAIL COPY-PASTE DEFECT.  DO NOT FIX IT.
 *
 * The enter function configures its two score text widgets with four calls
 * each -- drop shadow, font mode, text, alignment.  The first block is
 * correctly all 0x30014.  The second block is
 *
 *     vaWidgetSetDropShadowOffset(0x30014, 0.003f, 0.003f)   <- should be 0x30015
 *     vaWidgetSetTextFontMode    (0x30014, 2)                <- should be 0x30015
 *     vaWidgetSetText            (0x30015, 0x248c28)              correct
 *     vaWidgetSetAlignmentFlags  (0x30014, 3, 3)             <- should be 0x30015
 *
 * Three of four substitutions were missed.  Widget 0x30015 therefore never
 * receives a drop shadow, a font mode, or an alignment, and 0x30014 receives
 * each of them twice.  This is visible in retail as the second score number
 * rendering unshadowed and mis-aligned.
 *
 * THIS IS EXACTLY WHAT THE NO-EXTRAPOLATION RULE PROTECTS.  Writing the second
 * block by copying the first and substituting 0x30015 throughout produces
 * cleaner, more plausible, and WRONG code -- it silently repairs the bug and
 * destroys byte-exactness.  Every one of these four calls was read from the
 * listing individually.
 *
 * ---------------------------------------------------------------------------
 * THE REFRESH HAS THREE MODES AND ONE SHARED TAIL.
 *
 *     mode == 1   numeric scores      widgets 0x30012..0x30015 on
 *     mode == 0   proportional bars   widgets 0x30010/0x30011 on, has the div.s
 *     otherwise   frag difference     widget 0x30017 on
 *
 * selected on `*(int *)(*(0x2417c0) + 384)`.  All three fall through to a
 * common tail that formats the match clock.  The three arms set the SAME eight
 * container flags in the same order with different values -- three
 * near-identical blocks, none folded.
 *
 * ---------------------------------------------------------------------------
 * SPLIT ADDRESSING: THE STRONGEST INSTANCE IN THE CLUSTER.
 *
 * `0x2412a0` is reached BOTH ways inside this one function:
 *
 *     4a5824  beqz $0,0x4a5b50 / lw $3,-28320($28)     ; $gp-relative
 *     4a59e0  beqz $0,0x4a5b50 / lw $3,-28320($28)     ; $gp-relative
 *     4a5b48  lui $3,0x24 / lw $3,4768($3)             ; lui + offset
 *     4a5b50  lw $2,0($3)                              ; ALL THREE ARRIVE HERE
 *
 * Three control-flow paths, two addressing modes, converging on a single
 * instruction that dereferences the result.  The previously recorded best
 * evidence (0x242b2d) had the two forms on two arms of an `if`; here they feed
 * one shared consumer, which rules out "two different symbols that happen to be
 * adjacent" completely.
 *
 * ---------------------------------------------------------------------------
 * THE CLOCK TAIL DUPLICATES BATCH 39'S IDIOM AT DIFFERENT ADDRESSES.
 *
 * Same clamp (`slt` against -1 then `movz`), same `"%s%i : %s%i"` with a
 * `"0"`/`""` pad pair, same `$6`..`$9` vararg registers -- but the constants
 * live at 0x243ac8 / 0x243ad8 / 0x243ae0, whereas `match_timer_hud.c` uses
 * 0x243b08 / 0x243b18 / 0x243b00.  **Duplicated constants, not shared ones.**
 * Do not introduce a common symbol for either pair, and do not cross-reference
 * the two files' externs.
 *
 * ---------------------------------------------------------------------------
 * TWO MORE UNGUARDED DIVISIONS, and the elision that hides their padding.
 *
 * The mode==0 arm divides `[+332]/[+268]` and `[+328]/[+264]` straight out of
 * the match-state table with no zero check.  objdump elides the two `nop`s at
 * 0x4a58e4-0x4a58e8 that pad the first `div.s`; the listed word count is 449 of
 * 451.  Verified as the same nop-pair-before-div.s shape as every other elision
 * in this cluster.
 * ---------------------------------------------------------------------------
 */
#include "uya_overlay_types.h"

extern int   uiGetActiveGroupIndex_Metropolis(void);                       /* 0x4d5e90 */
extern void  uiMenuLifecycleNoop_Metropolis(int arg);                      /* 0x4d4e70, EMPTY SHIM */
extern void  uiEnsureFrameWidget30_Metropolis(int id);                     /* 0x49bf58 */
extern void  uiEnsureFrameWidget48_Metropolis(int id);                     /* 0x49c0c0 */
extern void  uiEnsureFrameWidget54_Metropolis(int id);                     /* 0x49c228 */
extern int   uiEnsureTextWidget64_Metropolis(int id);                      /* 0x49dec8 */
extern void *levelGetTextureProviderBase_Metropolis(void);                 /* 0x45b3e8 */
extern void  vaWidgetSetFrameTexture_Metropolis(int id, void *base, int frame); /* 0x4d5c50 */
extern void  vaWidgetSetPosition_Metropolis(int id, float x, float y);     /* 0x4d4e78 */
extern void  vaWidgetSetScale_Metropolis(int id, float x, float y);        /* 0x4d5d40 */
extern void  vaWidgetSetColor_Metropolis(int id, unsigned int color);      /* 0x4d59c0 */
extern void  vaWidgetSetTexture_Metropolis(int id, unsigned long texture); /* 0x4d5a98 */
extern void  vaWidgetSetText_Metropolis(int id, const char *text);         /* 0x4d58e0 */
extern void  vaWidgetSetAlignmentFlags_Metropolis(int id, int h, int v);   /* 0x4d5598 */
extern void  vaWidgetSetDropShadowOffset_Metropolis(int id, float x, float y); /* 0x4d5130 */
extern void  vaWidgetSetTextFontMode_Metropolis(int id, int mode);         /* 0x4d5b70 */
extern void  vaWidgetSetFrameContainerFlags_Metropolis(int id, int m, int on); /* 0x4d54a8 */
extern void  vaAddFrameToContainer_Metropolis(int parent, int child);      /* 0x4d60d8 */
extern void  vaSetLayerInActiveGroup_Metropolis(int layer, int id);        /* 0x4d5ed0 */
extern void  uiSetMenuHandleState_Metropolis(void *handle, int state);     /* 0x4d4a28 */
extern void  uiUpdateScoreBarPulseColor_Metropolis(int bar, int baseColor);/* 0x4a5530 */
extern int   sprintfLike(char *dst, const char *format, ...);              /* 0x120048 */

extern int  *g_uiPlayerCountPtr_Metropolis;              /* 0x2412a0 -- see the split-addressing note */
extern void *g_matchStatePtr_Metropolis;                 /* 0x2417c0 -- a POINTER; third sighting */

extern unsigned char g_uiScoreHudActive_Metropolis[];    /* 0x243aa8, gp-18072, one byte per group */
extern float         g_uiScoreDigitAspect_Metropolis;    /* 0x243a88, gp-18104 */

extern const char g_uiScoreNumFormat_Metropolis[];       /* 0x243ab0 -- "%d"          */
extern const char g_uiScoreFragFormat_Metropolis[];      /* 0x243ab8 -- "%02d / %02d" */
extern const char g_uiScoreClockFormat_Metropolis[];     /* 0x243ac8 -- "%s%i : %s%i" */
extern const char g_uiScoreZeroPad_Metropolis[];         /* 0x243ad8 -- "0"           */
extern const char g_uiScoreNoPad_Metropolis[];           /* 0x243ae0 -- ""            */

extern char g_uiScoreTextA_Metropolis[];                 /* 0x248c20 */
extern char g_uiScoreTextB_Metropolis[];                 /* 0x248c28 */
extern char g_uiScoreClockText_Metropolis[];             /* 0x248c30 */
extern char g_uiScoreFragText_Metropolis[];              /* 0x2b23b0, 16 bytes per group */

extern int               g_scoreBarPulseTicks_Metropolis[];  /* 0x248c00 */
extern unsigned long long g_scoreBarPulseColor_Metropolis[]; /* 0x248c10 */

/* 0x34f2e0 is spelled `g_matchStateGlobals[]` in semantic/func and
 * `g_netGameplayBlock[]` in semantic/hud.  Keeping the func spelling. */
extern unsigned char g_matchStateGlobals_Metropolis[];   /* 0x34f2e0 */
extern int           g_family2CurrentTick_Metropolis;    /* 0x1a5f78 -- MILLISECONDS, see match_timer_hud.c */

#define MATCH_TIME_LIMIT_MS   (*(int *)(g_matchStateGlobals_Metropolis + 0))
#define MATCH_START_STAMP_MS  (*(int *)(g_matchStateGlobals_Metropolis + 4))
#define MATCH_TEAM_TABLE      (*(char **)(g_matchStateGlobals_Metropolis + 524))
#define MATCH_SCORE_TABLE     (*(int  **)(g_matchStateGlobals_Metropolis + 528))

/* ==========================================================================
 * uiEnterPlayerScoreStatusHud_Metropolis  0x4a4b40  2500 bytes / 625 words
 * proposed: name retained == TSV_symbol 0x4a4b40
 * contract: (void *menuHandle) -> void
 * confidence: high; risks: carries a retail defect -- see the header
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 625 of 625 words)
 *
 * Builds 24 widgets in two containers under root 0x30000:
 *
 *     0x30000  root                 0x3000c  sub-container
 *     0x30001..3  backing plates, textures 47/48/49, scale 1.75
 *     0x30004..b  eight digit cells, texture 0xed35, all created hidden
 *     0x3000d/e   plates, textures 36/35
 *     0x3000f     icon               0x30010/11  the two proportional bars
 *     0x30012/13  bar end caps       0x30014..17 four text widgets
 *
 * TWO LOOPS RUN OVER THE SAME ID RANGE (0x30004..0x3000b) AND WERE COMPILED
 * WITH DIFFERENT BRANCH FORMS.  The configuration loop at 0x4a4e94 uses `beqzl`
 * with the `lwc1` hoisted into an ANNULLED delay slot -- so the load appears
 * twice, once before the loop and once in the slot.  The parenting loop at
 * 0x4a5498 uses an ordinary `beqz` whose delay slot always executes, leaving a
 * redundant `$5` update after the final iteration.  Same range, same registers,
 * two shapes; neither can be rewritten as the other.
 *
 * The digit cell height is `g_uiScoreDigitAspect * 0.03f` -- the only geometry
 * here that is not a literal.
 *
 * The enter function does NOT call the refresh.  (The team-status HUD's enter
 * does; this one does not.  Checked, not assumed.)
 */
void uiEnterPlayerScoreStatusHud_Metropolis(void *menuHandle)
{
    int id;

    g_uiScoreHudActive_Metropolis[uiGetActiveGroupIndex_Metropolis()] = 1;
    uiMenuLifecycleNoop_Metropolis(1);                     /* empty shim */

    uiEnsureFrameWidget30_Metropolis(0x30000);
    uiEnsureFrameWidget30_Metropolis(0x3000c);
    uiEnsureFrameWidget48_Metropolis(0x30001);
    uiEnsureFrameWidget48_Metropolis(0x30002);
    uiEnsureFrameWidget48_Metropolis(0x30003);
    uiEnsureFrameWidget48_Metropolis(0x3000d);
    uiEnsureFrameWidget48_Metropolis(0x3000e);
    uiEnsureFrameWidget54_Metropolis(0x30004);
    uiEnsureFrameWidget54_Metropolis(0x30005);
    uiEnsureFrameWidget54_Metropolis(0x30006);
    uiEnsureFrameWidget54_Metropolis(0x30007);
    uiEnsureFrameWidget54_Metropolis(0x30008);
    uiEnsureFrameWidget54_Metropolis(0x30009);
    uiEnsureFrameWidget54_Metropolis(0x3000a);
    uiEnsureFrameWidget54_Metropolis(0x3000b);
    uiEnsureFrameWidget54_Metropolis(0x3000f);
    uiEnsureFrameWidget54_Metropolis(0x30010);
    uiEnsureFrameWidget54_Metropolis(0x30011);
    uiEnsureFrameWidget54_Metropolis(0x30012);
    uiEnsureFrameWidget54_Metropolis(0x30013);
    uiEnsureTextWidget64_Metropolis (0x30014);
    uiEnsureTextWidget64_Metropolis (0x30015);
    uiEnsureTextWidget64_Metropolis (0x30016);
    uiEnsureTextWidget64_Metropolis (0x30017);

    vaWidgetSetFrameTexture_Metropolis(0x30001,
        levelGetTextureProviderBase_Metropolis(), 47);
    vaWidgetSetFrameTexture_Metropolis(0x30002,
        levelGetTextureProviderBase_Metropolis(), 48);
    vaWidgetSetFrameTexture_Metropolis(0x30003,
        levelGetTextureProviderBase_Metropolis(), 49);
    vaWidgetSetFrameTexture_Metropolis(0x3000d,
        levelGetTextureProviderBase_Metropolis(), 36);
    vaWidgetSetFrameTexture_Metropolis(0x3000e,
        levelGetTextureProviderBase_Metropolis(), 35);

    /* The plate row sits lower with three or more players. */
    if (*g_uiPlayerCountPtr_Metropolis < 3) {
        vaWidgetSetPosition_Metropolis(0x30001, 0.865f, 0.83f);
        vaWidgetSetPosition_Metropolis(0x30002, 0.865f, 0.83f);
        vaWidgetSetPosition_Metropolis(0x30003, 0.865f, 0.83f);
    } else {
        vaWidgetSetPosition_Metropolis(0x30001, 0.865f, 0.93f);
        vaWidgetSetPosition_Metropolis(0x30002, 0.865f, 0.93f);
        vaWidgetSetPosition_Metropolis(0x30003, 0.865f, 0.93f);
    }

    vaWidgetSetColor_Metropolis(0x30001, 0x332299de);
    vaWidgetSetColor_Metropolis(0x30002, 0x331465b7);
    vaWidgetSetColor_Metropolis(0x30003, 0x331465b7);
    vaWidgetSetScale_Metropolis(0x30001, 1.75f, 1.75f);
    vaWidgetSetScale_Metropolis(0x30002, 1.75f, 1.75f);
    vaWidgetSetScale_Metropolis(0x30003, 1.75f, 1.75f);

    /* `beqzl` loop; the aspect load lives in the annulled delay slot. */
    for (id = 0x30004; id <= 0x3000b; id++) {
        vaWidgetSetScale_Metropolis(id, 0.03f,
                                    g_uiScoreDigitAspect_Metropolis * 0.03f);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 0);
        vaWidgetSetAlignmentFlags_Metropolis     (id, 3, 3);
        vaWidgetSetTexture_Metropolis            (id, 0xed35);
    }

    vaWidgetSetPosition_Metropolis(0x3000f, 0.925f, 0.095f);
    vaWidgetSetPosition_Metropolis(0x3000d, 0.5f,   0.5f);
    vaWidgetSetPosition_Metropolis(0x3000e, 0.5f,   0.5f);
    vaWidgetSetPosition_Metropolis(0x30011, 0.375f, -0.405f);
    vaWidgetSetPosition_Metropolis(0x30010, 0.375f, -0.43f);
    vaWidgetSetPosition_Metropolis(0x30012, 0.83f,  0.08f);
    vaWidgetSetPosition_Metropolis(0x30013, 0.74f,  0.08f);
    vaWidgetSetPosition_Metropolis(0x30014, 0.825f, 0.062f);
    vaWidgetSetPosition_Metropolis(0x30015, 0.74f,  0.062f);
    vaWidgetSetPosition_Metropolis(0x30016, 0.77f,  0.12f);
    vaWidgetSetPosition_Metropolis(0x30017, 0.78f,  0.06f);

    vaWidgetSetFrameContainerFlags_Metropolis(0x3000d, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x3000e, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x3000f, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x30011, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x30010, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x30014, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x30015, 1, 1);

    vaWidgetSetScale_Metropolis(0x3000d, 1.0f,   1.0f);
    vaWidgetSetScale_Metropolis(0x3000e, 1.0f,   1.0f);
    vaWidgetSetScale_Metropolis(0x3000f, 0.06f,  0.06f);
    vaWidgetSetScale_Metropolis(0x30012, 0.073f, 0.055f);
    vaWidgetSetScale_Metropolis(0x30013, 0.073f, 0.055f);
    vaWidgetSetScale_Metropolis(0x30014, 0.7f,   0.75f);
    vaWidgetSetScale_Metropolis(0x30015, 0.7f,   0.75f);
    vaWidgetSetScale_Metropolis(0x30016, 0.55f,  0.7f);
    vaWidgetSetScale_Metropolis(0x30017, 0.6f,   0.7f);

    vaWidgetSetColor_Metropolis(0x3000d, 0x331465b7);
    vaWidgetSetColor_Metropolis(0x3000e, 0x332299de);
    vaWidgetSetColor_Metropolis(0x3000f, 0x706ec8ff);
    vaWidgetSetColor_Metropolis(0x30011, 0x600000ff);
    vaWidgetSetColor_Metropolis(0x30010, 0x60ff0000);
    vaWidgetSetColor_Metropolis(0x30012, 0x600000ff);
    vaWidgetSetColor_Metropolis(0x30013, 0x60ff0000);
    vaWidgetSetColor_Metropolis(0x30014, 0x8066ccff);
    vaWidgetSetColor_Metropolis(0x30015, 0x8066ccff);
    vaWidgetSetColor_Metropolis(0x30016, 0x8066ccff);
    vaWidgetSetColor_Metropolis(0x30017, 0x8066ccff);

    vaWidgetSetDropShadowOffset_Metropolis(0x30014, 0.003f, 0.003f);
    vaWidgetSetTextFontMode_Metropolis    (0x30014, 2);
    vaWidgetSetText_Metropolis            (0x30014, g_uiScoreTextA_Metropolis);
    vaWidgetSetAlignmentFlags_Metropolis  (0x30014, 3, 3);

    /* RETAIL DEFECT, PRESERVED: three of these four should name 0x30015.
     * See the header block.  Do not "correct" this. */
    vaWidgetSetDropShadowOffset_Metropolis(0x30014, 0.003f, 0.003f);
    vaWidgetSetTextFontMode_Metropolis    (0x30014, 2);
    vaWidgetSetText_Metropolis            (0x30015, g_uiScoreTextB_Metropolis);
    vaWidgetSetAlignmentFlags_Metropolis  (0x30014, 3, 3);

    vaWidgetSetAlignmentFlags_Metropolis(0x30011, 2, 3);
    vaWidgetSetAlignmentFlags_Metropolis(0x30010, 2, 3);

    /* Insertion order is z-order.  Do not sort. */
    vaAddFrameToContainer_Metropolis(0x30000, 0x30002);
    vaAddFrameToContainer_Metropolis(0x30000, 0x30001);
    vaAddFrameToContainer_Metropolis(0x30000, 0x30003);
    vaAddFrameToContainer_Metropolis(0x30000, 0x30016);
    vaAddFrameToContainer_Metropolis(0x30000, 0x30017);
    vaAddFrameToContainer_Metropolis(0x30000, 0x3000c);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x3000d);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x3000e);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x3000f);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x30011);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x30010);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x30012);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x30013);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x30014);
    vaAddFrameToContainer_Metropolis(0x3000c, 0x30015);

    /* Ordinary `beqz` loop over the same range the `beqzl` loop used. */
    for (id = 0x30004; id <= 0x3000b; id++)
        vaAddFrameToContainer_Metropolis(0x30000, id);

    vaSetLayerInActiveGroup_Metropolis(21, 0x30000);
    uiSetMenuHandleState_Metropolis(menuHandle, 1);
    uiMenuLifecycleNoop_Metropolis(0);                     /* empty shim */
}

/* ==========================================================================
 * uiRefreshPlayerScoreStatusHud_Metropolis  0x4a55f8  1804 bytes / 451 words
 * proposed: name retained == TSV_symbol 0x4a55f8
 * contract: () -> void
 * confidence: high; risks: two unguarded divisions in the mode==0 arm
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: 1 marker / 2 hidden words at 0x4a58e4 -- the nop pair padding the
 *           `div.s` at 0x4a58ec.  Listed 449 of 451.
 *
 * The pulse latch in the mode==0 arm compares the CURRENT score float against
 * the PREVIOUS one with `c.eq.s` + `bc1t` and arms a 60-tick pulse when they
 * differ.  Note the sense: the branch is taken when they are EQUAL, so the
 * store happens on the fall-through -- inverting that arms the pulse every
 * frame the score does not move.
 *
 * The frag-difference arm indexes two differently-strided tables from one group
 * index: `+4*g+24` read as a short, and `+2*g+408` read as a short.  Four-byte
 * stride for a two-byte read is not a transcription slip -- it is what the code
 * does.
 */
void uiRefreshPlayerScoreStatusHud_Metropolis(void)
{
    char *m;
    int  *scores;
    int   mode, group, diff, limit, remaining, minutes, seconds;
    const char *minutePad, *secondPad;
    char *fragText;
    float r0, r1;

    mode = *(int *)((char *)g_matchStatePtr_Metropolis + 384);

    if (mode == 1) {
        vaWidgetSetTexture_Metropolis(0x3000f, 0xed5b);

        vaWidgetSetPosition_Metropolis(0x30012, 0.83f,  0.08f);
        vaWidgetSetPosition_Metropolis(0x30013, 0.74f,  0.08f);
        vaWidgetSetPosition_Metropolis(0x30014, 0.825f, 0.062f);
        vaWidgetSetPosition_Metropolis(0x30015, 0.74f,  0.062f);
        vaWidgetSetScale_Metropolis   (0x30012, 0.073f, 0.055f);
        vaWidgetSetScale_Metropolis   (0x30013, 0.073f, 0.055f);
        vaWidgetSetScale_Metropolis   (0x30014, 0.7f,   0.75f);
        vaWidgetSetScale_Metropolis   (0x30015, 0.7f,   0.75f);

        vaWidgetSetFrameContainerFlags_Metropolis(0x3000c, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30011, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30010, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30012, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30013, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30014, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30015, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30017, 1, 0);

        scores = MATCH_SCORE_TABLE;
        sprintfLike(g_uiScoreTextA_Metropolis, g_uiScoreNumFormat_Metropolis,
                    scores[3]);
        scores = MATCH_SCORE_TABLE;
        sprintfLike(g_uiScoreTextB_Metropolis, g_uiScoreNumFormat_Metropolis,
                    scores[2]);

    } else if (mode == 0) {
        vaWidgetSetTexture_Metropolis(0x3000f, 0xed33);

        /* bc1t is taken when the two floats are EQUAL; the store is on the
         * fall-through.  Inverting this arms the pulse every idle frame. */
        m = MATCH_TEAM_TABLE;
        if (*(float *)(m + 296) != *(float *)(m + 328)) {
            g_scoreBarPulseTicks_Metropolis[0] = 60;
            m = MATCH_TEAM_TABLE;
        }
        if (*(float *)(m + 300) != *(float *)(m + 332))
            g_scoreBarPulseTicks_Metropolis[1] = 60;

        uiUpdateScoreBarPulseColor_Metropolis(0, 0x60ff0000);
        uiUpdateScoreBarPulseColor_Metropolis(1, 0x600000ff);

        m  = MATCH_TEAM_TABLE;
        r0 = *(float *)(m + 332) / *(float *)(m + 268);   /* UNGUARDED */
        r1 = *(float *)(m + 328) / *(float *)(m + 264);   /* UNGUARDED */
        vaWidgetSetScale_Metropolis(0x30011, r0 * 0.18f, 0.02f);
        vaWidgetSetScale_Metropolis(0x30010, r1 * 0.18f, 0.02f);

        vaWidgetSetColor_Metropolis(0x30010,
            (unsigned int)g_scoreBarPulseColor_Metropolis[0]);
        vaWidgetSetColor_Metropolis(0x30011,
            (unsigned int)g_scoreBarPulseColor_Metropolis[1]);

        vaWidgetSetFrameContainerFlags_Metropolis(0x3000c, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30011, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30010, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30012, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30013, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30014, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30015, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30017, 1, 0);

    } else {
        vaWidgetSetTexture_Metropolis(0x3000f, 0xed3b);

        vaWidgetSetFrameContainerFlags_Metropolis(0x3000c, 1, 1);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30011, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30010, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30012, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30013, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30014, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30015, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30017, 1, 1);

        group = uiGetActiveGroupIndex_Metropolis();

        /* Two tables, two strides, both read as shorts. */
        diff  = *(short *)(g_matchStateGlobals_Metropolis + 4 * group + 24)
              - *(short *)(g_matchStateGlobals_Metropolis + 2 * group + 408);
        limit = *(signed char *)((char *)g_matchStatePtr_Metropolis + 407);

        fragText = g_uiScoreFragText_Metropolis + 16 * group;
        sprintfLike(fragText, g_uiScoreFragFormat_Metropolis, diff, limit);

        vaWidgetSetPosition_Metropolis(0x30017, 0.78f, 0.06f);
        vaWidgetSetScale_Metropolis   (0x30017, 0.6f,  0.7f);
        vaWidgetSetText_Metropolis    (0x30017, fragText);
    }

    /* --- shared tail; three paths, two addressing modes, one consumer ---- */
    if (*g_uiPlayerCountPtr_Metropolis < 3)
        vaWidgetSetFrameContainerFlags_Metropolis(0x3000c, 1, 0);

    remaining = MATCH_TIME_LIMIT_MS
              - (g_family2CurrentTick_Metropolis - MATCH_START_STAMP_MS);
    if (remaining < 0)
        remaining = 0;                       /* movz, writes on zero */

    minutes = remaining / 60000;
    seconds = (remaining % 60000) / 1000;

    minutePad = (minutes < 10) ? g_uiScoreZeroPad_Metropolis
                               : g_uiScoreNoPad_Metropolis;
    secondPad = (seconds < 10) ? g_uiScoreZeroPad_Metropolis
                               : g_uiScoreNoPad_Metropolis;

    sprintfLike(g_uiScoreClockText_Metropolis, g_uiScoreClockFormat_Metropolis,
                minutePad, minutes, secondPad, seconds);

    vaWidgetSetText_Metropolis    (0x30016, g_uiScoreClockText_Metropolis);
    vaWidgetSetPosition_Metropolis(0x30016, 0.77f, 0.12f);
    vaWidgetSetScale_Metropolis   (0x30016, 0.55f, 0.7f);

    /* Asymmetric: only the first arm also hides 0x30017. */
    if (*g_uiPlayerCountPtr_Metropolis < 3) {
        vaWidgetSetFrameContainerFlags_Metropolis(0x30016, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(0x30017, 1, 0);
    } else if (MATCH_TIME_LIMIT_MS == -1) {
        vaWidgetSetFrameContainerFlags_Metropolis(0x30016, 1, 0);
    } else {
        vaWidgetSetFrameContainerFlags_Metropolis(0x30016, 1, 1);
    }
}
