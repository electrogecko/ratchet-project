/* Recovered HUD icon frame resolution and the icon behaviour's render leaf
 * (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define B_CH_POSITION 0x00
#define B_CH_SCALE    0x04
#define B_CH_COLOR    0x0c
#define B_CH_VISIBLE  0x10
#define B_CELL_28     0x28

extern unsigned char *g_hudMessageTable;      /* 0x24837c -- 8-byte entries */
extern short *g_hudFrameTable;                /* 0x248380 -- pairs of shorts */
extern unsigned char *g_hudTextureEntriesA;   /* 0x248388 */
extern unsigned char *g_hudTextureEntriesB;   /* 0x248384 */
extern unsigned char g_hudFrameResolveLatch;  /* 0x242d04 -- gp-21628 */
extern unsigned char g_guiIconTintEnable;     /* 0x24539c -- gp-11684 */
extern unsigned int  g_guiIconTintRgb;        /* 0x2453a0 -- gp-11680 */

extern int hudTextureFindMessageIndex_Metropolis(int messageId);          /* 0x45cce0 */
extern int hudTextureResolveFrameIndex_Metropolis(int messageId, int frame);
extern void hudTextureDrawFrameQuadColored_Metropolis(int frame, int x, int y,
                                                      int w, int h,
                                                      unsigned int *corners); /* 0x45dd08 */

/* hudTextureResolveFrameIndex_Metropolis  0x45d820  208 bytes / 52 instructions
 * name     : TSV name retained.
 * contract : (int messageId, int frame) -> int      (0 on any rejection)
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two `E_SOURCE` sign tests are read as "not yet relocated" because
 *            `hudTextureApplyGroupBase` is the only writer of that bit and it clears
 *            it. That is a two-function inference, not a single reading.
 *
 * ## FIVE REJECTION PATHS, ALL RETURNING 0 -- NEVER -1
 *
 *   1. the latch byte at `0x242d04` is nonzero on entry
 *   2. `table[index].id == 0xffff` (the terminator)
 *   3. `frame >= table[index].count` (`+0x02`, unsigned halfword, **signed** `slt`)
 *   4. entry A's source word is negative
 *   5. entry B's source word has bit 31 set
 *
 * Zero is also a legitimate frame index, so a caller cannot distinguish rejection
 * from frame 0. `guiHudIconBehaviorRender` does not try.
 *
 * ## THE LATCH IS WRITTEN WITH THE SIGN BIT OF A VALUE THAT IS NEVER NEGATIVE
 *
 *     jal  0x45cce0
 *     ...
 *     srl  $4,$2,0x1f
 *     sb   $4,-21628($28)
 *
 * `hudTextureFindMessageIndex` returns -1 only for an index above 1023, which its
 * table cannot reach -- so this stores 0 every time and the latch never trips. It is
 * still a real store and a real load, and the load's early-out is the first thing the
 * function does.
 *
 * ## THE LAST TWO CHECKS TEST THE SAME BIT TWO DIFFERENT WAYS
 *
 *     lw    $3,0($2)           ; entry A
 *     bltzl $3,reject          ; sign test
 *     ...
 *     lw    $3,0($2)           ; entry B
 *     and   $3,$3,$7           ; $7 = 0x80000000
 *     movz  $2,$6,$3           ; WRITES WHEN THE MASKED BIT IS ZERO
 *
 * One `bltzl` and one mask-plus-`movz` for the identical predicate. The `movz` is the
 * accept path: the frame index is written only when the bit is **clear**. Reading it
 * the other way returns a frame index exactly for the entries that are still
 * unrelocated.
 *
 * That bit is the one `hudTextureApplyGroupBase` clears with `& 0x7fffffff` before
 * adding the group base -- so both tests mean "this entry has been relocated".
 *
 * ## THE FRAME TABLE IS A PAIR OF SIGNED SHORTS PER FRAME
 *
 * `0x248380 + frameIndex * 4`, read with `lh` at `+0` and `+2`. They index the two
 * 8-byte entry tables. `frameIndex` itself is `table[index].base (+0x04, u16) + frame`,
 * unbounded above.
 */
int hudTextureResolveFrameIndex_Metropolis(int messageId, int frame)
{
    unsigned char *entry;
    short *pair;
    int index, frameIndex;

    if (g_hudFrameResolveLatch != 0) {
        return 0;
    }
    index = hudTextureFindMessageIndex_Metropolis(messageId);
    g_hudFrameResolveLatch = (unsigned char)((unsigned int)index >> 31);

    entry = g_hudMessageTable + index * 8;
    if (*(unsigned short *)(entry + 0) == 0xffffu) {
        return 0;
    }
    if (frame >= (int)*(unsigned short *)(entry + 2)) {
        return 0;
    }
    frameIndex = (int)*(unsigned short *)(entry + 4) + frame;

    pair = g_hudFrameTable + frameIndex * 2;
    if (*(int *)(g_hudTextureEntriesA + pair[0] * 8) < 0) {
        return 0;
    }
    if ((*(unsigned int *)(g_hudTextureEntriesB + pair[1] * 8) & 0x80000000u) != 0) {
        return 0;
    }
    return frameIndex;
}

/* guiHudIconBehaviorRender_Metropolis  0x4c6030  248 bytes / 62 instructions
 * name     : TSV name retained.
 * contract : (void *behaviour) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the global tint pair at `0x24539c`/`0x2453a0` has no writer in this
 *            batch, so "tint" is named from what the merge does, not from a source.
 *
 * ## A GLOBAL TINT OVERWRITES THE WIDGET'S OWN RGB AND KEEPS ITS ALPHA
 *
 *     lbu $2,-11684($28)       ; enable byte
 *     beqz $2,skip
 *     lui $3,0xff              ; ...ori $3,$3,0xffff -> 0x00ffffff
 *     lw  $4,-11680($28)       ; the tint word
 *     lui $5,0xff00            ; 0xff000000
 *     and $4,$4,$3             ; tint RGB
 *     and $2,$2,$5             ; widget alpha
 *     or  $2,$2,$4
 *     sw  $2,0($6)             ; written back INTO the widget's colour cell
 *
 * This is destructive: the behaviour's own colour word is overwritten in place, not
 * copied. Once the tint has been applied the original RGB is gone, so a frame with
 * the enable byte set permanently recolours the widget.
 *
 * `0x00ffffff` needs `lui` + `ori`; `0xff000000` needs `lui` alone. Both are built
 * before the branch that decides whether they are used.
 *
 * ## THE SAME COLOUR WORD IS LOADED FOUR TIMES INTO FOUR STACK SLOTS
 *
 *     lw $2,0($4) / sw $2,0($29)
 *     lw $3,0($4) / sw $3,4($29)
 *     lw $2,0($4) / sw $2,8($29)
 *     lw $3,0($4) / sw $3,12($29)
 *
 * Four corner colours, all identical, each fetched with its own load and alternating
 * `$2`/`$3`. One load and four stores is the obvious rewrite and does not match. The
 * stack block is then passed as `hudTextureDrawFrameQuadColored`'s sixth argument.
 *
 * ## SIX INTEGER ARGUMENTS BUILT FROM SIX `trunc.w.s`, IN A SCRAMBLED ORDER
 *
 *     scale[1] -> $8      position[1] -> $6
 *     position[0] -> $5   scale[0] -> $7
 *
 * The two channel pointers are loaded, then their lanes are interleaved: `$8` is
 * produced first and `$7` last. `trunc.w.s`, not a rounding convert -- the coordinates
 * truncate toward zero, so a position of -0.5 becomes 0, not -1.
 *
 * ## THE FRAME LOOKUP'S ARGUMENTS ARE THE `+0x28` CELL'S FIRST TWO FLOATS, TRUNCATED
 *
 * `hudTextureResolveFrameIndex((int)cell[0], (int)cell[1])` -- so the message id and
 * the frame number are stored as **floats** in an animation channel and converted at
 * every draw. That is why `+0x28` is a 16-byte cell allocated by
 * `guiAnimImageBehaviorInit` rather than two integer fields.
 *
 * A rejected lookup returns 0, which is drawn as frame 0 with no further test.
 */
void guiHudIconBehaviorRender_Metropolis(void *behaviour)
{
    char *b = (char *)behaviour;
    unsigned int corners[4];
    unsigned int *color;
    float *cell, *pos, *scale;
    int frame;

    if (**(float **)(b + B_CH_VISIBLE) == 0.0f) {
        return;
    }

    if (g_guiIconTintEnable != 0) {
        color = *(unsigned int **)(b + B_CH_COLOR);
        *color = (*color & 0xff000000u) | (g_guiIconTintRgb & 0x00ffffffu);
    }

    color = *(unsigned int **)(b + B_CH_COLOR);
    cell = *(float **)(b + B_CELL_28);
    corners[0] = *color;
    corners[1] = *color;
    corners[2] = *color;
    corners[3] = *color;

    frame = hudTextureResolveFrameIndex_Metropolis((int)cell[0], (int)cell[1]);

    scale = *(float **)(b + B_CH_SCALE);
    pos = *(float **)(b + B_CH_POSITION);
    hudTextureDrawFrameQuadColored_Metropolis(frame, (int)pos[0], (int)pos[1],
                                              (int)scale[0], (int)scale[1], corners);
}
