/* Recovered match-HUD end-state message draw callback (Task 18, gui/hud/matchHud
 * cluster -- not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define MSG_END_STATE_FMT 7071
#define MSG_END_DEFAULT   6238

extern int g_hudSuppressOneFrame;        /* 0x248398 */
extern int g_matchEndStateActor;         /* 0x1fdb10 -- 0x1fd968 + 424 */
extern int g_matchEndStateKind;          /* 0x34f4cc */
extern int *g_playerCountPtr;            /* **0x2412a0 */
extern int g_matchHudListMode;           /* 0x2415f0 */
extern int g_guiBracketStyle;            /* 0x242a94 -- shared with guiDrawHudBracketCorners */
extern int g_screenWidth;                /* 0x240480 */
extern int g_screenHeight;               /* 0x240484 */
extern unsigned char g_matchEndDefaultFmt[]; /* 0x2465c8 */

extern void *vaUiMsgStringFunc_Metropolis(int id);                        /* 0x45b988 */
extern void *matchHudGetEndStateActorLabelString_Metropolis(int index);   /* 0x531d88 */
extern int sprintfLike(char *d, const char *f, ...);                      /* 0x120048 */
extern int fontGetTextWidthUnitScale_Metropolis(const void *t, int slot); /* 0x4560e0 */
extern void matchHudListModeSet_0x4534e8(int mode);
extern void renderFillScreenBand_0x44dea8(int top, int bottom, int left, int right,
                                          int alpha, unsigned int color);
extern void uiDrawHudBracket_0x469010(int alpha, unsigned int color, float top,
                                      float bottom, float left, float right);
extern void vaFontPrintFunc_Metropolis(unsigned int color, const char *t, int len,
                                       int a7, int a8, unsigned int a9,
                                       float x, float y, float f14, float f15,
                                       float f16, float f17);             /* 0x453b80 */

/* matchHudDrawEndStateMessageCallback_Metropolis  0x535528  920 bytes / 230 instructions
 * name     : TSV name retained.
 * contract : (void) -> int      (always 0)
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x44dea8` and `0x469010` are outside this task's scope; their argument
 *            roles are read from the coordinate arithmetic feeding them. The two layout
 *            variants' offsets are transcribed.
 *
 * ## A THIRD WAY TO GET A TOP-BIT-SET CONSTANT INTO A REGISTER CLEANLY
 *
 *     lui   $17,0x8066 / ori $17,$17,0xccff   ; 0x8066ccff, sign-extends
 *     ...
 *     dsll32 $4,$17,0x0
 *     dsrl32 $4,$4,0x0                        ; ZERO-extend to 64 bits
 *
 * Batch 34 established that `lui`/`ori` is fine when the consumer reads only the low
 * word, and `dli`/`dsll`/`ori` is needed when the upper half must be zero. This is the
 * third option: build it the cheap way and clear the upper half with a shift pair at
 * the call site. All three forms now appear in this cluster, for the same argument
 * position of the same callee -- so "how is this constant built" is a per-call-site
 * decision, not a property of the value.
 *
 * `0x8066ccff` is the palette word Task 16 found in five match-setup functions and
 * `guiTextBracketWidgetCtor` writes (batch 27). Sixth sighting.
 *
 * ## TWO MESSAGE PATHS, AND THE `beql` GUARD SKIPS THE INTERESTING ONE
 *
 *     lw   $3,424($16)         ; 0x1fdb10
 *     beq  $3,$2,default       ; == -1
 *     ...
 *     lw   $3,-2868($2)        ; 0x34f4cc
 *     beql $3,$4,default       ; BRANCH LIKELY: == 1
 *     lui  $16,0x24            ; annulled on fall-through
 *
 * The actor path formats message 7071 with
 * `matchHudGetEndStateActorLabelString(actor)` (batch 11); the default path formats
 * 6238 into a fixed string at `0x2465c8`. The `beql`'s delay slot sets up the default
 * path's base register, so the fall-through reaches the actor path with `$16` still
 * holding `0x1fd968` -- which is exactly what the next `lw 424($16)` needs.
 *
 * ## THE HALVED SCREEN DIMENSIONS USE THE SIGNED-DIVIDE IDIOM SIX TIMES
 *
 *     srl $3,$4,0x1f / addu $4,$4,$3 / sra $4,$4,0x1
 *
 * `(x + (x >>> 31)) >> 1` -- rounding toward zero, not `>> 1`. Both dimensions, in each
 * of three blocks per layout, each reloaded from `0x240480`/`0x240484` first. Twelve
 * loads and six divides for two values that never change.
 *
 * The text half-width is computed the same way from `textWidth + 10`, and its `srl`
 * lives in the **delay slot of the layout branch**, so it is shared by both arms.
 *
 * ## THE TWO LAYOUTS DIFFER IN EXACTLY THREE OFFSETS
 *
 *   | | `0x242a94 == 0` | otherwise |
 *   |---|---|---|
 *   | band top | `halfH - 120` | `halfH - 60` |
 *   | band bottom | `halfH - 100` | `halfH - 40` |
 *   | text baseline | `halfH - 118` | `halfH - 58` |
 *
 * Everything else -- the two colours, the alpha 51, the `2.0f` scale pair, the
 * `0x80000000` sentinel -- is identical, and the whole ~50-instruction block is written
 * out twice. That global is the same one `guiDrawHudBracketCorners` reads for its
 * 1.5/2.0 scale select, so a single style word drives both.
 *
 * ## THE BAND AND THE BRACKET TAKE THE SAME FOUR EDGES, ONE AS INTS AND ONE AS FLOATS
 *
 *     jal 0x44dea8   with (halfH-120, halfH-100, halfW-w, halfW+w, 51, 0x331465b7)
 *     jal 0x469010   with the same four, each `mtc1` + `cvt.s.w`, and 0x332299de
 *
 * Four integer-to-float conversions of values computed twice from freshly reloaded
 * globals. `0x331465b7` and `0x332299de` are the same pair
 * `guiPlayerHudBundleSetSpecialIcon` and `guiTextBracketWidgetCtor` use.
 *
 * ## THE LIST MODE IS SAVED IN A DELAY SLOT AND RESTORED UNCONDITIONALLY
 *
 *     lw  $18,-27472($28)      ; delay slot of the player-count test
 *     ... if count >= 2: jal 0x4534e8 with 1
 *     ... both layouts ...
 *     jal 0x4534e8 / daddu $4,$18,$0
 *
 * Same shape as `matchHudDrawScoreEventListCallback`: the setter runs on the way out
 * even when it never ran on the way in.
 */
int matchHudDrawEndStateMessageCallback_Metropolis(void)
{
    char text[64];
    int savedMode;
    int halfW, halfH, halfText;
    int textWidth;

    if (g_hudSuppressOneFrame != 0) {
        return 0;
    }

    if (g_matchEndStateActor != -1 && g_matchEndStateKind != 1) {
        void *fmt = vaUiMsgStringFunc_Metropolis(MSG_END_STATE_FMT);

        sprintfLike(text, (const char *)fmt,
                    matchHudGetEndStateActorLabelString_Metropolis(g_matchEndStateActor));
    } else {
        sprintfLike(text, (const char *)g_matchEndDefaultFmt,
                    vaUiMsgStringFunc_Metropolis(MSG_END_DEFAULT));
    }

    savedMode = g_matchHudListMode;
    if (*g_playerCountPtr >= 2) {
        matchHudListModeSet_0x4534e8(1);
    }

    textWidth = fontGetTextWidthUnitScale_Metropolis(text, -1) + 10;
    halfText = (textWidth + ((unsigned int)textWidth >> 31)) >> 1;

    if (g_guiBracketStyle == 0) {
        halfH = (g_screenHeight + ((unsigned int)g_screenHeight >> 31)) >> 1;
        halfW = (g_screenWidth + ((unsigned int)g_screenWidth >> 31)) >> 1;
        renderFillScreenBand_0x44dea8(halfH - 120, halfH - 100,
                                      halfW - halfText, halfW + halfText,
                                      51, 0x331465b7u);

        halfH = (g_screenHeight + ((unsigned int)g_screenHeight >> 31)) >> 1;
        halfW = (g_screenWidth + ((unsigned int)g_screenWidth >> 31)) >> 1;
        uiDrawHudBracket_0x469010(51, 0x332299deu,
                                  (float)(halfH - 120), (float)(halfH - 100),
                                  (float)(halfW - halfText),
                                  (float)(halfW + halfText));

        halfH = (g_screenHeight + ((unsigned int)g_screenHeight >> 31)) >> 1;
        halfW = (g_screenWidth + ((unsigned int)g_screenWidth >> 31)) >> 1;
        vaFontPrintFunc_Metropolis(0x8066ccffu, text, -1, 1, 1, 0x80000000u,
                                   (float)halfW, (float)(halfH - 118),
                                   1.0f, 1.0f, 2.0f, 2.0f);
    } else {
        halfH = (g_screenHeight + ((unsigned int)g_screenHeight >> 31)) >> 1;
        halfW = (g_screenWidth + ((unsigned int)g_screenWidth >> 31)) >> 1;
        renderFillScreenBand_0x44dea8(halfH - 60, halfH - 40,
                                      halfW - halfText, halfW + halfText,
                                      51, 0x331465b7u);

        halfH = (g_screenHeight + ((unsigned int)g_screenHeight >> 31)) >> 1;
        halfW = (g_screenWidth + ((unsigned int)g_screenWidth >> 31)) >> 1;
        uiDrawHudBracket_0x469010(51, 0x332299deu,
                                  (float)(halfH - 60), (float)(halfH - 40),
                                  (float)(halfW - halfText),
                                  (float)(halfW + halfText));

        halfH = (g_screenHeight + ((unsigned int)g_screenHeight >> 31)) >> 1;
        halfW = (g_screenWidth + ((unsigned int)g_screenWidth >> 31)) >> 1;
        vaFontPrintFunc_Metropolis(0x8066ccffu, text, -1, 1, 1, 0x80000000u,
                                   (float)halfW, (float)(halfH - 58),
                                   1.0f, 1.0f, 2.0f, 2.0f);
    }

    matchHudListModeSet_0x4534e8(savedMode);
    return 0;
}
