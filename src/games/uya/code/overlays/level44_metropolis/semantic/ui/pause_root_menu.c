/* Pause root menu: construction and per-frame update
 * (Task 17, semantic reconstruction -- not linked).
 *
 * THE CHOICE TABLE AT 0x3b78f8 is the spine of both routines.  Six rows of
 * sixteen bytes, and this batch pins every field:
 *
 *     +0   int   widget id
 *     +4   int   message id, resolved through vaUiMsgStringFunc
 *     +8   byte  selectable -- zero means skip in navigation and grey out
 *     +9   byte  alternate action -- routes to the confirm-choice screen
 *     +12  int   callback, invoked on accept; may be null
 *
 * An earlier batch recorded this table as "widget IDs every fourth word",
 * which is the same 16-byte stride seen from the other side.  The two readings
 * agree.
 */
#include "uya_overlay_types.h"

extern int  uiGetActiveGroupIndex_Metropolis(void);                        /* 0x4d5e90 */
extern const char *vaUiMsgStringFunc_Metropolis(int id);                   /* 0x45b988 */
extern void vaCreateWidget3d2d_Metropolis(int id, int frame, unsigned int color,
                                          float x, float y, float sx, float sy,
                                          float z);                        /* 0x4d6728 */
extern void vaCreateWidgetText_Metropolis(int id, const char *text, unsigned int color,
                                          float x, float y, float sx, float sy); /* 0x4d6820 */
extern void vaCreateWidgetRectangle_Metropolis(int id, unsigned int color, int flags,
                                               float x, float y, float sx, float sy); /* 0x4d6970 */
extern void uiEnsureFrameWidget30_Metropolis(int id);                      /* 0x49bf58 */
extern void vaAddFrameToContainer_Metropolis(int parent, int child);       /* 0x4d60d8 */
extern void vaAddFiveFramesToContainer_Metropolis(int parent, int a, int b,
                                                  int c, int d, int e);    /* 0x4d6410 */
extern void vaSetLayerInActiveGroup_Metropolis(int layer, int widgetId);   /* 0x4d5ed0 */
extern void vaWidgetSetPosition_Metropolis(int id, float x, float y);      /* 0x4d4e78 */
extern void vaWidgetSetColor_Metropolis(int id, unsigned int color);       /* 0x4d59c0 */
extern void vaWidgetSetFrameContainerFlags_Metropolis(int id, int mask, int on); /* 0x4d54a8 */
extern void uiApplyPlayerPauseHighlightLayout_Metropolis(void);            /* 0x4a8568 */
extern void uiShowPlayerPauseMainChoices_Metropolis(void);                 /* 0x4a8708 */
extern void uiShowPlayerPauseConfirmChoices_Metropolis(void);              /* 0x4a8660 */
extern void uiExitPlayerPauseRootToModeSelect_Metropolis(void);            /* 0x4a8160 */
extern void uiSetPlayerGroupRecordState5_Metropolis(int player, int payload); /* 0x49b250 */
extern void uiResetMenuHandleState_Metropolis(void *handle);               /* 0x4d4ab0 */
extern void uiSetPlayerActiveFlag_Metropolis(int player, int on);          /* 0x49ac40 */
extern void uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(int p, int f); /* 0x4dfd90 */
extern void soundPlayGlobalDefinition_Metropolis(int id, int a, int b);    /* 0x4b7a18 */
extern unsigned char *vaGetMissionDef_Metropolis(int player);              /* 0x4dfbe8 */

extern int *g_uiPlayerCountPtr_Metropolis;                 /* 0x2412a0 */
extern int  g_pauseRootInputDelay_Metropolis[4];           /* 0x243b90 */
extern int  g_pauseRootSelection_Metropolis[4];            /* 0x243b80 */
extern unsigned char g_pauseRootConfirmMode_Metropolis[4]; /* 0x243ba0 */
extern float g_pauseRootRowBaseY_Metropolis;               /* 0x243ba4 */
extern float g_pauseRootRowStepY_Metropolis;               /* 0x243ba8 */

typedef struct {
    int widgetId;
    int messageId;
    unsigned char selectable;
    unsigned char altAction;
    unsigned char pad[2];
    void (*onAccept)(void);
} uiPauseRootRow;

extern uiPauseRootRow g_pauseRootRows_Metropolis[6];       /* 0x3b78f8 */

#define PAD_DOWN   0x4000
#define PAD_UP     0x1000
#define PAD_ACCEPT 0x0040
#define PAD_CANCEL 0x0910   /* three bits tested as one mask */
#define PAD_CONFIRM_YES 0x0010
#define PAD_CONFIRM_NO  0x0020

/* ==========================================================================
 * uiEnterPlayerPauseRootMenu_Metropolis  0x4a8278  748 bytes / 187 words
 * proposed: name retained == TSV_symbol 0x4a8278
 * contract: (void *menuHandle) -> void
 * confidence: high; risks: the active group index is used unchecked as an
 *             array index into three per-player tables
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Builds the four backdrop panels, the highlight bar, six choice rows, and
 * then positions them.
 *
 * THE ROW POSITIONS ARE NOT ONE ARITHMETIC PROGRESSION.  A three-iteration
 * loop places rows 0..2 at x = 0.5 and y = base, base+step, base+2*step.  Then
 * three separate hand-written calls place rows 3..5:
 *
 *     row 3  (0.5,  base)              -- the SAME y as row 0, not base+3*step
 *     row 4  (0.35, base + 2*step)     -- the same y as row 2
 *     row 5  (0.65, base + 2*step)     -- likewise
 *
 * Rows 3..5 are the confirm-mode overlay: a prompt on row 0's line and two
 * side-by-side answers on row 2's line.  Continuing the loop to six iterations
 * would place them in a column and is the obvious wrong simplification.
 *
 * f24 is set to 1.0f and f23 to 0.0f before the row loop and used as the text
 * scale and position pair inside it; both are loop-invariant and hoisted.
 *
 * The four panels are created with the same five geometry arguments and differ
 * only in frame index (61, 62, 63, 64) and colour, and the fourth colour
 * 0x802299de has its top bit set where the others do not.
 */
void uiEnterPlayerPauseRootMenu_Metropolis(void *menuHandle)
{
    int player = uiGetActiveGroupIndex_Metropolis();
    uiPauseRootRow *row;
    float y;
    int i;

    g_pauseRootInputDelay_Metropolis[player] = 10;

    vaCreateWidget3d2d_Metropolis(0xd0000, 61, 0x332299de, 0.5f, 0.5f, 1.0f, 1.0f, 0.7f);
    vaCreateWidget3d2d_Metropolis(0xd0001, 62, 0x332299de, 0.5f, 0.5f, 1.0f, 1.0f, 0.7f);
    vaCreateWidget3d2d_Metropolis(0xd0002, 63, 0x331465b7, 0.5f, 0.5f, 1.0f, 1.0f, 0.7f);
    vaCreateWidget3d2d_Metropolis(0xd0003, 64, 0x802299de, 0.5f, 0.5f, 1.0f, 1.0f, 0.7f);
    vaCreateWidgetRectangle_Metropolis(0xd0028, 0x402299de, 0,
                                       0.5f, 0.5f, 0.333333f, 0.025f);

    uiEnsureFrameWidget30_Metropolis(0xd000b);
    vaAddFiveFramesToContainer_Metropolis(0xd000b, 0xd0000, 0xd0001, 0xd0002,
                                          0xd0003, 0xd0028);
    vaSetLayerInActiveGroup_Metropolis(16, 0xd000b);

    uiEnsureFrameWidget30_Metropolis(0xd0025);
    for (i = 5, row = g_pauseRootRows_Metropolis; i >= 0; i--, row++) {
        vaCreateWidgetText_Metropolis(row->widgetId,
                                      vaUiMsgStringFunc_Metropolis(row->messageId),
                                      0x8066ccff, 0.0f, 0.0f, 1.0f, 1.0f);
        vaWidgetSetFrameContainerFlags_Metropolis(row->widgetId, 0x2040, 1);
        vaAddFrameToContainer_Metropolis(0xd0025, row->widgetId);
    }
    vaSetLayerInActiveGroup_Metropolis(17, 0xd0025);

    y = g_pauseRootRowBaseY_Metropolis;
    for (i = 2; i >= 0; i--) {
        vaWidgetSetPosition_Metropolis(g_pauseRootRows_Metropolis[2 - i].widgetId,
                                       0.5f, y);
        y += g_pauseRootRowStepY_Metropolis;
    }
    /* rows 3..5 are placed individually -- see the note above */
    vaWidgetSetPosition_Metropolis(g_pauseRootRows_Metropolis[3].widgetId,
                                   0.5f,  g_pauseRootRowBaseY_Metropolis);
    vaWidgetSetPosition_Metropolis(g_pauseRootRows_Metropolis[4].widgetId,
                                   0.35f, g_pauseRootRowBaseY_Metropolis
                                          + g_pauseRootRowStepY_Metropolis * 2.0f);
    vaWidgetSetPosition_Metropolis(g_pauseRootRows_Metropolis[5].widgetId,
                                   0.65f, g_pauseRootRowBaseY_Metropolis
                                          + g_pauseRootRowStepY_Metropolis * 2.0f);

    uiApplyPlayerPauseHighlightLayout_Metropolis();
    uiShowPlayerPauseMainChoices_Metropolis();
}

/* ==========================================================================
 * uiUpdatePlayerPauseRootMenu_Metropolis  0x4a87b0  752 bytes / 188 words
 * proposed: name retained == TSV_symbol 0x4a87b0
 * contract: (void *menuHandle) -> void
 * confidence: high; risks: row callbacks invoked through an unchecked
 *             function pointer; the selection index is trusted as a table index
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * A ten-frame input lockout, then navigation, then a colour pass.
 *
 * THE LOCKOUT IS THE ONLY GUARDED EARLY EXIT.  g_pauseRootInputDelay is seeded
 * to 10 by the enter routine; while it is positive the update decrements it and
 * returns, so nothing else in this function runs for ten frames.
 *
 * NAVIGATION SKIPS UNSELECTABLE ROWS WITH A `movn`, and the sense matters:
 * `movn $6,$7,$3` writes 1 into the loop-exit flag when the row's selectable
 * byte is NONZERO.  The surrounding `beqzl` then repeats while the flag is
 * clear.  Read as move-if-zero the loop stops on the first UNSELECTABLE row --
 * exactly inverted, and it would still terminate, so the bug would be silent.
 *
 * The wrap is asymmetric in shape though not in effect: DOWN increments then
 * tests `< 6` and stores 0 on overflow; UP decrements then tests `>= 0` and
 * stores 5 on underflow.  Both are written out.
 *
 * ACCEPT HAS THREE OUTCOMES, in priority order: a selectable row with a
 * non-null callback invokes it, resets the menu handle, and plays sound 4; a
 * selectable row with a null callback falls through to the alternate-action
 * byte at +9, which opens the confirm screen; an unselectable row does
 * nothing.  Navigation plays sound 3 and accept plays sound 4 through the same
 * shared tail call.
 *
 * THE COLOUR PASS DOUBLE-WRITES THE SELECTED ROW.  Every selectable row is
 * coloured 0x8066ccff, and then the row whose index equals the selection is
 * coloured again with 0x66d6eefa.  Two calls to vaWidgetSetColor land on the
 * same widget in the same frame; the second wins.  Unselectable rows get
 * 0x80808080 instead and are not re-coloured.
 *
 * The pass skips widget ids 0xd0013..0xd0015 with an unsigned range test
 * (`addu` by -0xd0013 then `sltiu ... ,3`) -- the confirm-mode trio, which
 * uiShowPlayerPauseConfirmChoices owns.
 */
void uiUpdatePlayerPauseRootMenu_Metropolis(void *menuHandle)
{
    int player = uiGetActiveGroupIndex_Metropolis();
    unsigned char *missionDef;
    char *ctx;
    int buttons, sel, i;

    if (player >= *g_uiPlayerCountPtr_Metropolis)
        return;

    uiSetPlayerGroupRecordState5_Metropolis(player, 10);

    if (g_pauseRootInputDelay_Metropolis[player] > 0) {
        g_pauseRootInputDelay_Metropolis[player] -= 1;
        return;
    }

    missionDef = vaGetMissionDef_Metropolis(player);
    ctx = *(char **)(missionDef + 9524);
    *(int *)(ctx + 460) = 2;
    buttons = *(int *)(ctx + 452);

    if (g_pauseRootConfirmMode_Metropolis[player]) {
        if (buttons & PAD_CONFIRM_YES)
            uiShowPlayerPauseMainChoices_Metropolis();
        else if (buttons & PAD_CONFIRM_NO)
            uiExitPlayerPauseRootToModeSelect_Metropolis();
    } else if (buttons & PAD_DOWN) {
        do {
            sel = g_pauseRootSelection_Metropolis[player] + 1;
            g_pauseRootSelection_Metropolis[player] = sel;
            if (sel >= 6)
                g_pauseRootSelection_Metropolis[player] = 0;
            /* movn: exits when the row IS selectable */
        } while (!g_pauseRootRows_Metropolis[
                     g_pauseRootSelection_Metropolis[player]].selectable);
        soundPlayGlobalDefinition_Metropolis(3, 0, 0);
    } else if (buttons & PAD_UP) {
        do {
            sel = g_pauseRootSelection_Metropolis[player] - 1;
            g_pauseRootSelection_Metropolis[player] = sel;
            if (sel < 0)
                g_pauseRootSelection_Metropolis[player] = 5;
        } while (!g_pauseRootRows_Metropolis[
                     g_pauseRootSelection_Metropolis[player]].selectable);
        soundPlayGlobalDefinition_Metropolis(3, 0, 0);
    } else if (buttons & PAD_ACCEPT) {
        uiPauseRootRow *row =
            &g_pauseRootRows_Metropolis[g_pauseRootSelection_Metropolis[player]];
        if (row->selectable && row->onAccept) {
            row->onAccept();
            uiResetMenuHandleState_Metropolis(menuHandle);
            soundPlayGlobalDefinition_Metropolis(4, 0, 0);
        } else if (g_pauseRootRows_Metropolis[
                       g_pauseRootSelection_Metropolis[player]].altAction) {
            uiShowPlayerPauseConfirmChoices_Metropolis();
        }
    } else if (buttons & PAD_CANCEL) {
        uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(player, 0);
        uiSetPlayerActiveFlag_Metropolis(player, 0);
        uiResetMenuHandleState_Metropolis(menuHandle);
    }

    uiApplyPlayerPauseHighlightLayout_Metropolis();

    for (i = 0; i < 6; i++) {
        int id = g_pauseRootRows_Metropolis[i].widgetId;
        if ((unsigned int)(id - 0xd0013) < 3)
            continue;                       /* confirm-mode trio, skipped */
        if (!g_pauseRootRows_Metropolis[i].selectable) {
            vaWidgetSetColor_Metropolis(id, 0x80808080);
            continue;
        }
        vaWidgetSetColor_Metropolis(id, 0x8066ccff);
        if (i == g_pauseRootSelection_Metropolis[player])
            vaWidgetSetColor_Metropolis(id, 0x66d6eefa);   /* double-write */
    }
}
