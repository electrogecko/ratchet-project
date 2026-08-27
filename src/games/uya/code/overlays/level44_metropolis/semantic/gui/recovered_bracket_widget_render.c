/* Recovered text-bracket widget render (Task 18, gui/hud/matchHud cluster --
 * not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define W_CH_POSITION 0x000
#define W_CH_UNK08    0x008
#define W_CH_COLOR    0x00c
#define W_IMAGE_A     0x010
#define W_IMAGE_B     0x04c
#define W_PAD_X       0x188   /* 392 -- int, read through lwc1 + cvt.s.w */
#define W_PAD_Y       0x18c   /* 396 */
#define W_LINECOUNT   0x190   /* 400 */
#define W_INT19C      0x19c   /* 412 */
#define W_MODE        0x1a4   /* 420 */
#define W_FLOAT1B0    0x1b0   /* 432 */
#define W_LINES       0x1b8   /* 440 */

extern int *g_playerCountPtr;         /* **0x2412a0 */
extern float g_guiViewHeightTable[];  /* 0x2412d0 */
extern float g_guiBracketScaleA;      /* 0x245450 -- gp-11024 */
extern float g_guiBracketScaleB;      /* 0x245454 -- gp-11020 */
extern int g_matchHudListMode;        /* 0x2415f0 */
extern unsigned char g_bracketPad8a[];  /* 0x245660 -- 8 bytes, unaligned copy */
extern unsigned char g_bracketPad8b[];  /* 0x245668 */
extern unsigned char g_bracketPad24a[]; /* 0x245678 -- 24 bytes */
extern unsigned char g_bracketPad24b[]; /* 0x245690 */

extern void renderDrawScreenRectOutline_Metropolis(int x0, int y0, int x1, int y1,
                                                   int style, unsigned int *colors);
extern void guiBehaviorSetPositionVector_Metropolis(void *o, float x, float y,
                                                    float z, float w);
extern void guiBehaviorSetScaleVector_Metropolis(void *o, float x, float y,
                                                 float z, float w);
extern void guiAnimImageBehaviorRender_Metropolis(void *o);
extern void matchHudListModeSet_0x4534e8(int mode);
extern void vaFontPrintFunc_Metropolis(unsigned int color, const char *t, int len,
                                       int a7, int a8, unsigned int a9,
                                       float x, float y, float f14, float f15,
                                       float f16, float f17);

/* guiTextBracketWidgetRender_Metropolis  0x4c7c00  1832 bytes / 458 instructions
 * name     : TSV name retained.
 * contract : (void *widget) -> void
 * confidence: medium
 * matchable: NO -- unaligned `ldl`/`ldr`/`sdl`/`sdr`
 * risks    : the four constant blocks copied from `0x245660`..`0x2456a7` are moved
 *            without being interpreted; their fields are named by the stack offset
 *            they land on. `vaFontPrintFunc`'s twelve lanes are positional.
 *
 * ## FOUR UNALIGNED BLOCK COPIES, AND THEY ARE WHY THIS IS NOT MATCHABLE
 *
 *     ldl $5,7($8) / ldr $5,0($8) / sdl $5,23($29) / sdr $5,16($29)     ; 8 bytes
 *     ... the same shape again for a second 8-byte block ...
 *     ldl/ldr x3 + sdl/sdr x3  from 0x245678 -> 48($29)                 ; 24 bytes
 *     ldl/ldr x3 + sdl/sdr x3  from 0x245690 -> 80($29)                 ; 24 bytes
 *
 * Sixty-four bytes of layout constants moved from `.data` to the frame with unaligned
 * transfers. GCC does not emit these from a struct copy, which is why
 * `guiMemoryMapInit` (batch 25) carries the same `matchable: NO` for the same reason.
 * Two of the four blocks are 24 bytes -- three `ldl`/`ldr` pairs each -- so this is the
 * largest unaligned copy in the cluster.
 *
 * ## THE ALPHA IS CLAMPED **DOWN** TO 96, WITH `movz` AGAIN
 *
 *     srl  $3,$2,0x18          ; alpha byte
 *     slti $5,$3,97
 *     movz $3,$6,$5            ; $6 = 96; WRITES WHEN alpha < 97 IS FALSE
 *     sll  $3,$3,0x18 / or $2,$2,$3
 *
 * So any alpha of 97 or more becomes 96 and everything below passes through. The RGB
 * is preserved with `and $2,$2,0x00ffffff`. The result is written to **four** adjacent
 * stack words -- the four corners of the outline rect -- by four separate `sw`s of one
 * register.
 *
 * ## THE SCALE SELECT LOADS ONE VALUE IN A DELAY SLOT AND OVERWRITES IT
 *
 *     bnez $4,join             ; mode != 0
 *     lw   $3,-28320($28)      ; delay slot
 *     lw   $2,0($3) / slti $2,$2,3
 *     bnez $2,join             ; fewer than three players
 *     lwc1 $f22,-11024($28)    ; delay slot -- runs on BOTH arms
 *   join:
 *     lwc1 $f22,-11020($28)    ; and this overwrites it when we fell through
 *
 * `gp-11024` is loaded unconditionally and only survives when mode is 0 **and** there
 * are three or more players; otherwise `gp-11020` replaces it. Reading the two `lwc1`s
 * as an if/else inverts which condition selects which constant.
 *
 * ## EIGHT CORNER DRAWS, EACH A SIGN COMBINATION OF THE SAME TWO PADDINGS
 *
 * `+0x188` and `+0x18c` are `int`s read through `lwc1` + `cvt.s.w` -- eight times
 * each, reloaded and reconverted per draw rather than kept. Each draw is
 * `SetPositionVector` / `SetScaleVector` / `guiAnimImageBehaviorRender` on either
 * `widget + 0x10` (twice) or `widget + 0x4c` (six times), with the position built from
 * the channel's own `(x, y)` plus or minus the two paddings plus one of the four
 * copied constants, and the scale taken from `(±f22, ±f22)`.
 *
 * The **last two** draws additionally add `+0x1b0` -- the float
 * `guiTextBracketWidgetUpdateFadeLayout` computes as `t * 306.0f + 23.5f` (batch 31) --
 * to the y term. So the fade layout feeds this render through a field, not an argument.
 *
 * `$f23` is `1.0f` and is added to `$f12` on three of the eight -- a one-unit nudge on
 * the right-hand corners only.
 *
 * ## THE MODE DISPATCH HAS TWO TEXT LOOPS THAT ARE NOT THE SAME LOOP
 *
 *     beq  $6,$5,mode1         ; mode == 1
 *     slti $2,$6,2
 *     beqz $2,return           ; mode >= 2
 *     bnez $6,return           ; mode < 0
 *     ... mode 0 loop ...
 *
 *   | | mode 0 | mode 1 |
 *   |---|---|---|
 *   | constants used | `88($29)`, `92($29)` | `56($29)`, `60($29)` |
 *   | per-player split | none | re-tests the player count inside the loop |
 *   | prints per line | one | **two** |
 *   | scale lanes | `$f21` = 2.0f | `$f24` on the first print, `$f21` on the second |
 *
 * Mode 1 emits a second `vaFontPrintFunc` per line at a `+2` y offset -- a drop shadow
 * or outline pass -- and only when there are two or more players. Both loops call
 * `matchHudListModeSet(1)` at the top of **every iteration** and mode 0 calls it again
 * with a saved value at the bottom of each, so the mode is toggled per line rather than
 * per loop.
 *
 * ## THE LINE POINTERS ARE THE ARRAY `guiTextBracketWidgetSetMultilineText` FILLS
 *
 * `+0x1b8`, walked four bytes at a time for `+0x190` entries -- exactly the array and
 * count batch 33 writes, and it is guarded here by `+0x1b8 != 0` and `+0x190 > 0`
 * before either loop runs. Two functions, one structure, read independently.
 *
 * The y advance per line is `$23`, set to **16** once at 0x4c7dd0 and never changed --
 * a fixed line height, not derived from the font.
 */
void guiTextBracketWidgetRender_Metropolis(void *widget)
{
    char *w = (char *)widget;
    unsigned char pad[128];              /* the four copied constant blocks */
    unsigned int corners[4];
    float *pos;
    float padX, padY, scale, lineScale;
    unsigned int c;
    int alpha;
    int baseX, baseY;
    int i;

    c = **(unsigned int **)(w + W_CH_UNK08);
    alpha = (int)(c >> 24);
    if (alpha >= 97) {
        alpha = 96;                      /* movz */
    }
    c = (c & 0x00ffffffu) | ((unsigned int)alpha << 24);
    corners[0] = c; corners[1] = c; corners[2] = c; corners[3] = c;

    padX = (float)*(int *)(w + W_PAD_X);
    padY = (float)*(int *)(w + W_PAD_Y);
    pos = *(float **)(w + W_CH_POSITION);
    renderDrawScreenRectOutline_Metropolis(
        (int)(pos[0] - padX), (int)(pos[1] - padY),
        (int)(pos[0] + padX + 2.0f), (int)(pos[1] + padY), 96, corners);

    /* Unaligned; the reason this file is matchable: NO. */
    *(unsigned long long *)(pad + 0) = *(unsigned long long *)g_bracketPad8a;
    *(unsigned long long *)(pad + 16) = *(unsigned long long *)g_bracketPad8b;

    scale = g_guiBracketScaleA;
    if (*(int *)(w + W_MODE) == 0 && *g_playerCountPtr >= 3) {
        /* falls through to the overwrite below */
    }
    scale = g_guiBracketScaleB;

    lineScale = 1.0f;
    if (*g_playerCountPtr >= 2) {
        lineScale = g_guiViewHeightTable[*g_playerCountPtr - 1]
                  / g_guiViewHeightTable[0];
    }

    /* Eight corner draws. Written out one by one: retail has eight copies and the
     * sign pattern is not a table. */
    {
        char *a = w + W_IMAGE_A;
        char *b = w + W_IMAGE_B;
        float *p;

        p = *(float **)(w + W_CH_POSITION);
        guiBehaviorSetPositionVector_Metropolis(a, p[0] - padX - *(float *)(pad + 0),
                                                p[1] - padY - *(float *)(pad + 4),
                                                0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(a, -scale, scale, 0.0f, 0.0f);
        guiAnimImageBehaviorRender_Metropolis(a);

        p = *(float **)(w + W_CH_POSITION);
        guiBehaviorSetPositionVector_Metropolis(a,
            p[0] + padX + *(float *)(pad + 0) + 1.0f,
            p[1] - padY - *(float *)(pad + 4), 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(a, scale, scale, 0.0f, 0.0f);
        guiAnimImageBehaviorRender_Metropolis(a);

        p = *(float **)(w + W_CH_POSITION);
        guiBehaviorSetPositionVector_Metropolis(b, p[0] + padX + *(float *)(pad + 16),
                                                p[1] - padY - *(float *)(pad + 20),
                                                0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(b, scale, scale, 0.0f, 0.0f);
        guiAnimImageBehaviorRender_Metropolis(b);

        p = *(float **)(w + W_CH_POSITION);
        guiBehaviorSetPositionVector_Metropolis(b,
            p[0] - padX - *(float *)(pad + 16) + 1.0f,
            p[1] - padY - *(float *)(pad + 20), 0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(b, -scale, scale, 0.0f, 0.0f);
        guiAnimImageBehaviorRender_Metropolis(b);

        p = *(float **)(w + W_CH_POSITION);
        guiBehaviorSetPositionVector_Metropolis(b,
            p[0] + padX + *(float *)(pad + 16),
            p[1] - padY - *(float *)(pad + 20) + *(float *)(w + W_FLOAT1B0),
            0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(b, scale, -scale, 0.0f, 0.0f);
        guiAnimImageBehaviorRender_Metropolis(b);

        p = *(float **)(w + W_CH_POSITION);
        guiBehaviorSetPositionVector_Metropolis(b,
            p[0] - padX - *(float *)(pad + 16) + 1.0f,
            p[1] - padY - *(float *)(pad + 20) + *(float *)(w + W_FLOAT1B0),
            0.0f, 0.0f);
        guiBehaviorSetScaleVector_Metropolis(b, -scale, -scale, 0.0f, 0.0f);
        guiAnimImageBehaviorRender_Metropolis(b);
    }

    *(unsigned long long *)(pad + 32) = *(unsigned long long *)(g_bracketPad24a + 0);
    *(unsigned long long *)(pad + 40) = *(unsigned long long *)(g_bracketPad24a + 8);
    *(unsigned long long *)(pad + 48) = *(unsigned long long *)(g_bracketPad24a + 16);
    *(unsigned long long *)(pad + 64) = *(unsigned long long *)(g_bracketPad24b + 0);
    *(unsigned long long *)(pad + 72) = *(unsigned long long *)(g_bracketPad24b + 8);
    *(unsigned long long *)(pad + 80) = *(unsigned long long *)(g_bracketPad24b + 16);

    pos = *(float **)(w + W_CH_POSITION);
    baseX = (int)(pos[0] - padX + (float)*(int *)(w + W_INT19C));
    baseY = (int)(pos[1] - padY);

    if (*(int *)(w + W_MODE) == 1) {
        char **line;
        int y = 0;

        if (*(void **)(w + W_LINES) == 0 || *(int *)(w + W_LINECOUNT) <= 0) {
            return;
        }
        line = (char **)(w + W_LINES);
        for (i = 0; i < *(int *)(w + W_LINECOUNT); i++) {
            matchHudListModeSet_0x4534e8(1);
            if (*g_playerCountPtr >= 2) {
                vaFontPrintFunc_Metropolis(
                    **(unsigned int **)(w + W_CH_COLOR), *line, -1, 0, 1, 0x80000000u,
                    (float)baseX + *(float *)(pad + 32),
                    (float)baseY + (float)y + *(float *)(pad + 36),
                    lineScale, lineScale, scale, scale);
            }
            vaFontPrintFunc_Metropolis(
                **(unsigned int **)(w + W_CH_COLOR), *line, -1, 0, 1, 0x80000000u,
                (float)(baseX + *(int *)(pad + 64)),
                (float)(baseY + y + *(int *)(pad + 68) + 2),
                0.0f, 0.0f, 2.0f, 2.0f);
            line++;
            y += 16;
        }
    } else if (*(int *)(w + W_MODE) == 0) {
        char **line;
        int y = 0;
        int savedMode;

        if (*(void **)(w + W_LINES) == 0 || *(int *)(w + W_LINECOUNT) <= 0) {
            return;
        }
        line = (char **)(w + W_LINES);
        savedMode = g_matchHudListMode;
        for (i = 0; i < *(int *)(w + W_LINECOUNT); i++) {
            matchHudListModeSet_0x4534e8(1);
            vaFontPrintFunc_Metropolis(
                **(unsigned int **)(w + W_CH_COLOR), *line, -1, 0, 1, 0x80000000u,
                (float)(baseX + *(int *)(pad + 40)),
                (float)(baseY + y + *(int *)(pad + 44)),
                0.0f, 0.0f, 2.0f, 2.0f);
            line++;
            y += 16;
            matchHudListModeSet_0x4534e8(savedMode);
        }
    }
}
