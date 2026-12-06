/* Mission-definition HUD render callback
 * (Task 17, semantic reconstruction -- not linked).
 *
 * A ui-side bridge into the Task 18 GUI player-HUD bundle.  It updates every
 * player's oscillating icon layout in multiplayer, renders the local player's
 * mission-definition panel, and -- in single player only -- draws the status
 * overlay on top.
 */
#include "uya_overlay_types.h"

/* The GUI player-HUD bundle: base + 0x1fca8 is the object bundle every ui->gui
 * bridge passes (batch "Prompt dispatch and small HUD adapters"); within it the
 * per-player records start at +0x18a0 and are 0xb50 bytes apart. */
#define GUI_BUNDLE_OFFSET 0x1fca8
#define GUI_PLAYER_BASE   0x18a0
#define GUI_PLAYER_STRIDE 0xb50

extern unsigned char *vaGetMissionDef_Metropolis(int player);              /* 0x4dfbe8 */
extern void guiPlayerHudBundleUpdateOscillatingIconLayout_Metropolis(void *rec); /* 0x4c9e20, Task 18 */
extern void guiPlayerHudBundleRenderMissionDef_Metropolis(void *rec);      /* 0x4cae48, Task 18 */
extern unsigned int guiPlayerHudBundleGetPrimaryAlpha_Metropolis(void *rec);/* 0x4c9df8, Task 18 */
extern void guiPlayerHudBundleDrawPlayerStatusOverlay_Metropolis(
                void *bundle, int player, int a, int b, int alpha);        /* 0x4cb668, Task 18 */

extern int   g_uiLocalPlayerIndex_Metropolis;   /* 0x241298 */
extern int  *g_uiPlayerCountPtr_Metropolis;     /* 0x2412a0 */
extern char *g_guiMemoryMapBase_Metropolis;     /* 0x242bd0 */
extern int   g_uiStatusOverlayArgA_Metropolis;  /* 0x246674 */
extern int   g_uiStatusOverlayArgB_Metropolis;  /* 0x246678 */

/* 28-byte records indexed by missionDef[+9540].  Task 18 pinned the same table
 * and the same stride from three independent call sites, which is what fixes
 * +9540 as an int player index rather than a pointer. */
extern int g_uiMissionDefGateTable_Metropolis[]; /* 0x3a18a0, stride 28 */

/* ==========================================================================
 * uiRenderMissionDefHudCallback_Metropolis  0x53a170  324 bytes / 81 words
 * proposed: name retained == TSV_symbol 0x53a170
 * contract: () -> int   (ALWAYS 0, on every path)
 * confidence: high; risks: the gate-table index is unchecked, and the GUI base
 *             pointer is dereferenced without a null test
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Three stages, each behind a different test:
 *
 * 1. TWO OR MORE PLAYERS: update the oscillating icon layout for FOUR players,
 *    0..3, regardless of the actual player count.  The loop counter runs
 *    `$16 = 3` down through `bgez`, so it is four iterations, not
 *    `playerCount` iterations.  The stride advance sits in the loop's delay
 *    slot, so the first call uses offset 0x18a0 and the increment lands after.
 *
 * 2. ALWAYS: render the mission-def panel for the LOCAL player only, indexed
 *    by 0x241298 rather than by the loop variable.
 *
 * 3. Then a gate: `g_uiMissionDefGateTable[missionDef[+9540]].word0` must be
 *    zero AND the player count must be exactly 1.  Only then does it read the
 *    bundle's primary alpha, take its TOP BYTE (`srl $2,$2,0x18`), and draw the
 *    status overlay.  Note the overlay receives the bundle BASE plus the player
 *    index as separate arguments, while the alpha query receives the
 *    already-indexed per-player record -- two different addressing conventions
 *    in adjacent calls.
 *
 * The single-player gate means the status overlay is dead code in the
 * multiplayer overlay unless a one-player match is possible; recorded rather
 * than assumed away.
 */
int uiRenderMissionDefHudCallback_Metropolis(void)
{
    unsigned char *missionDef;
    char *bundle;
    int i, offset;
    unsigned int alpha;

    missionDef = vaGetMissionDef_Metropolis(g_uiLocalPlayerIndex_Metropolis);

    if (*g_uiPlayerCountPtr_Metropolis >= 2) {
        offset = GUI_PLAYER_BASE;
        for (i = 3; i >= 0; i--) {
            guiPlayerHudBundleUpdateOscillatingIconLayout_Metropolis(
                g_guiMemoryMapBase_Metropolis + GUI_BUNDLE_OFFSET + offset);
            offset += GUI_PLAYER_STRIDE;
        }
    }

    guiPlayerHudBundleRenderMissionDef_Metropolis(
        g_guiMemoryMapBase_Metropolis + GUI_BUNDLE_OFFSET
        + g_uiLocalPlayerIndex_Metropolis * GUI_PLAYER_STRIDE + GUI_PLAYER_BASE);

    if (g_uiMissionDefGateTable_Metropolis[
            (*(int *)(missionDef + 9540)) * 28 / 4] != 0)
        return 0;
    if (*g_uiPlayerCountPtr_Metropolis != 1)
        return 0;

    bundle = g_guiMemoryMapBase_Metropolis + GUI_BUNDLE_OFFSET;
    alpha = guiPlayerHudBundleGetPrimaryAlpha_Metropolis(
        bundle + g_uiLocalPlayerIndex_Metropolis * GUI_PLAYER_STRIDE + GUI_PLAYER_BASE);
    guiPlayerHudBundleDrawPlayerStatusOverlay_Metropolis(
        bundle, g_uiLocalPlayerIndex_Metropolis,
        g_uiStatusOverlayArgA_Metropolis, g_uiStatusOverlayArgB_Metropolis,
        (int)(alpha >> 24));
    return 0;
}
