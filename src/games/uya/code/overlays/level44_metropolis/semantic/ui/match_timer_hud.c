/* Match-timer HUD: construction and per-frame countdown refresh
 * (Task 17, semantic reconstruction -- not linked).
 *
 * ---------------------------------------------------------------------------
 * THIS IS A TRANSIENT POPUP, NOT A PERMANENT CLOCK.
 *
 * `uiShowMatchTimerHud` (0x4a6718, already closed) seeds two `$gp` globals:
 * a tick count at 0x243af8 taken from its second argument, and a latch at
 * 0x243afc cleared to zero.  `uiUpdateMatchTimerHud` decrements the tick count
 * every frame; when it reaches zero the update hides the ROOT container
 * (widget 0x40000) and sets the latch.  The latch then gates the text refresh,
 * so the whole HUD runs for exactly the requested number of frames and then
 * goes quiet.  Reading the update as a permanent match clock -- which its name
 * invites -- gets the control flow backwards.
 *
 * Task 18 spells the setter `uiShowMatchTimerHud_Metropolis(int player, int mode)`.
 * The second argument is NOT a mode: it is stored verbatim into 0x243af8 and
 * counted down.  Recorded, not renamed -- their file is theirs.
 *
 * ---------------------------------------------------------------------------
 * THE PLAYER-COUNT SWAP IS A LAYOUT SELECTION RE-EVALUATED EVERY FRAME.
 *
 * The update's two arms are exact complements over nine widgets:
 *
 *     playerCount == 2 :  {1,2} off   {3,4,5,6,7,8,9} on
 *     otherwise        :  {1,2} on    {3,4,5,6,7,8,9} off
 *
 * and the enter function's own `playerCount == 2` branch places the icon and
 * text at (0.08, 0.874) / (0.248, 0.874) in the two-player case versus
 * (0.58, 0.93) / (0.76, 0.93) otherwise.  Those coordinates agree with the two
 * widget sets: the {3..9} group sits at x = 0.153 and y 0.826..0.9236 (left
 * edge, tall), the {1,2} plates at (0.76, 0.928) (right edge).  Two independent
 * functions describing the same two layouts is the coherence check that makes
 * this reading safe.
 *
 * Widgets 0x4000a (icon) and 0x4000b (text) are never touched by the flag
 * block.  They are always visible; only the backing art swaps.
 *
 * ---------------------------------------------------------------------------
 * `0x1a5f78` IS A MILLISECOND CLOCK.  THIS IS THE DECIDING USE.
 *
 * Task 13 batch 114 named it `g_family2PacketTag` from a single packet-header
 * call site; `directcall_cluster_progress.md` records the conflict and declines
 * to rename.  Here the value is subtracted from a start stamp and the
 * difference divided by 60000 for minutes and 1000 for seconds.  That fixes the
 * unit at MILLISECONDS, not frames -- a 60 Hz frame counter divided by 60000
 * would yield one "minute" every 16.7 real minutes.
 *
 * It agrees with TASK13_HANDOFF's reading of the limit word: `0x34f2e0` is set
 * to `(0x1a6454 & 7) * 300000` or `0x2407b0 * 60000`, i.e. multiples of five
 * minutes and of one minute in milliseconds.  Fourth data point against the
 * packet-tag name.  Still recorded, not renamed.
 *
 * ---------------------------------------------------------------------------
 * A NULL WIDGET REACHES A HELPER THAT DEREFERENCES IT.  NEW SITE KIND.
 *
 * The find-and-act idiom at 0x4a6d68 is the one this cluster has met six times
 * already, but its action is different and worse.  Previous sites stored
 * `sh $0,74($3)` directly through the possibly-null pointer.  This one passes
 * the pointer to `uiWidgetSetPackedFlag` (0x4db320), whose FIRST instruction
 * pair is
 *
 *     beqz $6,0x4db334
 *     lw   $2,12($4)          ; delay slot -- ALWAYS executes
 *
 * so a null widget is both loaded from and stored to at offset 12.  Two further
 * `swc1 $f0,32/36($16)` follow.  Three null accesses, one of them a load.
 * Null is reachable two ways: the widget is absent, or the class predicate
 * rejects it (`$16` is zeroed at 0x4a6dc4).  Retail, unguarded, transcribed.
 *
 * ---------------------------------------------------------------------------
 * ZERO PADDING IS DONE WITH TWO STRING CONSTANTS, NOT `%02i`.
 *
 * The format at 0x243b08 is `"%s%i : %s%i"` and the `%s` slots take either
 * `"0"` (0x243b18) or `""` (0x243b00) depending on whether the field is below
 * ten.  0x243b00 is the SAME object the enter function installs as the text
 * widget's initial content -- one empty string serving two unrelated purposes.
 * Do not give it two names.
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
extern void  vaWidgetSetPosition_Metropolis(int id, float x, float y);     /* 0x4d4e78 */
extern void  vaWidgetSetScale_Metropolis(int id, float x, float y);        /* 0x4d5d40 */
extern void  vaWidgetSetFrameTextureHandle_Metropolis(int id, float h);    /* 0x4d53d0 */
extern void  vaWidgetSetColor_Metropolis(int id, unsigned int color);      /* 0x4d59c0 */
extern void  vaWidgetSetTexture_Metropolis(int id, unsigned long texture); /* 0x4d5a98 */
extern void  vaWidgetSetText_Metropolis(int id, const char *text);         /* 0x4d58e0 */
extern void  vaWidgetSetAlignmentFlags_Metropolis(int id, int h, int v);   /* 0x4d5598 */
extern void  vaWidgetSetFrameContainerFlags_Metropolis(int id, int m, int on); /* 0x4d54a8 */
extern void  vaAddFrameToContainer_Metropolis(int parent, int child);      /* 0x4d60d8 */
extern void  vaSetLayerInActiveGroup_Metropolis(int layer, int id);        /* 0x4d5ed0 */
extern void  uiSetMenuHandleState_Metropolis(void *handle, int state);     /* 0x4d4a28 */
extern int   uiGetMenuHandleState_Metropolis(void *handle);                /* 0x4d4a20 */
extern void *uiGetMatchTimerHudHandle_Metropolis(int unused);              /* 0x4a71c0 */
extern void *uiInitEngineState_Metropolis(void);                           /* 0x4d4628 */
extern void *uiGetEngineCurrentGroupHandle_Metropolis(void *engine);       /* 0x4d4820 */
extern void *uiFindWidgetByIdInGroup_Metropolis(void *group, int id);      /* 0x4d3de0 */
extern void  uiWidgetSetPackedFlag_Metropolis(void *widget, unsigned int mask, int enabled);
                                                                           /* 0x4db320 */
extern int   sprintfLike(char *dst, const char *format, ...);              /* 0x120048 */

extern int  *g_uiPlayerCountPtr_Metropolis;              /* 0x2412a0 -- a POINTER to the count */
extern void *g_uiEngineSingleton_Metropolis;             /* 0x2493d0; state pointer at +4 */
extern int   g_uiTagText_Metropolis;                     /* 0x245eb0 */

extern int           g_uiMatchTimerHudTicks_Metropolis;   /* 0x243af8, gp-17992 */
extern unsigned char g_uiMatchTimerHudExpired_Metropolis;  /* 0x243afc, gp-17988 */
extern unsigned char g_uiMatchTimerHudActive_Metropolis;   /* 0x243afd, gp-17987 */

extern const char g_uiTimerNoPad_Metropolis[];    /* 0x243b00 -- ""            */
extern const char g_uiTimerFormat_Metropolis[];   /* 0x243b08 -- "%s%i : %s%i" */
extern const char g_uiTimerZeroPad_Metropolis[];  /* 0x243b18 -- "0"           */
extern char       g_uiMatchTimerText_Metropolis[];/* 0x248c60 -- format scratch */

/* 0x34f2e0 is spelled `g_matchStateGlobals[]` in semantic/func and
 * `g_netGameplayBlock[]` in semantic/hud.  Keeping the func spelling; only the
 * first two words are touched here. */
extern unsigned char g_matchStateGlobals_Metropolis[];   /* 0x34f2e0 */
extern int           g_family2CurrentTick_Metropolis;    /* 0x1a5f78 -- MILLISECONDS, see header */

#define MATCH_TIME_LIMIT_MS   (*(int *)(g_matchStateGlobals_Metropolis + 0))
#define MATCH_START_STAMP_MS  (*(int *)(g_matchStateGlobals_Metropolis + 4))

/* ==========================================================================
 * uiEnterMatchTimerHud_Metropolis  0x4a67b0  1868 bytes / 467 words
 * proposed: name retained == TSV_symbol 0x4a67b0
 * contract: (void *menuHandle) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 467 of 467 words)
 *
 * Builds twelve widgets under root 0x40000 and installs them on layer 22:
 *
 *     0x40000  frame30   root container
 *     0x40001  frame48   right-layout plate, texture 106, scale 1.15
 *     0x40002  frame48   right-layout plate, texture 107, scale 1.15
 *     0x40003  frame48   left-layout bracket, texture 12, x-scale +1
 *     0x40004  frame48   left-layout bracket, texture 12, x-scale -1  (MIRROR)
 *     0x40005  frame54   left-layout rule, y 0.826
 *     0x40006  frame54   left-layout rule, y 0.840
 *     0x40007  frame54   left-layout rule, y 0.908
 *     0x40008  frame54   left-layout rule, y 0.9236
 *     0x40009  frame54   left-layout backing, scale 0.22 x 0.062
 *     0x4000a  frame54   clock icon, texture 0xec5a
 *     0x4000b  text64    the "MM : SS" string
 *
 * 0x40003 and 0x40004 differ ONLY in the sign of their x scale and in their x
 * position -- one bracket art mirrored into a pair.  Do not fold the two calls.
 *
 * `levelGetTextureProviderBase` is called FOUR SEPARATE TIMES, once per
 * `vaWidgetSetFrameTexture`.  GCC did not common them, so it is not treated as
 * pure; keep four calls.
 *
 * The container-parenting order is 9, 3, 4, 5, 6, 7, 8, 2, 1, a, b -- neither
 * creation order nor id order.  Z-order in this engine follows insertion, so
 * the sequence is load-bearing.
 *
 * `$f20` holds 0.153f for the shared left-layout x through the first half, then
 * is RELOADED with 0.93f inside the `playerCount != 2` arm at 0x4a6cc4 to serve
 * as that arm's shared y.  One callee-saved register, two unrelated roles.
 */
void uiEnterMatchTimerHud_Metropolis(void *menuHandle)
{
    void *engine, *group, *widget;

    uiMenuLifecycleNoop_Metropolis(1);                     /* empty shim */
    g_uiMatchTimerHudActive_Metropolis = 1;

    uiEnsureFrameWidget30_Metropolis(0x40000);
    uiEnsureFrameWidget48_Metropolis(0x40001);
    uiEnsureFrameWidget48_Metropolis(0x40002);
    uiEnsureFrameWidget48_Metropolis(0x40003);
    uiEnsureFrameWidget48_Metropolis(0x40004);
    uiEnsureFrameWidget54_Metropolis(0x40009);
    uiEnsureFrameWidget54_Metropolis(0x40005);
    uiEnsureFrameWidget54_Metropolis(0x40006);
    uiEnsureFrameWidget54_Metropolis(0x40007);
    uiEnsureFrameWidget54_Metropolis(0x40008);
    uiEnsureFrameWidget54_Metropolis(0x4000a);
    uiEnsureTextWidget64_Metropolis (0x4000b);

    vaWidgetSetFrameTexture_Metropolis(0x40003,
        levelGetTextureProviderBase_Metropolis(), 12);
    vaWidgetSetFrameTexture_Metropolis(0x40004,
        levelGetTextureProviderBase_Metropolis(), 12);
    vaWidgetSetFrameTexture_Metropolis(0x40001,
        levelGetTextureProviderBase_Metropolis(), 106);
    vaWidgetSetFrameTexture_Metropolis(0x40002,
        levelGetTextureProviderBase_Metropolis(), 107);

    vaWidgetSetPosition_Metropolis(0x40003, 0.26f,  0.841f);
    vaWidgetSetPosition_Metropolis(0x40004, 0.042f, 0.841f);
    vaWidgetSetPosition_Metropolis(0x40009, 0.153f, 0.874f);
    vaWidgetSetPosition_Metropolis(0x40005, 0.153f, 0.826f);
    vaWidgetSetPosition_Metropolis(0x40006, 0.153f, 0.84f);
    vaWidgetSetPosition_Metropolis(0x40007, 0.153f, 0.908f);
    vaWidgetSetPosition_Metropolis(0x40008, 0.153f, 0.9236f);

    vaWidgetSetScale_Metropolis(0x40005, 0.142f, 0.004f);
    vaWidgetSetScale_Metropolis(0x40006, 0.142f, 0.004f);
    vaWidgetSetScale_Metropolis(0x40007, 0.142f, 0.004f);
    vaWidgetSetScale_Metropolis(0x40008, 0.142f, 0.004f);
    vaWidgetSetScale_Metropolis(0x40003,  1.0f,  1.0f);
    vaWidgetSetScale_Metropolis(0x40004, -1.0f,  1.0f);   /* mirrored twin */
    vaWidgetSetScale_Metropolis(0x40009, 0.22f, 0.062f);

    vaWidgetSetFrameTextureHandle_Metropolis(0x40003, 0.03f);
    vaWidgetSetFrameTextureHandle_Metropolis(0x40004, 0.03f);

    vaWidgetSetPosition_Metropolis(0x40001, 0.76f, 0.928f);
    vaWidgetSetPosition_Metropolis(0x40002, 0.76f, 0.928f);

    vaWidgetSetColor_Metropolis(0x40005, 0x332299de);
    vaWidgetSetColor_Metropolis(0x40006, 0x332299de);
    vaWidgetSetColor_Metropolis(0x40007, 0x332299de);
    vaWidgetSetColor_Metropolis(0x40008, 0x332299de);
    vaWidgetSetColor_Metropolis(0x40003, 0x332299de);
    vaWidgetSetColor_Metropolis(0x40004, 0x332299de);
    vaWidgetSetColor_Metropolis(0x40001, 0x332299de);
    vaWidgetSetColor_Metropolis(0x40002, 0x331465b7);
    vaWidgetSetColor_Metropolis(0x40009, 0x331465b7);

    vaWidgetSetScale_Metropolis(0x40001, 1.15f, 1.15f);
    vaWidgetSetScale_Metropolis(0x40002, 1.15f, 1.15f);
    vaWidgetSetFrameTextureHandle_Metropolis(0x40001, 0.155f);
    vaWidgetSetFrameTextureHandle_Metropolis(0x40002, 0.155f);

    vaWidgetSetColor_Metropolis  (0x4000a, 0x706ec8ff);
    vaWidgetSetTexture_Metropolis(0x4000a, 0xec5a);

    if (*g_uiPlayerCountPtr_Metropolis == 2) {
        vaWidgetSetPosition_Metropolis(0x4000a, 0.08f,  0.874f);
        vaWidgetSetScale_Metropolis   (0x4000a, 0.04f,  0.04f);
        vaWidgetSetPosition_Metropolis(0x4000b, 0.248f, 0.874f);
        vaWidgetSetScale_Metropolis   (0x4000b, 1.0f,   1.0f);
    } else {
        vaWidgetSetPosition_Metropolis(0x4000a, 0.58f,  0.93f);
        vaWidgetSetScale_Metropolis   (0x4000a, 0.04f,  0.04f);
        vaWidgetSetPosition_Metropolis(0x4000b, 0.76f,  0.93f);
        vaWidgetSetScale_Metropolis   (0x4000b, 1.0f,   1.0f);
    }

    vaWidgetSetColor_Metropolis         (0x4000b, 0x8066ccff);
    vaWidgetSetText_Metropolis          (0x4000b, g_uiTimerNoPad_Metropolis);  /* "" */
    vaWidgetSetAlignmentFlags_Metropolis(0x4000b, 2, 3);

    /* Find-and-act on the text widget.  The class predicate uses the TEXT tag
     * (0x245eb0), not the frame tag the sibling HUDs use.  A rejected or absent
     * widget leaves `widget` null and all three accesses below run anyway --
     * see the header.  The `beqzl` at 0x4a6da0 re-zeroes an already-zero
     * register in its annulled delay slot; that is the conditional-expression
     * artefact, not a second assignment. */
    engine = (*(void **)((char *)&g_uiEngineSingleton_Metropolis + 4) != 0)
           ? &g_uiEngineSingleton_Metropolis
           : uiInitEngineState_Metropolis();
    group  = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    widget = uiFindWidgetByIdInGroup_Metropolis(group, 0x4000b);
    if (widget != 0
        && (*(int (**)(void *, int))(*(char **)((char *)widget + 8) + 0x10))(
               widget, g_uiTagText_Metropolis) == 0)
        widget = 0;
    uiWidgetSetPackedFlag_Metropolis(widget, 64, 1);       /* UNGUARDED, retail */
    *(float *)((char *)widget + 36) = 0.005f;              /* UNGUARDED, retail */
    *(float *)((char *)widget + 32) = 0.005f;              /* UNGUARDED, retail */

    /* Insertion order is z-order.  Do not sort. */
    vaAddFrameToContainer_Metropolis(0x40000, 0x40009);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40003);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40004);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40005);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40006);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40007);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40008);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40002);
    vaAddFrameToContainer_Metropolis(0x40000, 0x40001);
    vaAddFrameToContainer_Metropolis(0x40000, 0x4000a);
    vaAddFrameToContainer_Metropolis(0x40000, 0x4000b);

    vaSetLayerInActiveGroup_Metropolis(22, 0x40000);
    uiSetMenuHandleState_Metropolis(menuHandle, 1);
    uiMenuLifecycleNoop_Metropolis(0);                     /* empty shim */
}

/* ==========================================================================
 * uiUpdateMatchTimerHud_Metropolis  0x4a6f00  668 bytes / 167 words
 * proposed: name retained == TSV_symbol 0x4a6f00
 * contract: () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 167 of 167 words)
 *
 * Two phases.  The first ticks the countdown and re-selects the layout; the
 * second reformats the remaining match time into the text widget.  The second
 * phase runs only while the latch at 0x243afc is clear, which is exactly the
 * span the countdown is running -- the frame that zeroes the counter sets the
 * latch, so the digits freeze at whatever the previous frame wrote.
 *
 * THE CLAMP IS A `movz`, AND IT WRITES ON ZERO:
 *
 *     addiu $5,$0,-1
 *     slt   $5,$5,$3          ; $5 = (remaining > -1)
 *     movz  $3,$0,$5          ; $5 == 0  =>  remaining < 0  =>  clamp to 0
 *
 * so `remaining` saturates at zero rather than wrapping.  With NO time limit
 * the limit word is -1 (TASK13_HANDOFF), which makes `remaining` negative from
 * the first frame and the display reads "00 : 00" for the whole popup.  Stated
 * as observed; whether the HUD is ever shown in an unlimited match is decided
 * elsewhere.
 *
 * ARGUMENTS FOUR THROUGH SIX OF THE FORMAT CALL LIVE IN `$6`..`$9`.  The R5900
 * ABI passes eight integer arguments in registers, so `$8` and `$9` are real
 * varargs here, not spills.  `$8` is ALSO the 60000 divisor earlier in the same
 * basic block and is recycled once dead -- reading it as one value across the
 * function gives nonsense.
 *
 * The counter is RE-LOADED from `$gp` after the nine flag calls and before the
 * decrement (0x4a6fdc and 0x4a7090, one per arm).  Writing `g_...--` reproduces
 * that; hoisting the load above the calls does not.
 */
void uiUpdateMatchTimerHud_Metropolis(void)
{
    void *handle;
    int elapsed, remaining, minutes, seconds;
    const char *minutePad, *secondPad;

    if (g_uiMatchTimerHudTicks_Metropolis != 0) {
        if (*g_uiPlayerCountPtr_Metropolis == 2) {
            vaWidgetSetFrameContainerFlags_Metropolis(0x40002, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40001, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40005, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40006, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40007, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40008, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40009, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40003, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40004, 1, 1);
        } else {
            vaWidgetSetFrameContainerFlags_Metropolis(0x40002, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40001, 1, 1);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40005, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40006, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40007, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40008, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40009, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40003, 1, 0);
            vaWidgetSetFrameContainerFlags_Metropolis(0x40004, 1, 0);
        }
        g_uiMatchTimerHudTicks_Metropolis--;
    } else {
        vaWidgetSetFrameContainerFlags_Metropolis(0x40000, 1, 0);  /* hide root */
        g_uiMatchTimerHudExpired_Metropolis = 1;
    }

    if (g_uiMatchTimerHudExpired_Metropolis != 0)
        return;

    handle = uiGetMatchTimerHudHandle_Metropolis(0);
    if (uiGetMenuHandleState_Metropolis(handle) != 1)
        return;

    elapsed   = g_family2CurrentTick_Metropolis - MATCH_START_STAMP_MS;
    remaining = MATCH_TIME_LIMIT_MS - elapsed;
    if (remaining < 0)
        remaining = 0;                       /* movz, see header */

    minutes = remaining / 60000;
    seconds = (remaining % 60000) / 1000;

    minutePad = (minutes < 10) ? g_uiTimerZeroPad_Metropolis
                               : g_uiTimerNoPad_Metropolis;
    secondPad = (seconds < 10) ? g_uiTimerZeroPad_Metropolis
                               : g_uiTimerNoPad_Metropolis;

    sprintfLike(g_uiMatchTimerText_Metropolis, g_uiTimerFormat_Metropolis,
                minutePad, minutes, secondPad, seconds);
    vaWidgetSetText_Metropolis(0x4000b, g_uiMatchTimerText_Metropolis);
}
