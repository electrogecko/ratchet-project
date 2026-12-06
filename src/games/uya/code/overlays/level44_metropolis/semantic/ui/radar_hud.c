/* Radar HUD: the real entry point of the update routine, and the inset build
 * (Task 17, semantic reconstruction -- not linked).
 *
 * ---------------------------------------------------------------------------
 * `uiUpdateRadarHud` IS THE MISSING HEAD OF A FUNCTION ALREADY RECONSTRUCTED.
 *
 * The symbol table splits one routine into two entries:
 *
 *     004a1e80  uiUpdateRadarHud_Metropolis         92 B   TAIL_OR_SHARED_TRANSFER
 *     004a1edc  vaGetCurrentCanvas_JAL_Metropolis 3656 B   RETURN
 *
 * They are one function, 0x4a1e80..0x4a2d23.  `semantic/va/radar_hud_branch.c`
 * (Task 13) already reconstructed the second entry and correctly classified it
 * as "a mislabelled branch target inside the radar-HUD routine".  What it could
 * not see was where the routine actually begins; its note says only that the
 * caller "begins before 0x4a1eb0".  It begins at 0x4a1e80, and that is this
 * file's contribution.
 *
 * The join is decisive -- this is not a register-role guess:
 *
 *   - 0x4a1e80 builds a 176-byte frame and saves $16-$23, $30, $31, $f20.  Its
 *     92-byte extent contains NO epilogue and NO `jr $31`.
 *   - 0x4a1ed4 is `beqz $0,0x4a1ef8` -- an unconditional jump INTO the second
 *     entry's body, 28 bytes past its start.  A tail call would be a `j`/`jr`
 *     to an entry, not a branch into the middle.
 *   - 0x4a1ec8 `beqz $2,0x4a1edc` falls through to the second entry's first
 *     instruction.
 *   - 0x4a1ef8 computes `addu $2,$22,$5` from $22 (set at 0x4a1eb4) and $5 (set
 *     at 0x4a1ed0).  Both live only if the first block ran.
 *   - The second entry restores $16 from `80($29)` -- the exact slot the first
 *     block wrote.
 *
 * ONE REFINEMENT TO THE TASK 13 NOTE, RECORDED NOT EDITED: that file models the
 * routine as `vaGetCurrentCanvas_JAL_Metropolis(int slot)`.  There is no
 * parameter.  `$22` is the RETURN VALUE of `uiGetActiveGroupIndex()` at
 * 0x4a1eb4, so the true signature takes void.  Their file is Task 13's; the
 * correction is recorded here rather than applied there.
 *
 * The ~890 unreachable instructions past 0x4a1f08 are analysed in that file and
 * are not repeated here.
 *
 * ---------------------------------------------------------------------------
 * A `beqzl` WHOSE TARGET IS ITS OWN FALL-THROUGH IS A CONDITIONAL MOVE.
 *
 * `uiEnterRadarInsetHud` contains this three times:
 *
 *     4a2fd8:  beqzl $2,0x4a2fe0        ; target == the instruction after the slot
 *     4a2fdc:  daddu $16,$0,$0          ; delay slot -- runs ONLY when taken
 *     4a2fe0:  ...
 *
 * Control flow is identical either way; the branch exists purely to gate its
 * delay slot.  It means `if (pred == 0) widget = 0;` and nothing else.  Model
 * branch-likely correctly and this falls out; model it as an ordinary branch
 * and the assignment runs unconditionally, zeroing the widget on every call and
 * making all three null-store sites below fire every frame.
 *
 * ---------------------------------------------------------------------------
 * THE INSET COLOUR IS ASSEMBLED BYTE BY BYTE, THREE TIMES, FROM ONE ADDRESS.
 *
 * Each of the three inset widgets gets its colour built as
 *
 *     (b[3] << 24) | (b[2] << 16) | (b[1] << 8) | b[0]
 *
 * from four `lbu`s at 0x3b78e0 -- and all three read the SAME four bytes
 * (`80 80 80 40`, i.e. 0x40808080).  GCC emitted the four loads and three
 * shift/or chains three times over rather than commoning them, which says the
 * source reads a `char[4]` whose alignment it cannot prove.  Three identical
 * blocks; none folded.
 *
 * ---------------------------------------------------------------------------
 * Widgets 0x80001 and 0x80002 are point reflections of each other about the
 * screen centre: positions (0.8333, 0.25) and (0.1667, 0.75), scales
 * (-0.3333, -0.5) and (+0.3333, +0.5).  The negative scale is a 180-degree
 * flip, not a mistake.  Not folded.
 *
 * Three more unguarded null stores: `sw $2,80($16)` runs on the path where the
 * widget lookup failed or the class predicate rejected it.  Running total for
 * this cluster: ten.
 * ---------------------------------------------------------------------------
 */
#include "uya_overlay_types.h"

extern int   uiGetActiveGroupIndex_Metropolis(void);                       /* 0x4d5e90 */
extern void  uiMenuLifecycleNoop_Metropolis(int arg);                      /* 0x4d4e70, EMPTY SHIM */
extern void  uiHideRadarHud_Metropolis(int slot);                          /* 0x4a0600 */
extern void  uiEnsureFrameWidget30_Metropolis(int id);                     /* 0x49bf58 */
extern void  uiEnsureFrameWidget54_Metropolis(int id);                     /* 0x49c228 */
extern void  uiSelectActiveGroup_Metropolis(int group);                    /* 0x4d5e48 */
extern void *uiGetRadarImageProvider_Metropolis(int which);                /* 0x4a0270 */
extern void  vaWidgetSetPosition_Metropolis(int id, float x, float y);     /* 0x4d4e78 */
extern void  vaWidgetSetScale_Metropolis(int id, float x, float y);        /* 0x4d5d40 */
extern void  vaWidgetSetColor_Metropolis(int id, unsigned int color);      /* 0x4d59c0 */
extern void  vaWidgetSetTexture_Metropolis(int id, unsigned long texture); /* 0x4d5a98 */
extern void  vaAddFrameToContainer_Metropolis(int parent, int child);      /* 0x4d60d8 */
extern void  vaSetLayerInActiveGroup_Metropolis(int layer, int id);        /* 0x4d5ed0 */
extern void  uiSetMenuHandleState_Metropolis(void *handle, int state);     /* 0x4d4a28 */
extern void *uiInitEngineState_Metropolis(void);                           /* 0x4d4628 */
extern void *uiGetEngineCurrentGroupHandle_Metropolis(void *engine);       /* 0x4d4820 */
extern void *uiFindWidgetByIdInGroup_Metropolis(void *group, int id);      /* 0x4d3de0 */

extern int  *g_uiPlayerCountPtr_Metropolis;              /* 0x2412a0 -- a POINTER to the count */
extern void *g_uiEngineSingleton_Metropolis;             /* 0x2493d0; state pointer at +4 */
extern int   g_uiFrameWidgetClassTag_Metropolis;         /* 0x245e80, gp-8896 */

extern unsigned char g_uiRadarInsetHudActive_Metropolis; /* 0x243a4c, gp-18164 */

/* semantic/va/radar_hud_branch.c spells these `g_radarCooldown` and
 * `g_radarSuppress`.  Same objects; that file is Task 13's. */
extern int         g_uiRadarCooldown_Metropolis[];       /* 0x243a10, gp-18224, one word per slot */
extern signed char g_uiRadarSuppress_Metropolis[];       /* 0x243a20, gp-18208, one byte per slot */

extern unsigned char g_uiRadarInsetColor_Metropolis[4];  /* 0x3b78e0 -- 80 80 80 40 */

/* --- additionally used by uiEnterRadarHud ------------------------------- */
extern void *guiGetScratchHeapBase_Metropolis(int which);                  /* 0x4c6708 */
extern void  uiSetRadarImageProviderSource_Metropolis(void *provider, void *base, int flags);
                                                                           /* 0x4a0558 */
extern void  vaCreateWidgetFrameContainer_Metropolis(int id);              /* 0x4d6c88 */
extern int   uiTryResolveRadarMobyPosition_Metropolis(void *moby, float *x, float *y);
                                                                           /* 0x4a0b30 */
extern float uiRadarGetMobyIndexMapRotation_Metropolis(void *moby);        /* 0x4a1a00 */
extern void  vaWidgetSetRotation_Metropolis(int id, float angle);          /* 0x4d52f8 */
extern const char *vaUiMsgStringFunc_Metropolis(int messageId);            /* 0x45b988 */
extern void  vaWidgetSetText_Metropolis(int id, const char *text);         /* 0x4d58e0 */
extern void  vaWidgetSetAlignmentFlags_Metropolis(int id, int h, int v);   /* 0x4d5598 */
extern void  vaWidgetSetDropShadowOffset_Metropolis(int id, float x, float y); /* 0x4d5130 */
extern void  vaWidgetSetFrameContainerFlags_Metropolis(int id, int m, int on); /* 0x4d54a8 */

extern unsigned char g_uiRadarHudActive_Metropolis;      /* 0x243a24, gp-18204 */

/* Five four-byte colour tables.  Read the variant note in the header before
 * assuming any of these is a plain 32-bit colour: two of them are consumed
 * three bytes at a time. */
extern unsigned char g_uiRadarColorObjA_Metropolis[4];   /* 0x3b77f0 -- 10 10 80 00 */
extern unsigned char g_uiRadarColorObjB_Metropolis[4];   /* 0x3b77f8 -- 66 00 00 00 */
extern unsigned char g_uiRadarColorSelf_Metropolis[4];   /* 0x3b7808 -- ff ff ff 80 */
extern unsigned char g_uiRadarColorMate_Metropolis[4];   /* 0x3b7810 -- 00 ff 00 80 */
extern unsigned char g_uiRadarColorPlate_Metropolis[4];  /* 0x3b7818 -- ff ff ff 35 */

/* 0x34f2e0 is spelled `g_matchStateGlobals[]` in semantic/func and
 * `g_netGameplayBlock[]` in semantic/hud.  Keeping the func spelling. */
extern unsigned char g_matchStateGlobals_Metropolis[];   /* 0x34f2e0 */

#define MATCH_TEAM_TABLE  (*(char **)(g_matchStateGlobals_Metropolis + 524))

/* Variant A: alpha comes from byte 3 of the table. */
#define RADAR_COLOR_A(t) ( ((unsigned int)(t)[3] << 24)                     \
                         | ((unsigned int)(t)[2] << 16)                     \
                         | ((unsigned int)(t)[1] <<  8)                     \
                         |  (unsigned int)(t)[0] )

/* Variant B: byte 3 is NEVER READ; alpha is the constant 0x60. */
#define RADAR_COLOR_B(t) ( 0x60000000u                                      \
                         | ((unsigned int)(t)[2] << 16)                     \
                         | ((unsigned int)(t)[1] <<  8)                     \
                         |  (unsigned int)(t)[0] )

/* ==========================================================================
 * uiUpdateRadarHud_Metropolis  0x4a1e80  92 bytes / 23 words
 * proposed: name retained == TSV_symbol 0x4a1e80
 * contract: () -> void   (NOT (int slot) -- see the header)
 * confidence: high for the boundary finding and the nine reachable instructions
 * matchable: yes, but only as part of the whole 0x4a1e80..0x4a2d23 routine
 * elisions: none (listed 23 of 23 words)
 *
 * The cooldown word is decremented unconditionally in a delay slot and stored
 * back only on the nonzero path:
 *
 *     4a1ec8:  beqz  $2,0x4a1edc
 *     4a1ecc:  addiu $2,$2,-1        ; ALWAYS executes
 *     4a1ed4:  beqz  $0,0x4a1ef8
 *     4a1ed8:  sw    $2,0($3)        ; ALWAYS executes, but only on this path
 *
 * Cooldown expired: fall into the body head, which hides the radar and FORCES
 * the suppress byte to 1.  Cooldown running: decrement, store, and jump PAST
 * that store to the test.  So the suppress byte is a genuine test on one path
 * and a constant 1 on the other -- which is what makes the rest of the routine
 * dead.  See va/radar_hud_branch.c for that argument in full.
 */
void uiUpdateRadarHud_Metropolis(void)
{
    int slot = uiGetActiveGroupIndex_Metropolis();

    if (g_uiRadarCooldown_Metropolis[slot] == 0) {
        /* falls through into 0x4a1edc */
        uiHideRadarHud_Metropolis(-1);
        g_uiRadarSuppress_Metropolis[slot] = 1;
    } else {
        g_uiRadarCooldown_Metropolis[slot]--;
        /* jumps to 0x4a1ef8, past the store above */
    }

    if (g_uiRadarSuppress_Metropolis[slot] != 0)
        return;

    /* 0x4a1f08..0x4a2cf0 is unreachable on both paths above.  Body recorded as
     * prose in semantic/va/radar_hud_branch.c; not repeated here. */
}

/* ==========================================================================
 * uiEnterRadarInsetHud_Metropolis  0x4a2e88  952 bytes / 238 words
 * proposed: name retained == TSV_symbol 0x4a2e88
 * contract: (void *menuHandle) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 238 of 238 words)
 *
 * Four widgets: root 0x80000 plus three inset panels 0x80001..0x80003.
 *
 * The active group is selected up front with `uiSelectActiveGroup(count < 2 ? 0
 * : 4)`, built as `movn $4,$0,$2` -- **`movn` writes on NONZERO**, and its
 * condition is `playerCount < 2`, so the ZERO argument is the one-player case.
 * Reading `movn` as "writes on zero" inverts it and sends single-player to
 * group 4.
 *
 * Each panel then repeats the same six steps.  The image-provider argument is
 * 1, 2, 1 -- the third panel reuses the FIRST provider, it does not continue
 * the sequence.  All three set texture 1.
 */
void uiEnterRadarInsetHud_Metropolis(void *menuHandle)
{
    void *engine, *group, *widget;
    unsigned int color;

    g_uiRadarInsetHudActive_Metropolis = 1;
    uiMenuLifecycleNoop_Metropolis(1);                     /* empty shim */

    uiEnsureFrameWidget30_Metropolis(0x80000);
    uiEnsureFrameWidget54_Metropolis(0x80001);
    uiEnsureFrameWidget54_Metropolis(0x80002);
    uiEnsureFrameWidget54_Metropolis(0x80003);

    /* movn writes on nonzero: fewer than two players selects group 0. */
    uiSelectActiveGroup_Metropolis(*g_uiPlayerCountPtr_Metropolis < 2 ? 0 : 4);

    /* ---- panel 1 ------------------------------------------------------- */
    color = ((unsigned int)g_uiRadarInsetColor_Metropolis[3] << 24)
          | ((unsigned int)g_uiRadarInsetColor_Metropolis[2] << 16)
          | ((unsigned int)g_uiRadarInsetColor_Metropolis[1] << 8)
          |  (unsigned int)g_uiRadarInsetColor_Metropolis[0];
    vaWidgetSetColor_Metropolis   (0x80001, color);
    vaWidgetSetPosition_Metropolis(0x80001,  0.8333333f,  0.25f);
    vaWidgetSetScale_Metropolis   (0x80001, -0.3333333f, -0.5f);

    engine = (*(void **)((char *)&g_uiEngineSingleton_Metropolis + 4) != 0)
           ? &g_uiEngineSingleton_Metropolis
           : uiInitEngineState_Metropolis();
    group  = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    widget = uiFindWidgetByIdInGroup_Metropolis(group, 0x80001);
    if (widget != 0
        && (*(int (**)(void *, int))(*(char **)((char *)widget + 8) + 0x10))(
               widget, g_uiFrameWidgetClassTag_Metropolis) == 0)
        widget = 0;                                        /* beqzl-as-cmove */
    *(void **)((char *)widget + 80) =
        uiGetRadarImageProvider_Metropolis(1);             /* UNGUARDED, retail */
    vaWidgetSetTexture_Metropolis(0x80001, 1);

    /* ---- panel 2 ------------------------------------------------------- */
    color = ((unsigned int)g_uiRadarInsetColor_Metropolis[3] << 24)
          | ((unsigned int)g_uiRadarInsetColor_Metropolis[2] << 16)
          | ((unsigned int)g_uiRadarInsetColor_Metropolis[1] << 8)
          |  (unsigned int)g_uiRadarInsetColor_Metropolis[0];
    vaWidgetSetColor_Metropolis   (0x80002, color);
    vaWidgetSetPosition_Metropolis(0x80002, 0.16666667f, 0.75f);
    vaWidgetSetScale_Metropolis   (0x80002, 0.33333334f, 0.5f);

    engine = (*(void **)((char *)&g_uiEngineSingleton_Metropolis + 4) != 0)
           ? &g_uiEngineSingleton_Metropolis
           : uiInitEngineState_Metropolis();
    group  = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    widget = uiFindWidgetByIdInGroup_Metropolis(group, 0x80002);
    if (widget != 0
        && (*(int (**)(void *, int))(*(char **)((char *)widget + 8) + 0x10))(
               widget, g_uiFrameWidgetClassTag_Metropolis) == 0)
        widget = 0;
    *(void **)((char *)widget + 80) =
        uiGetRadarImageProvider_Metropolis(2);             /* UNGUARDED, retail */
    vaWidgetSetTexture_Metropolis(0x80002, 1);

    /* ---- panel 3 ------------------------------------------------------- */
    color = ((unsigned int)g_uiRadarInsetColor_Metropolis[3] << 24)
          | ((unsigned int)g_uiRadarInsetColor_Metropolis[2] << 16)
          | ((unsigned int)g_uiRadarInsetColor_Metropolis[1] << 8)
          |  (unsigned int)g_uiRadarInsetColor_Metropolis[0];
    vaWidgetSetColor_Metropolis   (0x80003, color);
    vaWidgetSetPosition_Metropolis(0x80003, 0.75f, 0.95f);
    vaWidgetSetScale_Metropolis   (0x80003, 0.5f,  0.9f);

    engine = (*(void **)((char *)&g_uiEngineSingleton_Metropolis + 4) != 0)
           ? &g_uiEngineSingleton_Metropolis
           : uiInitEngineState_Metropolis();
    group  = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    widget = uiFindWidgetByIdInGroup_Metropolis(group, 0x80003);
    if (widget != 0
        && (*(int (**)(void *, int))(*(char **)((char *)widget + 8) + 0x10))(
               widget, g_uiFrameWidgetClassTag_Metropolis) == 0)
        widget = 0;
    *(void **)((char *)widget + 80) =
        uiGetRadarImageProvider_Metropolis(1);             /* provider 1 AGAIN */
    vaWidgetSetTexture_Metropolis(0x80003, 1);

    vaAddFrameToContainer_Metropolis(0x80000, 0x80001);
    vaAddFrameToContainer_Metropolis(0x80000, 0x80002);
    vaAddFrameToContainer_Metropolis(0x80000, 0x80003);

    vaSetLayerInActiveGroup_Metropolis(0, 0x80000);
    uiSetMenuHandleState_Metropolis(menuHandle, 1);
    uiMenuLifecycleNoop_Metropolis(0);                     /* empty shim */
}

/* ==========================================================================
 * uiEnterRadarHud_Metropolis  0x4a0cb8  3088 bytes / 772 words
 * proposed: name retained == TSV_symbol 0x4a0cb8
 * contract: (void *menuHandle) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 772 of 772 words)
 *
 * ## TWO COLOUR-ASSEMBLY VARIANTS FROM FIVE TABLES.  THIS IS THE TRAP.
 *
 * Colours are never loaded with `lw`.  They are built from four (or three)
 * `lbu`s and a shift/or chain, and there are TWO different chains:
 *
 *   variant A  (b[3]<<24)|(b[2]<<16)|(b[1]<<8)|b[0]      alpha from the table
 *              0x3b7818 -> 0x35ffffff   plate
 *              0x3b7808 -> 0x80ffffff   self blip
 *              0x3b7810 -> 0x8000ff00   team blip
 *
 *   variant B  0x60000000|(b[2]<<16)|(b[1]<<8)|b[0]      alpha FORCED to 0x60
 *              0x3b77f0 -> 0x60801010   objective, state off
 *              0x3b77f8 -> 0x60000066   objective, state on
 *
 * **Variant B never reads byte 3.**  0x3b77f0 and 0x3b77f8 both hold 0x00 there,
 * so a single "read four bytes" helper would produce 0x00801010 / 0x00000066 --
 * fully transparent -- instead of the intended 0x60 alpha.  The 0x60000000 lives
 * in `$18`, set ONCE at 0x4a1388 and reused at 0x4a1468 and 0x4a14ac across two
 * branches; `$17` and `$19` likewise carry table bases across arms.  Resolve
 * every colour site against the listing; do not introduce one shared helper.
 *
 * ## WIDGET 0x5000a HAS ITS COLOUR SET TWICE; 0x50009 ONLY ONCE
 *
 * 0x50009 takes one colour, selected on `table[+136]`.  0x5000a takes an
 * unconditional colour from 0x3b77f8 at 0x4a1474 and then a SECOND one at
 * 0x4a14b8/0x4a14e8 selected on `table[+140]`.  When that selector is nonzero
 * the second call writes the identical colour -- a redundant call on one path
 * and a real override on the other.  The two widgets look like a pair and are
 * not one.  Not folded.
 *
 * ## THREE LOOPS, SAME LENGTH, THREE DIFFERENT BODIES
 *
 *     0x5000b..0x50012  blips     texture 0xed34, scale 0.05 x 0.062,
 *                                 resolves a position and hides on failure
 *     0x5001b..0x50022  labels    texture 0xed36, scale 0.05 x 0.062
 *     0x50013..0x5001a  markers   texture 0xed35, scale 0.035 x 0.0434
 *
 * All three are eight widgets wide.  The first uses `beqzl` with the team-table
 * reload in its annulled delay slot, carries a byte offset stepping by 4, and
 * contains the only conditional inside a loop in this function.  The other two
 * use ordinary `beqz` and issue their calls in a DIFFERENT ORDER from the first
 * (scale, flags(1,0), flags(64,1), shadow, alignment versus scale, alignment,
 * flags(64,1), shadow).  Three near-identical loops; none folded.
 *
 * ## THE PROVIDER HANDSHAKE RUNS TWICE, IDENTICALLY
 *
 * `uiGetRadarImageProvider(0)` / `guiGetScratchHeapBase(0)` /
 * `uiSetRadarImageProviderSource(p, base, 0)` appears twice, straddling the
 * lifecycle shim, with identical arguments.  Retail; not folded.
 */
void uiEnterRadarHud_Metropolis(void *menuHandle)
{
    void *engine, *group, *widget, *provider;
    char *team;
    float px, py;
    int id, off;

    provider = uiGetRadarImageProvider_Metropolis(0);
    uiSetRadarImageProviderSource_Metropolis(
        provider, guiGetScratchHeapBase_Metropolis(0), 0);

    g_uiRadarHudActive_Metropolis = 1;
    uiMenuLifecycleNoop_Metropolis(1);                     /* empty shim */

    /* The same three calls again, same arguments.  Retail. */
    provider = uiGetRadarImageProvider_Metropolis(0);
    uiSetRadarImageProviderSource_Metropolis(
        provider, guiGetScratchHeapBase_Metropolis(0), 0);

    vaCreateWidgetFrameContainer_Metropolis(0x50000);

    uiEnsureFrameWidget30_Metropolis(0x50001);
    uiEnsureFrameWidget30_Metropolis(0x50002);
    uiEnsureFrameWidget30_Metropolis(0x50003);
    uiEnsureFrameWidget30_Metropolis(0x50004);
    uiEnsureFrameWidget30_Metropolis(0x50005);
    uiEnsureFrameWidget54_Metropolis(0x50006);
    uiEnsureFrameWidget54_Metropolis(0x50007);
    uiEnsureFrameWidget54_Metropolis(0x50009);
    uiEnsureFrameWidget54_Metropolis(0x5000a);
    uiEnsureFrameWidget54_Metropolis(0x5000b);
    uiEnsureFrameWidget54_Metropolis(0x5000c);
    uiEnsureFrameWidget54_Metropolis(0x5000d);
    uiEnsureFrameWidget54_Metropolis(0x5000e);
    uiEnsureFrameWidget54_Metropolis(0x5000f);
    uiEnsureFrameWidget54_Metropolis(0x50010);
    uiEnsureFrameWidget54_Metropolis(0x50011);
    uiEnsureFrameWidget54_Metropolis(0x50012);
    uiEnsureFrameWidget54_Metropolis(0x50008);   /* OUT OF ORDER, retail */
    uiEnsureFrameWidget54_Metropolis(0x50013);
    uiEnsureFrameWidget54_Metropolis(0x50014);
    uiEnsureFrameWidget54_Metropolis(0x50015);
    uiEnsureFrameWidget54_Metropolis(0x50016);
    uiEnsureFrameWidget54_Metropolis(0x50017);
    uiEnsureFrameWidget54_Metropolis(0x50018);
    uiEnsureFrameWidget54_Metropolis(0x50019);
    uiEnsureFrameWidget54_Metropolis(0x5001a);
    uiEnsureFrameWidget54_Metropolis(0x5001b);
    uiEnsureFrameWidget54_Metropolis(0x5001c);
    uiEnsureFrameWidget54_Metropolis(0x5001d);
    uiEnsureFrameWidget54_Metropolis(0x5001e);
    uiEnsureFrameWidget54_Metropolis(0x5001f);
    uiEnsureFrameWidget54_Metropolis(0x50020);
    uiEnsureFrameWidget54_Metropolis(0x50021);
    uiEnsureFrameWidget54_Metropolis(0x50022);
    uiEnsureTextWidget64_Metropolis (0x50023);
    uiEnsureTextWidget64_Metropolis (0x50024);

    /* ---- the map plate ------------------------------------------------- */
    vaWidgetSetPosition_Metropolis(0x50006, 0.5f, 0.52f);
    vaWidgetSetColor_Metropolis   (0x50006, RADAR_COLOR_A(g_uiRadarColorPlate_Metropolis));
    vaWidgetSetScale_Metropolis   (0x50006, 0.8f, 0.7f);

    engine = (*(void **)((char *)&g_uiEngineSingleton_Metropolis + 4) != 0)
           ? &g_uiEngineSingleton_Metropolis
           : uiInitEngineState_Metropolis();
    group  = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    widget = uiFindWidgetByIdInGroup_Metropolis(group, 0x50006);
    if (widget != 0
        && (*(int (**)(void *, int))(*(char **)((char *)widget + 8) + 0x10))(
               widget, g_uiFrameWidgetClassTag_Metropolis) == 0)
        widget = 0;                                        /* beqzl-as-cmove */
    *(void **)((char *)widget + 80) =
        uiGetRadarImageProvider_Metropolis(0);             /* UNGUARDED, retail */
    vaWidgetSetTexture_Metropolis(0x50006, 1);

    /* ---- the two captions ---------------------------------------------- */
    vaWidgetSetText_Metropolis(0x50023, vaUiMsgStringFunc_Metropolis(4773));
    vaWidgetSetText_Metropolis(0x50024, vaUiMsgStringFunc_Metropolis(4774));
    vaWidgetSetColor_Metropolis(0x50023, 0x8066ccff);
    vaWidgetSetColor_Metropolis(0x50024, 0x8066ccff);
    vaWidgetSetPosition_Metropolis(0x50023, 0.5f, 0.9f);
    vaWidgetSetPosition_Metropolis(0x50024, 0.5f, 0.14f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50023, 1, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50024, 1, 0);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50023, 64, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50024, 64, 1);

    /* ---- self and team blips ------------------------------------------- */
    vaWidgetSetPosition_Metropolis(0x50007, 0.0f, 0.0f);
    vaWidgetSetColor_Metropolis   (0x50007, RADAR_COLOR_A(g_uiRadarColorSelf_Metropolis));
    vaWidgetSetScale_Metropolis   (0x50007, 0.075f, 0.093f);
    vaWidgetSetTexture_Metropolis (0x50007, 0xed1c);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50007, 1, 1);

    vaWidgetSetPosition_Metropolis(0x50008, 0.0f, 0.0f);
    vaWidgetSetColor_Metropolis   (0x50008, RADAR_COLOR_A(g_uiRadarColorMate_Metropolis));
    vaWidgetSetScale_Metropolis   (0x50008, 0.05f, 0.062f);
    vaWidgetSetTexture_Metropolis (0x50008, 0xed1c);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50008, 1, 1);

    /* ---- objective marker 0x50009 -------------------------------------- */
    team = MATCH_TEAM_TABLE;
    uiTryResolveRadarMobyPosition_Metropolis(*(void **)(team + 64), &px, &py);
    vaWidgetSetPosition_Metropolis(0x50009, px, py);       /* result IGNORED here */
    vaWidgetSetScale_Metropolis   (0x50009, 0.05f, 0.062f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50009, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x50009, 64, 1);
    vaWidgetSetDropShadowOffset_Metropolis   (0x50009, 0.002f, 0.002f);
    vaWidgetSetAlignmentFlags_Metropolis     (0x50009, 3, 3);
    vaWidgetSetTexture_Metropolis            (0x50009, 0xed33);
    team = MATCH_TEAM_TABLE;
    vaWidgetSetRotation_Metropolis(0x50009,
        uiRadarGetMobyIndexMapRotation_Metropolis(*(void **)(team + 64)));

    team = MATCH_TEAM_TABLE;
    if (*(int *)(team + 136) != 0)
        vaWidgetSetColor_Metropolis(0x50009, RADAR_COLOR_B(g_uiRadarColorObjB_Metropolis));
    else
        vaWidgetSetColor_Metropolis(0x50009, RADAR_COLOR_B(g_uiRadarColorObjA_Metropolis));

    /* ---- objective marker 0x5000a -------------------------------------- */
    team = MATCH_TEAM_TABLE;
    uiTryResolveRadarMobyPosition_Metropolis(*(void **)(team + 68), &px, &py);
    vaWidgetSetPosition_Metropolis(0x5000a, px, py);
    vaWidgetSetScale_Metropolis   (0x5000a, 0.05f, 0.062f);
    vaWidgetSetFrameContainerFlags_Metropolis(0x5000a, 1, 1);
    vaWidgetSetFrameContainerFlags_Metropolis(0x5000a, 64, 1);
    vaWidgetSetDropShadowOffset_Metropolis   (0x5000a, 0.002f, 0.002f);
    vaWidgetSetAlignmentFlags_Metropolis     (0x5000a, 3, 3);
    vaWidgetSetTexture_Metropolis            (0x5000a, 0xed33);
    team = MATCH_TEAM_TABLE;
    vaWidgetSetRotation_Metropolis(0x5000a,
        uiRadarGetMobyIndexMapRotation_Metropolis(*(void **)(team + 68)));

    /* Unconditional, then overwritten below.  Both calls are retail. */
    vaWidgetSetColor_Metropolis(0x5000a, RADAR_COLOR_B(g_uiRadarColorObjB_Metropolis));

    team = MATCH_TEAM_TABLE;
    if (*(int *)(team + 140) != 0)
        vaWidgetSetColor_Metropolis(0x5000a, RADAR_COLOR_B(g_uiRadarColorObjB_Metropolis));
    else
        vaWidgetSetColor_Metropolis(0x5000a, RADAR_COLOR_B(g_uiRadarColorObjA_Metropolis));

    /* ---- blip loop: the only loop here with a conditional inside -------- */
    off = 0;
    for (id = 0x5000b; id <= 0x50012; id++) {
        team = MATCH_TEAM_TABLE;                           /* re-read each pass */
        if (uiTryResolveRadarMobyPosition_Metropolis(
                *(void **)(team + off + 96), &px, &py) != 0) {
            vaWidgetSetPosition_Metropolis(id, px, py);
            vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 1);
        } else {
            vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 0);
        }
        vaWidgetSetScale_Metropolis           (id, 0.05f, 0.062f);
        off += 4;
        vaWidgetSetAlignmentFlags_Metropolis  (id, 3, 3);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 64, 1);
        vaWidgetSetDropShadowOffset_Metropolis(id, 0.002f, 0.002f);
        vaWidgetSetTexture_Metropolis         (id, 0xed34);
    }

    /* ---- label loop: note the different call order --------------------- */
    for (id = 0x5001b; id <= 0x50022; id++) {
        vaWidgetSetScale_Metropolis           (id, 0.05f, 0.062f);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 64, 1);
        vaWidgetSetDropShadowOffset_Metropolis(id, 0.002f, 0.002f);
        vaWidgetSetAlignmentFlags_Metropolis  (id, 3, 3);
        vaWidgetSetTexture_Metropolis         (id, 0xed36);
    }

    /* ---- marker loop: same order as the labels, different constants ---- */
    for (id = 0x50013; id <= 0x5001a; id++) {
        vaWidgetSetScale_Metropolis           (id, 0.035f, 0.0434f);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 1, 0);
        vaWidgetSetFrameContainerFlags_Metropolis(id, 64, 1);
        vaWidgetSetDropShadowOffset_Metropolis(id, 0.002f, 0.002f);
        vaWidgetSetAlignmentFlags_Metropolis  (id, 3, 3);
        vaWidgetSetTexture_Metropolis         (id, 0xed35);
    }

    /* ---- parenting; insertion order is z-order ------------------------- */
    vaAddFrameToContainer_Metropolis(0x50001, 0x50006);
    vaAddFrameToContainer_Metropolis(0x50001, 0x50007);
    vaAddFrameToContainer_Metropolis(0x50001, 0x50008);
    vaAddFrameToContainer_Metropolis(0x50001, 0x50009);
    vaAddFrameToContainer_Metropolis(0x50001, 0x5000a);

    for (id = 0x5000b; id <= 0x50012; id++)
        vaAddFrameToContainer_Metropolis(0x50002, id);
    for (id = 0x5001b; id <= 0x50022; id++)
        vaAddFrameToContainer_Metropolis(0x50003, id);
    for (id = 0x50013; id <= 0x5001a; id++)
        vaAddFrameToContainer_Metropolis(0x50004, id);

    vaAddFrameToContainer_Metropolis(0x50005, 0x50023);
    vaAddFrameToContainer_Metropolis(0x50005, 0x50024);

    vaAddFrameToContainer_Metropolis(0x50000, 0x50001);
    vaAddFrameToContainer_Metropolis(0x50000, 0x50002);
    vaAddFrameToContainer_Metropolis(0x50000, 0x50003);
    vaAddFrameToContainer_Metropolis(0x50000, 0x50004);
    vaAddFrameToContainer_Metropolis(0x50000, 0x50005);

    vaSetLayerInActiveGroup_Metropolis(23, 0x50000);
    uiSetMenuHandleState_Metropolis(menuHandle, 1);
    uiHideRadarHud_Metropolis(-1);                         /* immediately hidden */
    uiMenuLifecycleNoop_Metropolis(0);                     /* empty shim */
}
