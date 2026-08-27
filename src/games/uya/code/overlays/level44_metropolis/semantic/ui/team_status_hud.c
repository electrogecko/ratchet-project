/* Team-status HUD: construction and the team-balance pip strip
 * (Task 17, semantic reconstruction -- not linked).
 *
 * ---------------------------------------------------------------------------
 * THERE ARE TWO SETS OF SEVEN PIPS, AND THEY ARE NOT THE SAME WIDGETS.
 *
 * The enter function lays out 0x7000b..0x70011 with a static arithmetic
 * progression and never touches them again.  The update function lays out
 * 0x7001b..0x70021 -- a different seven -- from a spacing recomputed every
 * call, and hides the ones past the live count.  Both sets are seven wide, both
 * are pips, both sit under a container, and the two id runs differ by 0x10.
 * Folding them into one "the pips" concept produces code that positions the
 * wrong widgets and leaves the others at their construction coordinates.
 *
 *     0x7000b..0x70011   under 0x70001, x = 0.887, y = 0.091 + 0.041*i,
 *                        scale (0.02, 0.03), colour from 0x243774
 *     0x7001b..0x70021   under 0x7001a, y = 0.5, x = base + 2*i*spacing,
 *                        scale (spacing, 0.018), colour by team band
 *
 * ---------------------------------------------------------------------------
 * THE UPDATE'S PIP SPACING IS DERIVED, NOT TABULATED.
 *
 *     spacing = 0.5 / (float)(2*n + 1)
 *     base    = 1.5 * spacing + 0.25
 *     x_i     = base + 2*i*spacing
 *
 * with `n` cached from `*(0x34f4d4)` on first call.  The `2*i` is built as
 * `add.s $f20,$f20,$f20` on the converted loop index, not as a multiply.
 *
 * ---------------------------------------------------------------------------
 * THE COLOUR BANDS COME FROM COUNTING, AND THE MIDDLE BAND IS THE REMAINDER.
 *
 * An eight-iteration loop over `*(0x34f4ec) + 168` counts entries equal to 0
 * into one register and entries equal to 1 into another.  It does this with two
 * different idioms in the same loop -- a `bnez` with the increment in its delay
 * slot for the zero count, and an `xori $3,$3,1` feeding a `movz` for the one
 * count.  **`movz` writes when its condition register is ZERO**, so the `movz`
 * increments exactly when `value ^ 1 == 0`, i.e. when the value is 1.
 *
 *     i <  zeroCount                        -> 0x60ff0000
 *     i <  zeroCount + (n - zeroCount - oneCount) -> *(0x243774)
 *     otherwise                             -> 0x600000ff
 *
 * The middle band's width is `n - (zeroCount + oneCount)`: slots that are
 * neither team.  It is computed as `n - total` in the DELAY SLOT of the branch
 * that decides whether it is needed, so it is evaluated on both paths and
 * discarded on one.  Reading that subtraction as belonging to the taken arm
 * inverts the band order.
 *
 * ---------------------------------------------------------------------------
 * EIGHT CALLEE-SAVED FPU REGISTERS EACH CARRY TWO UNRELATED VALUES.
 *
 * `$f20`..`$f27` are loaded with the first panel's geometry, used, and then
 * RELOADED at 0x49cd98..0x49ce74 with the second panel's geometry.  For example
 * `$f20` is 0.256 for the first panel and 0.93 for the second; `$f21` is 0.25
 * and then 1.0; `$f23` is 1.0 and then 0.003.  This is the densest register
 * recycling in the cluster so far.  Any tool that resolves a register to one
 * value per function will mis-transcribe roughly half of the second panel.
 *
 * ---------------------------------------------------------------------------
 * `0x2417c0` HOLDS A POINTER HERE.  THAT CONFLICTS WITH A TASK 18 READING.
 *
 * This function does `lw` from 0x2417c0 and then `lb` at +406 through the
 * result, which matches `g_matchStatePtr` as spelled in
 * `hud/recovered_matchhud_team_status_timer.c` (which reads +408 the same way).
 * `hud/recovered_matchhud_score_list.c` instead describes 0x2417c0 as an array
 * base indexed `+ arg * 16`.  Those two readings cannot both be literal.  This
 * site is unambiguous -- the word is loaded and dereferenced.  **Recorded for
 * Task 18, not renamed**; their files are theirs.
 * ---------------------------------------------------------------------------
 */
#include "uya_overlay_types.h"

extern void  uiMenuLifecycleNoop_Metropolis(int arg);                      /* 0x4d4e70, EMPTY SHIM */
extern void  uiEnsureFrameWidget30_Metropolis(int id);                     /* 0x49bf58 */
extern void  uiEnsureFrameWidget48_Metropolis(int id);                     /* 0x49c0c0 */
extern void  uiEnsureFrameWidget54_Metropolis(int id);                     /* 0x49c228 */
extern int   uiEnsureTextWidget64_Metropolis(int id);                      /* 0x49dec8 */
extern void *levelGetTextureProviderBase_Metropolis(void);                 /* 0x45b3e8 */
extern void  vaWidgetSetFrameTexture_Metropolis(int id, void *base, int frame); /* 0x4d5c50 */
extern void  vaWidgetSetFrameTextureHandle_Metropolis(int id, float h);    /* 0x4d53d0 */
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
extern void  uiUpdateTeamStatusPips_Metropolis(void);                      /* 0x49c4f8 */

extern int  *g_uiPlayerCountPtr_Metropolis;              /* 0x2412a0 -- a POINTER to the count */
extern void *g_matchStatePtr_Metropolis;                 /* 0x2417c0 -- see header */

extern unsigned char g_uiTeamStatusHudActive_Metropolis;      /* 0x24376c, gp-18900 */
extern float         g_uiTeamPlateFrameHandle_Metropolis;     /* 0x243770, gp-18896 */
extern unsigned int  g_uiTeamPipNeutralColor_Metropolis;      /* 0x243774, gp-18892 */
extern int           g_uiTeamPipCount_Metropolis;             /* 0x248900, gp+1984 */
extern int           g_uiTeamPipCountLatched_Metropolis;      /* 0x248904, gp+1988 */
extern char          g_uiTeamNameTextA_Metropolis[];          /* 0x248938 */
extern char          g_uiTeamNameTextB_Metropolis[];          /* 0x248940 */

/* 0x34f2e0 is spelled `g_matchStateGlobals[]` in semantic/func and
 * `g_netGameplayBlock[]` in semantic/hud.  Keeping the func spelling. */
extern unsigned char g_matchStateGlobals_Metropolis[];        /* 0x34f2e0 */

#define MATCH_PIP_COUNT       (*(int *)(g_matchStateGlobals_Metropolis + 500))
#define MATCH_TEAM_TABLE      (*(int **)(g_matchStateGlobals_Metropolis + 524))

/* ==========================================================================
 * uiUpdateTeamStatusPips_Metropolis  0x49c4f8  632 bytes / 158 words
 * proposed: name retained == TSV_symbol 0x49c4f8
 * contract: () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 158 of 158 words)
 *
 * Called once from the tail of the enter function's layout phase and then per
 * frame by the HUD driver.
 *
 * THE PIP COUNT IS LATCHED ON FIRST CALL AND NEVER REFRESHED.  `0x248904` is
 * a one-shot flag; while it is clear the function copies `*(0x34f4d4)` into
 * `0x248900` and sets it.  A match that changes its slot count after the HUD
 * has been shown once will keep the stale count for the rest of the level.
 * Retail; transcribed, not corrected.
 *
 * THE HIDE LOOP RUNS FROM `n`, NOT FROM ZERO, and its `bnezl` re-computes the
 * widget id in an annulled delay slot -- so the id for the FIRST iteration is
 * computed before the loop at 0x49c698 and the id for every later iteration
 * inside the delay slot.  Two separate computations of the same expression.
 */
void uiUpdateTeamStatusPips_Metropolis(void)
{
    int *team = MATCH_TEAM_TABLE + 42;      /* byte offset 168 */
    int zeroCount = 0, oneCount = 0;
    int i, n, total, threshold;
    unsigned int color;
    float spacing, base, x;

    /* Eight slots.  Two counting idioms in one loop; see the header. */
    for (i = 7; i >= 0; i--) {
        int value = *team++;
        if (value == 0)
            zeroCount++;
        else if (value == 1)                /* xori + movz */
            oneCount++;
    }

    if (g_uiTeamPipCountLatched_Metropolis == 0) {
        g_uiTeamPipCountLatched_Metropolis = 1;
        g_uiTeamPipCount_Metropolis = MATCH_PIP_COUNT;
    }
    n = g_uiTeamPipCount_Metropolis;

    spacing = 0.5f / (float)(2 * n + 1);
    base    = spacing * 1.5f + 0.25f;
    total   = oneCount + zeroCount;

    /* The bound is re-read from `$gp` on every iteration, not cached. */
    for (i = 0; i < g_uiTeamPipCount_Metropolis; i++) {
        int id = 0x7001b + i;

        x = base + ((float)i + (float)i) * spacing;
        vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 1);
        vaWidgetSetPosition_Metropolis(id, x, 0.5f);
        vaWidgetSetScale_Metropolis   (id, spacing, 0.018f);

        /* `n - total` is computed in the branch's delay slot on both paths. */
        threshold = zeroCount + (g_uiTeamPipCount_Metropolis - total);
        if (i < zeroCount)
            color = 0x60ff0000;
        else if (i < threshold)
            color = g_uiTeamPipNeutralColor_Metropolis;
        else
            color = 0x600000ff;
        vaWidgetSetColor_Metropolis(id, color);
    }

    for (i = g_uiTeamPipCount_Metropolis; i < 7; i++)
        vaWidgetSetFrameContainerFlags_Metropolis(0x7001b + i, 1, 0);

    vaWidgetSetPosition_Metropolis           (0x70022, 0.5f, 0.5f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x70022, 1, 1);
    vaWidgetSetColor_Metropolis              (0x70022, 0x60000000);
    vaWidgetSetScale_Metropolis              (0x70022, 0.48f, 0.02f);

    if (*g_uiPlayerCountPtr_Metropolis < 3)
        vaWidgetSetFrameContainerFlags_Metropolis(0x7001a, 1, 0);
}

/* ==========================================================================
 * uiEnterTeamStatusHud_Metropolis  0x49c770  3360 bytes / 840 words
 * proposed: name retained == TSV_symbol 0x49c770
 * contract: (void *menuHandle) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 840 of 840 words)
 *
 * Builds 35 widgets in three containers under root 0x70000:
 *
 *   0x70001  the meter panel      plates 2,3 / bars 4..7 / icon 8 / bars 9,a
 *                                 / pips b..11
 *   0x70012  the label panel      plates 13,14 / icon 15 / bars 16,17
 *                                 / text 18,19
 *   0x7001a  the balance strip    rule 22 / pips 1b..21
 *
 * The bars come in pairs whose members differ only in colour and width: 4/5 are
 * 0.016 wide in red (0x40ff0000) and blue (0x400000ff), 6/7 are 0.022 wide in
 * the same dark 0x63141527, 9/a are 0.048 wide in 0x63141527 and red.  Four
 * near-identical pairs; NONE folded.
 *
 * The label panel's two text widgets are identical in every parameter except
 * their y (0.078 vs 0.165) and their text buffer (0x248938 vs 0x248940) -- and
 * they are the only widgets here that take a drop-shadow offset and a font
 * mode.  Also not folded.
 *
 * The layout phase ends by CALLING the update function, so the balance strip is
 * positioned once during construction and then again every frame.
 *
 * The final visibility decision reaches its "off" tail through TWO branch
 * targets, and the second of them relies on `$5` having been set in the delay
 * slot of the first branch.  Writing this as one `if/else` with a computed
 * argument reproduces it; writing it as two independent `if`s does not.
 */
void uiEnterTeamStatusHud_Metropolis(void *menuHandle)
{
    void *state;
    float pipY = -0.159f;
    int i;

    uiMenuLifecycleNoop_Metropolis(1);                     /* empty shim */
    g_uiTeamStatusHudActive_Metropolis = 1;

    uiEnsureFrameWidget30_Metropolis(0x70000);
    uiEnsureFrameWidget30_Metropolis(0x70001);
    uiEnsureFrameWidget30_Metropolis(0x70012);
    uiEnsureFrameWidget30_Metropolis(0x7001a);
    uiEnsureFrameWidget48_Metropolis(0x70002);
    uiEnsureFrameWidget48_Metropolis(0x70003);
    uiEnsureFrameWidget54_Metropolis(0x70007);
    uiEnsureFrameWidget54_Metropolis(0x70006);
    uiEnsureFrameWidget54_Metropolis(0x70005);
    uiEnsureFrameWidget54_Metropolis(0x70004);
    uiEnsureFrameWidget54_Metropolis(0x70008);
    uiEnsureFrameWidget54_Metropolis(0x70009);
    uiEnsureFrameWidget54_Metropolis(0x7000a);
    uiEnsureFrameWidget54_Metropolis(0x7000b);
    uiEnsureFrameWidget54_Metropolis(0x7000c);
    uiEnsureFrameWidget54_Metropolis(0x7000d);
    uiEnsureFrameWidget54_Metropolis(0x7000e);
    uiEnsureFrameWidget54_Metropolis(0x7000f);
    uiEnsureFrameWidget54_Metropolis(0x70010);
    uiEnsureFrameWidget54_Metropolis(0x70011);
    uiEnsureFrameWidget54_Metropolis(0x7001b);
    uiEnsureFrameWidget54_Metropolis(0x7001c);
    uiEnsureFrameWidget54_Metropolis(0x7001d);
    uiEnsureFrameWidget54_Metropolis(0x7001e);
    uiEnsureFrameWidget54_Metropolis(0x7001f);
    uiEnsureFrameWidget54_Metropolis(0x70020);
    uiEnsureFrameWidget54_Metropolis(0x70021);
    uiEnsureFrameWidget54_Metropolis(0x70022);
    uiEnsureFrameWidget48_Metropolis(0x70013);
    uiEnsureFrameWidget48_Metropolis(0x70014);
    uiEnsureFrameWidget54_Metropolis(0x70016);
    uiEnsureFrameWidget54_Metropolis(0x70017);
    uiEnsureFrameWidget54_Metropolis(0x70015);
    uiEnsureTextWidget64_Metropolis (0x70018);
    uiEnsureTextWidget64_Metropolis (0x70019);

    vaWidgetSetFrameTexture_Metropolis(0x70003,
        levelGetTextureProviderBase_Metropolis(), 96);
    vaWidgetSetFrameTexture_Metropolis(0x70002,
        levelGetTextureProviderBase_Metropolis(), 97);
    vaWidgetSetFrameTexture_Metropolis(0x70013,
        levelGetTextureProviderBase_Metropolis(), 144);
    vaWidgetSetFrameTexture_Metropolis(0x70014,
        levelGetTextureProviderBase_Metropolis(), 145);

    vaWidgetSetFrameTextureHandle_Metropolis(0x70002, g_uiTeamPlateFrameHandle_Metropolis);
    vaWidgetSetFrameTextureHandle_Metropolis(0x70003, g_uiTeamPlateFrameHandle_Metropolis);
    vaWidgetSetFrameTextureHandle_Metropolis(0x70013, 0.4f);
    vaWidgetSetFrameTextureHandle_Metropolis(0x70014, 0.4f);

    /* --- meter panel geometry ------------------------------------------- */
    vaWidgetSetPosition_Metropolis(0x70002, 0.92f,  0.25f);
    vaWidgetSetPosition_Metropolis(0x70003, 0.92f,  0.25f);
    vaWidgetSetPosition_Metropolis(0x70008, 0.934f, 0.315f);
    vaWidgetSetPosition_Metropolis(0x70005, 0.95f,  0.256f);
    vaWidgetSetPosition_Metropolis(0x70004, 0.923f, 0.256f);
    vaWidgetSetPosition_Metropolis(0x7000a, 0.935f, 0.36f);
    vaWidgetSetPosition_Metropolis(0x70009, 0.935f, 0.36f);
    vaWidgetSetPosition_Metropolis(0x70007, 0.95f,  0.256f);
    vaWidgetSetPosition_Metropolis(0x70006, 0.92f,  0.256f);

    vaWidgetSetScale_Metropolis(0x70002, 1.0f,   1.0f);
    vaWidgetSetScale_Metropolis(0x70003, 1.0f,   1.0f);
    vaWidgetSetScale_Metropolis(0x70008, 0.044f, 0.044f);
    vaWidgetSetScale_Metropolis(0x70005, 0.016f, 0.184f);
    vaWidgetSetScale_Metropolis(0x70004, 0.016f, 0.184f);
    vaWidgetSetScale_Metropolis(0x70007, 0.022f, 0.184f);
    vaWidgetSetScale_Metropolis(0x70006, 0.022f, 0.184f);
    vaWidgetSetScale_Metropolis(0x7000a, 0.048f, 0.086f);
    vaWidgetSetScale_Metropolis(0x70009, 0.048f, 0.086f);

    vaWidgetSetColor_Metropolis(0x70002, 0x331465b7);
    vaWidgetSetColor_Metropolis(0x70003, 0x332299de);
    vaWidgetSetColor_Metropolis(0x70008, 0x706ec8ff);
    vaWidgetSetColor_Metropolis(0x70007, 0x63141527);
    vaWidgetSetColor_Metropolis(0x70006, 0x63141527);
    vaWidgetSetColor_Metropolis(0x70005, 0x400000ff);
    vaWidgetSetColor_Metropolis(0x70004, 0x40ff0000);
    vaWidgetSetColor_Metropolis(0x7000a, 0x40ff0000);
    vaWidgetSetColor_Metropolis(0x70009, 0x63141527);

    /* Seven pips on an arithmetic ladder.  The y advance happens in the delay
     * slot of the position call, so each call sees the PRE-increment value. */
    for (i = 0; i < 7; i++) {
        int id = 0x7000b + i;
        vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 1);
        vaWidgetSetPosition_Metropolis(id, 0.887f, pipY + 0.25f);
        pipY += 0.041f;
        vaWidgetSetScale_Metropolis(id, 0.02f, 0.03f);
        vaWidgetSetColor_Metropolis(id, g_uiTeamPipNeutralColor_Metropolis);
    }

    vaWidgetSetAlignmentFlags_Metropolis(0x70007, 3, 2);
    vaWidgetSetAlignmentFlags_Metropolis(0x70006, 3, 2);
    vaWidgetSetAlignmentFlags_Metropolis(0x70005, 3, 2);
    vaWidgetSetAlignmentFlags_Metropolis(0x70004, 3, 2);
    vaWidgetSetAlignmentFlags_Metropolis(0x7000a, 3, 2);
    vaWidgetSetAlignmentFlags_Metropolis(0x70009, 3, 2);
    vaWidgetSetAlignmentFlags_Metropolis(0x70016, 3, 2);
    vaWidgetSetAlignmentFlags_Metropolis(0x70017, 3, 2);

    vaWidgetSetTexture_Metropolis(0x70008, 0xed33);

    /* --- label panel geometry ------------------------------------------- */
    vaWidgetSetPosition_Metropolis(0x70013, 0.93f,  0.2f);
    vaWidgetSetPosition_Metropolis(0x70014, 0.93f,  0.2f);
    vaWidgetSetPosition_Metropolis(0x70015, 0.933f, 0.265f);
    vaWidgetSetPosition_Metropolis(0x70016, 0.93f,  0.13f);
    vaWidgetSetPosition_Metropolis(0x70017, 0.932f, 0.21f);

    vaWidgetSetScale_Metropolis(0x70013, 1.0f,   1.0f);
    vaWidgetSetScale_Metropolis(0x70014, 1.0f,   1.0f);
    vaWidgetSetScale_Metropolis(0x70015, 0.044f, 0.044f);
    vaWidgetSetScale_Metropolis(0x70016, 0.05f,  0.075f);
    vaWidgetSetScale_Metropolis(0x70017, 0.05f,  0.075f);

    vaWidgetSetColor_Metropolis(0x70013, 0x332299de);
    vaWidgetSetColor_Metropolis(0x70014, 0x331465b7);
    vaWidgetSetColor_Metropolis(0x70015, 0x706ec8ff);
    vaWidgetSetColor_Metropolis(0x70016, 0x400000ff);
    vaWidgetSetColor_Metropolis(0x70017, 0x40ff0000);

    uiUpdateTeamStatusPips_Metropolis();   /* lays out the balance strip once */

    vaWidgetSetPosition_Metropolis           (0x70018, 0.905f, 0.078f);
    vaWidgetSetDropShadowOffset_Metropolis   (0x70018, 0.003f, 0.003f);
    vaWidgetSetTextFontMode_Metropolis       (0x70018, 2);
    vaWidgetSetScale_Metropolis              (0x70018, 0.95f, 1.0f);
    vaWidgetSetColor_Metropolis              (0x70018, 0x8066ccff);
    vaWidgetSetText_Metropolis               (0x70018, g_uiTeamNameTextA_Metropolis);
    vaWidgetSetAlignmentFlags_Metropolis     (0x70018, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x70018, 64, 1);

    vaWidgetSetPosition_Metropolis           (0x70019, 0.905f, 0.165f);
    vaWidgetSetDropShadowOffset_Metropolis   (0x70019, 0.003f, 0.003f);
    vaWidgetSetTextFontMode_Metropolis       (0x70019, 2);
    vaWidgetSetScale_Metropolis              (0x70019, 0.95f, 1.0f);
    vaWidgetSetColor_Metropolis              (0x70019, 0x8066ccff);
    vaWidgetSetText_Metropolis               (0x70019, g_uiTeamNameTextB_Metropolis);
    vaWidgetSetAlignmentFlags_Metropolis     (0x70019, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x70019, 64, 1);

    vaWidgetSetTexture_Metropolis(0x70015, 0xed5b);

    /* Insertion order is z-order.  Do not sort. */
    vaAddFrameToContainer_Metropolis(0x70000, 0x70001);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70002);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70003);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70009);
    vaAddFrameToContainer_Metropolis(0x70001, 0x7000a);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70008);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70007);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70006);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70005);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70004);
    vaAddFrameToContainer_Metropolis(0x70001, 0x7000b);
    vaAddFrameToContainer_Metropolis(0x70001, 0x7000c);
    vaAddFrameToContainer_Metropolis(0x70001, 0x7000d);
    vaAddFrameToContainer_Metropolis(0x70001, 0x7000e);
    vaAddFrameToContainer_Metropolis(0x70001, 0x7000f);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70010);
    vaAddFrameToContainer_Metropolis(0x70001, 0x70011);

    vaAddFrameToContainer_Metropolis(0x70000, 0x70012);
    vaAddFrameToContainer_Metropolis(0x70012, 0x70014);
    vaAddFrameToContainer_Metropolis(0x70012, 0x70016);
    vaAddFrameToContainer_Metropolis(0x70012, 0x70017);
    vaAddFrameToContainer_Metropolis(0x70012, 0x70015);
    vaAddFrameToContainer_Metropolis(0x70012, 0x70013);
    vaAddFrameToContainer_Metropolis(0x70012, 0x70018);
    vaAddFrameToContainer_Metropolis(0x70012, 0x70019);

    vaAddFrameToContainer_Metropolis(0x70000, 0x7001a);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x70022);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x7001b);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x7001c);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x7001d);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x7001e);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x7001f);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x70020);
    vaAddFrameToContainer_Metropolis(0x7001a, 0x70021);

    vaSetLayerInActiveGroup_Metropolis(25, 0x70000);

    /* Two branch targets share one "off" tail; see the header. */
    state = g_matchStatePtr_Metropolis;
    if (state != 0 && *(signed char *)((char *)state + 406) != 0)
        vaWidgetSetFrameContainerFlags_Metropolis(0x7000a, 1, 1);
    else
        vaWidgetSetFrameContainerFlags_Metropolis(0x7000a, 1, 0);

    uiSetMenuHandleState_Metropolis(menuHandle, 1);
    uiMenuLifecycleNoop_Metropolis(0);                     /* empty shim */
}
