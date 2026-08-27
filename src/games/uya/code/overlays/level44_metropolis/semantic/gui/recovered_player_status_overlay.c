/* Recovered player-status ring overlay (Task 18, gui/hud/matchHud cluster --
 * not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

extern int g_hudNotifyPromptCount;   /* 0x2483c0 -- an INT; see the correction below */
extern int *g_playerCountPtr;        /* **0x2412a0 */
extern float g_guiStatusParams[];    /* gp-10476 .. gp-10456 */
extern int g_guiStatusHighlightSlot; /* gp-10456 */
extern int g_guiStatusHighlightDy;   /* gp-10460 */

extern float vaFastCosf_Metropolis(float x);   /* 0x4524a8 */
extern float vaFastSinf_Metropolis(float x);   /* 0x4524c0 */
extern void guiDrawPlayerStatusEntry_0x4cb5a0(void *a, void *b, int slot, int x,
                                              int y, void *e);

/* guiPlayerHudBundleDrawPlayerStatusOverlay_Metropolis  0x4cb668  620 bytes /
 * 155 instructions
 * name     : TSV name retained.
 * contract : (void *a, void *b, int centreX, int centreY, void *e) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x4cb5a0` is an unnamed entry the scanner lists under audited UI/GUI
 *            ownership; its six arguments are named positionally. The four `$gp`
 *            defaults have no writer in this cluster.
 *
 * ## `0x2483c0` IS AN INT, AND THE BATCH 6 NOTE THAT SAID OTHERWISE WAS WRONG
 *
 *     lui  $1,0x25
 *     lwc1 $f0,-31808($1)
 *     cvt.s.w $f0,$f0
 *
 * `recovered_notify_frame_pass.c` recorded a type conflict on this global: an integer 8
 * stored by `hudNotifyResetPromptState` against two readers using `lwc1`, "and no
 * `cvt.s.w`, which by the project's own rule means the global is a float."
 *
 * **Both readers do have a `cvt.s.w`, on the very next instruction** -- here at
 * 0x4cb7b8 and in `hudNotifyProcessSlotCallback` at 0x53afb8. That is the
 * int-through-FPU idiom, not a float load. The global is an `int` and there was never a
 * conflict; the claim came from reading the `lwc1` without reading what followed it.
 * Corrected in that file too.
 *
 * ## THE EARLY-OUT AND THE DIVISOR ARE THE SAME GLOBAL
 *
 * It is tested `beqz` as an integer at the top and used as the ring's divisor at the
 * bottom -- so the guard is also what makes the division safe. Reordering them
 * introduces a divide by zero that the original cannot reach.
 *
 * ## THE PLAYER-COUNT SPLIT OVERWRITES DEFAULTS THAT WERE ALREADY LOADED
 *
 *     lwc1 $f23,-10476($28) / $f21,-10472 / $f24,-10468 / $f22,-10464
 *     slti $2,$3,2 / bnez $2,join
 *     slti $2,$3,3 / bnez $2,two_player
 *   three_plus: $f21 = 0.65f / $f24 = 60.0f / $f22 = 17.5f / mov.s $f23,$f21
 *   two_player: $f21 = 0.727f / $f24 = 110.0f / $f22 = -2.0f / mov.s $f23,$f21
 *
 * All four `$gp` defaults are loaded unconditionally and three of them are discarded on
 * both of the multi-player paths. Only the one-player path keeps them -- and it is the
 * only path where `$f23` and `$f21` differ, because both other arms copy one into the
 * other.
 *
 * `0xc0000000` is `-2.0f` built with `lui` alone: its low half is zero, so the top bit
 * being set does not require the `dli`/`dsll`/`ori` form.
 *
 * ## THE SLOT INDEX IS CONVERTED AS UNSIGNED, THEN DOUBLED -- IN THE SAME EXPRESSION
 *
 *     bltz $17,slow
 *     andi $2,$17,0x1          ; delay slot
 *     mtc1 $17,$f20 / cvt.s.w / beqz $0,join / add.s $f20,$f20,$f20
 *   slow: srl $3,$17,0x1 / or $2,$2,$3 / mtc1 $2,$f20 / cvt.s.w
 *         add.s $f20,$f20,$f20 / add.s $f20,$f20,$f20
 *
 * The fast path has **one** `add.s` and the slow path **two** -- the first of the pair
 * completes the unsigned conversion and the second is the `* 2`. Counting them as two
 * doublings on both arms doubles the angle for every slot. The index runs 0..7 and can
 * never be negative, so the slow path is dead in practice and still has to be emitted.
 *
 * ## THE RING ANGLE IS `2*i*pi/count - pi + pi/2`
 *
 *     mul.s $f20,$f20,$f26     ; * pi
 *     div.s $f20,$f20,$f0      ; / (float)*0x2483c0
 *     sub.s $f20,$f20,$f26     ; - pi
 *     add.s $f20,$f20,$f29     ; + pi/2
 *
 * Four separate operations, the last two both constants that could have been folded.
 * `pi` (`0x40490fdb`) and `pi/2` (`0x3fc90fdb`) are held in `$f26`/`$f29` for the whole
 * loop.
 *
 * ## EACH COORDINATE MAKES A ROUND TRIP THROUGH AN INTEGER *BEFORE* THE CENTRE IS ADDED
 *
 *     mul.s $f0,$f0,$f25       ; cos * 74.0f
 *     mul.s $f0,$f0,$f23       ; * the X factor
 *     trunc.w.s $f2,$f0 / mfc1 $2,$f2 / mtc1 $2,$f0 / cvt.s.w $f0,$f0
 *     add.s $f1,$f1,$f0        ; + (centre + offset)
 *     trunc.w.s $f0,$f1 / mfc1 $16,$f0
 *
 * Two truncations per axis: the radius term is floored on its own, then the sum is
 * floored again. Flooring once at the end gives a different pixel whenever the
 * fractional parts carry.
 *
 * ## ONE SLOT GETS AN EXTRA Y OFFSET, AND THE TWO ARMS DUPLICATE THE WHOLE CALL
 *
 *     bne  $17,$3,plain
 *     daddu $7,$16,$0          ; delay slot: shared
 *     lw   $8,-10460($28) / addu $8,$2,$8 / jal 0x4cb5a0 ...
 *   plain: daddu $8,$2,$0 / jal 0x4cb5a0 ...
 *
 * Six arguments marshalled twice for one call that differs in a single addend, and the
 * loop increment is duplicated in both arms' delay slots.
 */
void guiPlayerHudBundleDrawPlayerStatusOverlay_Metropolis(void *a, void *b, int centreX,
                                                          int centreY, void *e)
{
    float factorX, factorY, offsetX, offsetY;
    int i;

    if (g_hudNotifyPromptCount == 0) {
        return;
    }

    /* All four loaded, three discarded on both multi-player arms. */
    factorX = g_guiStatusParams[0];   /* gp-10476 */
    factorY = g_guiStatusParams[1];   /* gp-10472 */
    offsetX = g_guiStatusParams[2];   /* gp-10468 */
    offsetY = g_guiStatusParams[3];   /* gp-10464 */

    if (*g_playerCountPtr >= 3) {
        factorY = 0.65f;
        offsetX = 60.0f;
        offsetY = 17.5f;
        factorX = factorY;
    } else if (*g_playerCountPtr >= 2) {
        factorY = 0.72700000f;
        offsetX = 110.0f;
        offsetY = -2.0f;
        factorX = factorY;
    }

    for (i = 0; i < 8; i++) {
        float angle = ((float)(unsigned int)i * 2.0f) * 3.14159274f
                          / (float)g_hudNotifyPromptCount
                      - 3.14159274f + 1.57079637f;
        int x, y;

        x = (int)(((float)centreX + offsetX)
                  + (float)(int)(vaFastCosf_Metropolis(angle) * 74.0f * factorX));
        y = (int)(((float)centreY + offsetY)
                  + (float)(int)(vaFastSinf_Metropolis(angle) * 74.0f * factorY));

        if (i == g_guiStatusHighlightSlot) {
            guiDrawPlayerStatusEntry_0x4cb5a0(a, b, i, x, y + g_guiStatusHighlightDy, e);
        } else {
            guiDrawPlayerStatusEntry_0x4cb5a0(a, b, i, x, y, e);
        }
    }
}
