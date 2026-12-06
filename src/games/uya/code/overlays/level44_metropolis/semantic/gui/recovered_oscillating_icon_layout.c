/* Recovered player-HUD oscillating icon ring layout (Task 18, gui/hud/matchHud
 * cluster -- not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

/* Two parameter blocks, selected by player count, both `$gp`-relative. */
#define P3_ORIGIN_X   (-10572)   /* 3+ players */
#define P3_ORIGIN_Y   (-10568)
#define P3_AMPLITUDE  (-10564)
#define P3_SCALE_X    (-10560)
#define P3_SCALE_Y    (-10556)
#define P3_OFFSET_X   (-10552)
#define P3_OFFSET_Y   (-10548)
#define P2_ORIGIN_X   (-10544)   /* 1-2 players */
#define P2_ORIGIN_Y   (-10540)
#define P2_AMPLITUDE  (-10536)
#define P2_SCALE_X    (-10532)
#define P2_SCALE_Y    (-10528)
#define P2_OFFSET_X   (-10524)
#define P2_OFFSET_Y   (-10520)
#define ICON_SCALE    (-10576)   /* written only on the 3+ path */
#define ICON_TINT     (-10516)

#define ICON_BASE   1636
#define ICON_STRIDE   48

extern int *g_playerCountPtr;        /* **0x2412a0 */
extern float g_guiIconParams[];      /* the $gp block above */

extern float guiAngleHelper_0x452f08(float a, float b);
extern float vaFastCosf_Metropolis(float x);                    /* 0x4524a8 */
extern float vaFastSinf_Metropolis(float x);                    /* 0x4524c0 */
extern void guiBehaviorSetPositionVector_Metropolis(void *o, float x, float y,
                                                    float z, float w);
extern void guiBehaviorSetScaleVector_Metropolis(void *o, float x, float y,
                                                 float z, float w);
extern unsigned int *guiBehaviorGetColorPtr_Metropolis(void *o);

/* guiPlayerHudBundleUpdateOscillatingIconLayout_Metropolis  0x4c9e20  560 bytes /
 * 140 instructions
 * name     : TSV name retained.
 * contract : (void *bundle) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the seven `$gp` words per block are named by the arithmetic they feed.
 *            `0x452f08` takes two floats and returns an angle; its identity is not
 *            established.
 *
 * ## THE EIGHT ICONS ARE THE EIGHT `guiPlayerHudBundleCtor` BUILDS AT `+1636 + n*48`
 *
 *     addiu $16,$0,48 / mult $16,$20,$16 / addiu $16,$16,1636 / addu $16,$21,$16
 *
 * Exactly the base and stride of the constructor's second eight-iteration loop, which
 * builds `guiHudIconBehavior`s there. Two functions, independently read, same layout.
 *
 * ## THE ANGLE IS `i * pi/4 - pi`, BUILT AS FOUR SEPARATE OPERATIONS
 *
 *     cvt.s.w $f12,$f12        ; (float)i
 *     add.s   $f12,$f12,$f12   ; * 2
 *     mul.s   $f12,$f12,$f25   ; * pi
 *     mul.s   $f12,$f12,$f0    ; * 0.125f
 *     sub.s   $f12,$f12,$f25   ; - pi
 *
 * Doubling by addition and then multiplying by `0.125f` rather than by `0.25f` --
 * three float ops where one constant would do. `0x40490fdb` is `pi` and `0x3fc90fdb`
 * is `pi/2`; both are materialised `lui`/`ori` (top bit clear).
 *
 * ## THE PARAMETER BLOCK IS CHOSEN BY PLAYER COUNT, AND ONLY ONE ARM WRITES THE SCALE
 *
 *     lw   $2,0($3) / slti $2,$2,3
 *     bnez $2,two_player
 *     lw   $18,-10544($28)     ; delay slot: the 1-2 player origin, loaded EITHER WAY
 *     ... 3+ path overwrites $18 from -10572 and stores 18.0f to -10576 ...
 *
 * The 1-2 player path **never writes `-10576`**, so the icon scale keeps whatever the
 * last 3+ frame left there. The two blocks are seven words each, and the split is
 * re-evaluated **inside the loop** -- the player count is loaded through a double
 * indirection eight times per call.
 *
 * ## COS DRIVES X AND SIN DRIVES Y, EACH THROUGH TWO MULTIPLIES AND A TRUNCATION
 *
 *     x = originX + offsetX + (int)(amplitude * cos(angle) * scaleX)
 *     y = originY + offsetY + (int)(amplitude * sin(angle) * scaleY)
 *
 * Both go integer and straight back to float for the setter call -- `trunc.w.s`,
 * `mtc1`, `cvt.s.w`, twice. The angle is passed to `0x452f08` first, with `pi/2` as a
 * second argument, and it is that function's *result* that reaches cos and sin.
 *
 * ## THE TINT PRESERVES ALPHA AND REPLACES RGB, THREE TIMES OVER
 *
 *     lw  $5,-10516($28) / and $5,$5,0x00ffffff
 *     lw  $4,0($2)       / and $4,$4,0xff000000
 *     or  $4,$4,$5       / sw $4,0($2)
 *
 * `$22` holds `0xff000000` across the whole function, built once at 0x4c9ef4 -- inside
 * the loop's first iteration, before it is ever used. The same merge runs on the eight
 * ring icons with a global tint, then twice more after the loop on `bundle + 1480` and
 * `bundle + 1528` with the literal `0x006ec8ff`.
 *
 * That literal is the **RGB half of `0x706ec8ff`**, the packed colour the progress-bar
 * setters and `guiPlayerHudBundleSetSpecialIcon` both use -- alpha stripped, because
 * the merge supplies it from the existing word.
 *
 * ## THE FINAL COLOUR STORE IS THE SECOND-TO-LAST INSTRUCTION
 *
 * `sw $3,0($2)` at 0x4ca044 sits after all ten `ld`/`lwc1` restores, with only the
 * `jr`'s delay slot behind it. Its `and`/`or` are threaded between the restores.
 */
void guiPlayerHudBundleUpdateOscillatingIconLayout_Metropolis(void *bundle)
{
    char *b = (char *)bundle;
    int i;

    for (i = 0; i < 8; i++) {
        float originX, originY, amplitude, scaleX, scaleY;
        int offsetX, offsetY;
        float angle, wrapped;
        char *icon;
        unsigned int *color;
        int x, y;

        originX = g_guiIconParams[P2_ORIGIN_X / 4];   /* loaded on both arms */
        if (*g_playerCountPtr < 3) {
            originY   = g_guiIconParams[P2_ORIGIN_Y / 4];
            amplitude = g_guiIconParams[P2_AMPLITUDE / 4];
            scaleX    = g_guiIconParams[P2_SCALE_X / 4];
            scaleY    = g_guiIconParams[P2_SCALE_Y / 4];
            offsetX   = *(int *)&g_guiIconParams[P2_OFFSET_X / 4];
            offsetY   = *(int *)&g_guiIconParams[P2_OFFSET_Y / 4];
        } else {
            originX   = g_guiIconParams[P3_ORIGIN_X / 4];
            g_guiIconParams[ICON_SCALE / 4] = 18.0f;   /* only on this arm */
            originY   = g_guiIconParams[P3_ORIGIN_Y / 4];
            amplitude = g_guiIconParams[P3_AMPLITUDE / 4];
            scaleX    = g_guiIconParams[P3_SCALE_X / 4];
            scaleY    = g_guiIconParams[P3_SCALE_Y / 4];
            offsetX   = *(int *)&g_guiIconParams[P3_OFFSET_X / 4];
            offsetY   = *(int *)&g_guiIconParams[P3_OFFSET_Y / 4];
        }

        angle = ((float)i + (float)i) * 3.14159274f * 0.125f - 3.14159274f;
        wrapped = guiAngleHelper_0x452f08(angle, 1.57079637f);

        x = offsetX + (int)originX
            + (int)(amplitude * vaFastCosf_Metropolis(wrapped) * scaleX);
        y = offsetY + (int)originY
            + (int)(amplitude * vaFastSinf_Metropolis(wrapped) * scaleY);

        icon = b + ICON_BASE + i * ICON_STRIDE;
        guiBehaviorSetPositionVector_Metropolis(icon, (float)x, (float)y, 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(icon, g_guiIconParams[ICON_SCALE / 4],
                                             g_guiIconParams[ICON_SCALE / 4],
                                             0.0f, 0.0f);
        color = guiBehaviorGetColorPtr_Metropolis(icon);
        *color = (*color & 0xff000000u)
               | (*(unsigned int *)&g_guiIconParams[ICON_TINT / 4] & 0x00ffffffu);
    }

    {
        unsigned int *color = guiBehaviorGetColorPtr_Metropolis(b + 1480);

        *color = (*color & 0xff000000u) | 0x006ec8ffu;
        color = guiBehaviorGetColorPtr_Metropolis(b + 1528);
        *color = (*color & 0xff000000u) | 0x006ec8ffu;
    }
}
