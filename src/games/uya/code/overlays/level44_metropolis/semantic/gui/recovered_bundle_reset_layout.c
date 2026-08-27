/* Recovered player-HUD bundle layout reset (Task 18, gui/hud/matchHud cluster --
 * not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define B_ICON_A     1360
#define B_ICON_B     1420
#define B_ICON_C     1480
#define B_ICON_D     1528
#define B_SPECIAL    1576
#define B_TRACK0     2024   /* the six tracks guiPlayerHudBundleCtor clears */
#define B_TRACK_STEP  136
#define B_ARG        2872
#define B_DIRTY      2876

extern int *g_playerCountPtr;    /* **0x2412a0 */

extern void guiBehaviorSetVisibleFloat_Metropolis(void *o, int visible);
extern void guiBehaviorSetPositionVector_Metropolis(void *o, float x, float y,
                                                    float z, float w);
extern void guiBehaviorSetScaleVector_Metropolis(void *o, float x, float y,
                                                 float z, float w);
extern void guiTweenTrackSetDirection_Metropolis(void *t, int direction);
extern void guiTweenTrackStartEnabled_Metropolis(void *t);

/* guiPlayerHudBundleResetLayout_Metropolis  0x4ca050  912 bytes / 228 instructions
 * name     : TSV name retained.
 * contract : (void *bundle, int arg) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `+0x0b38`/`+0x0b3c` are named `arg` and `dirty` from their use here alone;
 *            no other function in this batch touches them.
 *
 * ## THE ARGUMENT IS STORED BEFORE THE GUARD IS EVEN READ
 *
 *     sw   $5,2872($22)        ; the argument -- unconditional
 *     lw   $2,2876($22)
 *     beqz $2,return           ; nothing else happens
 *     addiu $4,$22,1576        ; delay slot: set up for a call that may not happen
 *
 * So a call on a clean bundle still updates `+0x0b38`, and the `$4` for the visibility
 * call is computed on the return path too. Only the flag decides whether the 620 bytes
 * of layout work run.
 *
 * ## THE SIX TRACKS ARE THE SIX THE CONSTRUCTOR CLEARS
 *
 * `+2024, +2160, +2296, +2432, +2568, +2704` -- stride 136 -- exactly the six addresses
 * `guiPlayerHudBundleCtor` passes to `guiTweenTrackClearKeyframes` (batch 21).
 * Independently read, same layout. Fourth cross-check of the bundle.
 *
 * Each gets `guiTweenTrackSetDirection(t, 1)` and then, in a **second full pass**,
 * `guiTweenTrackStartEnabled(t)`. Six calls then six calls, not six pairs -- and the
 * order matters: `SetDirection` only resets the parameter while the started flag is
 * clear (batch 3), and `StartEnabled` is what sets that flag. Interleaving them would
 * make every second track skip its reset.
 *
 * All six addresses are computed into `$16`-`$21` before the first call and held across
 * all twelve, which is why the function needs six callee-saved registers.
 *
 * ## A THREE-WAY LAYOUT TABLE, WRITTEN OUT AS THREE FULL BLOCKS
 *
 *   | | 1 player | 2 players | 3+ players |
 *   |---|---|---|---|
 *   | icons A, B position | (52, 281) | (78, 256) | (89, 245) |
 *   | icon C position | (24, 278) | (59, 151) | (24, 161) |
 *   | icon D position | (23, 277) | (59, 151) | (23, 161) |
 *   | icons C, D scale | 32 | 24 | 20 |
 *
 * Note the asymmetry: with two players icons C and D share a position, and with one or
 * three-plus they are one unit apart in x **and** one unit apart in y in the 1-player
 * case (278 against 277) but not in the 3+ case (both 161). Three separately authored
 * layouts, not a parameterised one.
 *
 * ## THE FIRST POSITION ARGUMENT IS SET IN THE DISPATCH BRANCH'S DELAY SLOT, TWICE
 *
 *     bnez $3,two_or_one
 *     slti $2,$2,2             ; delay slot: the NEXT test's predicate
 *     ... 3+ block, $4 set at 0x4ca154 ...
 *   two_or_one:
 *     bnez $2,one_player
 *     addiu $4,$22,1360        ; delay slot: $4 for BOTH remaining blocks
 *
 * The second dispatch's delay slot supplies `$4 = bundle + 1360` to the 2-player *and*
 * the 1-player block, and the first dispatch's delay slot computes the second
 * dispatch's predicate. Reading either block in isolation leaves its first call's
 * argument unaccounted for.
 *
 * ## THE 3+ AND 2-PLAYER BLOCKS SHARE THE LAST SCALE CALL
 *
 *     beqz $0,0x4ca2c8         ; from the 3+ block
 *     daddu $4,$17,$0
 *   0x4ca2c8: mov.s $f13,$f12 / jal 0x4c56e8 / mov.s $f15,$f14
 *
 * Three instructions reached from two blocks, each having loaded `$f12`/`$f14` and the
 * object pointer itself. The 1-player block has its own copy. So the duplication is
 * partial -- two of three blocks share a tail, which is exactly the shape that makes a
 * "factor out the common code" rewrite fail to match.
 *
 * ## THE Z AND W LANES ARE ALWAYS ZERO, FROM ONE `mtc1 $0`
 *
 * `$f20` is zeroed once per block and copied into `$f14`/`$f15` for all six
 * position/scale calls in that block. `guiBehaviorSetPositionVector` writes all four
 * lanes (batch 2), so the z and w of every icon are reset to 0 here.
 */
void guiPlayerHudBundleResetLayout_Metropolis(void *bundle, int arg)
{
    char *b = (char *)bundle;
    int i;

    *(int *)(b + B_ARG) = arg;          /* stored before the guard is read */
    if (*(int *)(b + B_DIRTY) == 0) {
        return;
    }
    *(int *)(b + B_DIRTY) = 0;
    guiBehaviorSetVisibleFloat_Metropolis(b + B_SPECIAL, 0);

    for (i = 0; i < 6; i++) {
        guiTweenTrackSetDirection_Metropolis(b + B_TRACK0 + i * B_TRACK_STEP, 1);
    }
    for (i = 0; i < 6; i++) {
        guiTweenTrackStartEnabled_Metropolis(b + B_TRACK0 + i * B_TRACK_STEP);
    }

    if (*g_playerCountPtr >= 3) {
        guiBehaviorSetPositionVector_Metropolis(b + B_ICON_A, 89.0f, 245.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(b + B_ICON_B, 89.0f, 245.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(b + B_ICON_C, 24.0f, 161.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(b + B_ICON_D, 23.0f, 161.0f, 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(b + B_ICON_C, 20.0f, 20.0f, 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(b + B_ICON_D, 20.0f, 20.0f, 0.0f, 0.0f);
    } else if (*g_playerCountPtr >= 2) {
        guiBehaviorSetPositionVector_Metropolis(b + B_ICON_A, 78.0f, 256.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(b + B_ICON_B, 78.0f, 256.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(b + B_ICON_C, 59.0f, 151.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(b + B_ICON_D, 59.0f, 151.0f, 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(b + B_ICON_C, 24.0f, 24.0f, 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(b + B_ICON_D, 24.0f, 24.0f, 0.0f, 0.0f);
    } else {
        guiBehaviorSetPositionVector_Metropolis(b + B_ICON_A, 52.0f, 281.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(b + B_ICON_B, 52.0f, 281.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(b + B_ICON_C, 24.0f, 278.0f, 0.0f, 0.0f);
        guiBehaviorSetPositionVector_Metropolis(b + B_ICON_D, 23.0f, 277.0f, 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(b + B_ICON_C, 32.0f, 32.0f, 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(b + B_ICON_D, 32.0f, 32.0f, 0.0f, 0.0f);
    }
}
