/* Recovered GUI animated-image behaviour init and render, the frame draw wrapper and
 * the GIF state-packet emitter (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define B_CH_POSITION 0x00
#define B_CH_SCALE    0x04
#define B_CH_COLOR    0x0c
#define B_CH_VISIBLE  0x10
#define B_ARENA       0x20
#define B_CELL_28     0x28   /* allocated by guiAnimImageBehaviorInit */
#define B_CELL_2C     0x2c
#define B_RESOURCE    0x34   /* set by guiAnimBehaviorResolveResourceKey */
#define B_BYTE38      0x38
#define B_BYTE39      0x39
#define B_SPLIT_FLAG  0x3a

#define R_SCALE       0x0c   /* the field guiFixupAnimResourcePointers rescales */

extern float g_guiWideLayoutScaleB;    /* 0x249258 -- vertical scale */
extern int   g_guiWideLayoutScaleMode; /* 0x249250 -- loaded here and discarded */
extern int  *g_playerCountPtr;         /* **0x2412a0 */
extern float g_guiSplit2OffsetX;       /* 0x245388 -- gp-11704 */
extern float g_guiSplit2OffsetY;       /* 0x24538c -- gp-11700 */
extern float g_guiSplit3OffsetX;       /* 0x245390 -- gp-11696 */
extern float g_guiSplit3OffsetY;       /* 0x245394 -- gp-11692 */
extern unsigned char g_guiDrawGifStateBlock[]; /* 0x245210 -- gp-12080 */
extern unsigned char *g_hudDmaChainCursor;     /* 0x249150 -- gp+4112 AND absolute */

extern void guiAnimBehaviorCtor_Metropolis(void *o, int word1c, void *arena);
extern void *guiArenaAllocBlock_Metropolis(void *arena);
extern void *cppPlacementNewReturnBlock_Metropolis(int size, void *block);
extern void guiBuildDrawStateOnStack(void *scratch);                    /* 0x4526b0 */
extern void guiEmitAnimDrawPackets_Metropolis(void *res, unsigned int packed,
                                              void *scratch, float x, float y,
                                              float f14);               /* 0x4c4ab8 */
extern void guiDrawAnimAtFrame_Metropolis(void *res, unsigned int packed,
                                          float x, float y, float scaleX,
                                          float scaleY, float frame);   /* 0x4c4a10 */

/* guiEmitDrawGifStatePacket_Metropolis  0x4c4668  88 bytes / 22 instructions
 * name     : TSV name retained.
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * Appends one 16-byte DMA REF tag to the shared chain at `0x249150` -- the same tag
 * shape as `hudTextureEmitUploadPacket`'s second block, with `qwc = 3` and a fixed
 * source at `0x245210`:
 *
 *     0x30000003 / 0x245210 / 0 / 0x50000003
 *
 * ## FIVE RELOADS OF THE CURSOR TO WRITE FOUR CONSECUTIVE WORDS
 *
 * `lui $x,0x25 / lw $x,-28336($x)` before every store and once more for the advance --
 * exactly the pattern in the HUD packet emitter, in an unrelated function. It is how
 * this codebase addresses that global, not a local quirk.
 *
 * The cursor is read absolutely and written `sw $2,4112($28)`, `$gp`-relative. Same
 * address, both modes, in one 22-instruction function.
 *
 * The source pointer is itself built `$gp`-relative (`addiu $4,$28,-12080`) while the
 * cursor it is stored through is built absolutely. Three addressing decisions, three
 * different answers, in the same basic block.
 */
void guiEmitDrawGifStatePacket_Metropolis(void)
{
    unsigned char *chain;

    chain = g_hudDmaChainCursor;
    *(unsigned int *)(chain + 0) = 0x30000003u;
    chain = g_hudDmaChainCursor;
    *(void **)(chain + 4) = g_guiDrawGifStateBlock;
    chain = g_hudDmaChainCursor;
    *(unsigned int *)(chain + 8) = 0u;
    chain = g_hudDmaChainCursor;
    *(unsigned int *)(chain + 12) = 0x50000003u;
    g_hudDmaChainCursor = g_hudDmaChainCursor + 16;
}

/* guiAnimImageBehaviorInit_Metropolis  0x4c5940  172 bytes / 43 instructions
 * name     : TSV name retained.
 * contract : (void *behaviour, int word1c, void *arena) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * ## IT ALLOCATES TWO MORE CELLS ON TOP OF THE BASE CONSTRUCTOR'S FIVE
 *
 * `guiAnimBehaviorCtor` allocates `+0x00`, `+0x08`, `+0x04`, `+0x0c`, `+0x10`; this
 * adds `+0x28` and `+0x2c`. Seven 16-byte cells per animated image, and
 * `guiAnimBehaviorDtor` frees **four** of them. The two added here are not in its
 * free list at all.
 *
 * ## THE SCALE IS SET TO (1,1,1) WITH THE CHANNEL POINTER RELOADED PER COMPONENT
 *
 *     lw   $3,4($16) / swc1 $f0,0($3)
 *     lw   $2,4($16) / swc1 $f0,4($2)
 *     lw   $3,4($16) / swc1 $f0,8($3)
 *
 * Three loads of `+0x04`, alternating `$3`/`$2`/`$3` -- the same aliasing-driven
 * reload as the channel setters. The **w lane is not written**: only x, y and z.
 *
 * ## `+0x3a` IS CLEARED ON BOTH ARMS, THROUGH TWO DIFFERENT INSTRUCTIONS
 *
 *     beqzl $4,0x4c59d4
 *     sb    $0,58($16)         ; annulled unless taken
 *     ... the arena path ...
 *     sb    $0,58($16)         ; the fall-through copy
 *
 * Exactly one executes. `+0x38` and `+0x39` are cleared after the join, so all three
 * bytes end up zero on every path -- but by four instructions, not three.
 */
void guiAnimImageBehaviorInit_Metropolis(void *behaviour, int word1c, void *arena)
{
    char *b = (char *)behaviour;
    unsigned int *cell;

    guiAnimBehaviorCtor_Metropolis(behaviour, word1c, arena);

    if (*(void **)(b + B_ARENA) != 0) {
        cell = (unsigned int *)cppPlacementNewReturnBlock_Metropolis(
                   16, guiArenaAllocBlock_Metropolis(*(void **)(b + B_ARENA)));
        *(void **)(b + B_CELL_28) = cell;
        cell[0] = 0; cell[1] = 0; cell[2] = 0; cell[3] = 0;

        cell = (unsigned int *)cppPlacementNewReturnBlock_Metropolis(
                   16, guiArenaAllocBlock_Metropolis(*(void **)(b + B_ARENA)));
        *(void **)(b + B_CELL_2C) = cell;
        cell[0] = 0; cell[1] = 0; cell[2] = 0; cell[3] = 0;

        *(float *)(*(char **)(b + B_CH_SCALE) + 0) = 1.0f;
        *(float *)(*(char **)(b + B_CH_SCALE) + 4) = 1.0f;
        *(float *)(*(char **)(b + B_CH_SCALE) + 8) = 1.0f;   /* w left alone */
    }
    b[B_SPLIT_FLAG] = 0;
    b[B_BYTE38] = 0;
    b[B_BYTE39] = 0;
}

/* guiAnimImageBehaviorRender_Metropolis  0x4c5a88  216 bytes / 54 instructions
 * name     : TSV name retained.
 * contract : (void *behaviour) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the four split-screen constants are named by the player count that
 *            selects them; which is X and which is Y is read from the lane they are
 *            added to, not from a layout.
 *
 * ## `c.eq.s` AGAINST ZERO IS ORDERED, SO A NaN ALPHA *DRAWS*
 *
 *     mtc1 $0,$f1
 *     lwc1 $f0,0($2)           ; the visible channel's first float
 *     c.eq.s $f0,$f1
 *     bc1t return
 *
 * The early-out fires only on an exact 0.0. This is the opposite polarity to
 * `guiTextWidgetHasVisibleAlpha`, which uses `c.lt.s` and treats NaN as invisible.
 * Two visibility tests in one cluster with opposite NaN behaviour; neither is
 * "the convention".
 *
 * ## IT READS THE WIDE-SCREEN VERTICAL SCALE, AND THAT CORRECTS AN EARLIER FILE
 *
 *     lwc1 $f2,4($6)           ; scale.y
 *     lwc1 $f0,-28072($1)      ; 0x249258
 *     mul.s $f2,$f2,$f0
 *
 * `recovered_wide_layout_scale.c` originally recorded `0x249258` as written and never
 * read, from a cross-reference done on displacement text rather than on resolved
 * addresses. This is its reader, and it pins the global as the **vertical** scale.
 * That file has been corrected.
 *
 * The mode word at `0x249250` is loaded two instructions later into `$2` and
 * overwritten by `lw $2,44($4)` before any read -- the third sighting of that dead
 * load next to these globals.
 *
 * ## ADDING ZERO, DELIBERATELY
 *
 *     mtc1 $0,$f15
 *     add.s $f15,$f2,$f15
 *
 * `$f15` is zeroed and immediately added to the scaled Y. It cannot change the value
 * -- except for `-0.0`, which the add normalises to `+0.0`. Preserve it.
 *
 * ## THE SPLIT-SCREEN OFFSETS ARE A THREE-WAY SELECT WITH ONE ALWAYS-EXECUTED LOAD
 *
 *     bnezl $3,join            ; player count < 2 -> no offset
 *     slti  $2,$2,3
 *     bnez  $2,two_player
 *     lwc1  $f12,-11704($28)   ; delay slot: ALWAYS, so 3+ players load it too
 *     lwc1  $f12,-11696($28)   ; and then overwrite it
 *     beqz  $0,join
 *     lwc1  $f13,-11692($28)
 *   two_player: lwc1 $f13,-11700($28)
 *
 *   | players | X offset | Y offset |
 *   |---|---|---|
 *   | 1 | 0.0 (from `mov.s $f12,$f13` on entry) | 0.0 |
 *   | 2 | `0x245388` | `0x24538c` |
 *   | 3+ | `0x245390` | `0x245394` |
 *
 * The 3+ path loads the 2-player X first and throws it away. Both zeroes come from a
 * single `mtc1 $0,$f1` at the top of the function, copied twice.
 *
 * `+0x3a` gates the whole block: zero means no offset regardless of player count.
 *
 * ## `addiu $3,$0,1` IS DEAD
 *
 * At 0x4c5afc, on the join path. `$3` is never read afterwards. Emit it.
 */
void guiAnimImageBehaviorRender_Metropolis(void *behaviour)
{
    char *b = (char *)behaviour;
    float offX = 0.0f, offY = 0.0f;
    float *pos, *scale;
    void *res;
    unsigned int packed;

    if (**(float **)(b + B_CH_VISIBLE) == 0.0f) {
        return;
    }
    res = *(void **)(b + B_RESOURCE);
    if (res == 0) {
        return;
    }

    if (b[B_SPLIT_FLAG] != 0 && *g_playerCountPtr >= 2) {
        if (*g_playerCountPtr < 3) {
            offX = g_guiSplit2OffsetX;
            offY = g_guiSplit2OffsetY;
        } else {
            offX = g_guiSplit3OffsetX;
            offY = g_guiSplit3OffsetY;
        }
    }

    pos = *(float **)(b + B_CH_POSITION);
    scale = *(float **)(b + B_CH_SCALE);
    packed = **(unsigned int **)(b + B_CH_COLOR);
    (void)g_guiWideLayoutScaleMode;    /* loaded into $2 and discarded */

    guiDrawAnimAtFrame_Metropolis(res, packed,
                                  pos[0] + offX, pos[1] + offY,
                                  scale[0],
                                  scale[1] * g_guiWideLayoutScaleB + 0.0f,
                                  **(float **)(b + B_CELL_2C));
}

/* guiDrawAnimAtFrame_Metropolis  0x4c4a10  168 bytes / 42 instructions
 * name     : TSV name retained.
 * contract : (void *res, unsigned int packed, float x, float y, float scaleX,
 *             float scaleY, float frame) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x4526b0` is outside this task's scope; it is called with a 144-byte
 *            stack frame as its only argument and named for that.
 *
 * ## THE GATE IS AN ARITHMETIC SHIFT OF THE PACKED WORD'S TOP BYTE
 *
 *     sra  $2,$17,0x18
 *     beqz $2,return
 *
 * `sra`, not `srl`, so the test is on the *signed* top byte: `0x80xxxxxx` gives -128
 * and passes, `0x00xxxxxx` gives 0 and returns. Only an exactly-zero alpha suppresses
 * the draw. With `srl` the same values would test identically -- but the sign matters
 * to anyone who reuses `$2`, and nothing here does.
 *
 * ## FIVE CALLEE-SAVED FLOAT REGISTERS, SPILLED BEFORE THE GATE IS EVEN TESTED
 *
 *     swc1 $f24,128($29) / $f23,120 / $f22,112 / $f21,104 / $f20,96
 *     mov.s $f24,$f14 / $f23,$f16 / $f22,$f13 / $f21,$f12 / $f20,$f15
 *
 * All ten instructions run on the early-return path too, and are undone by the
 * epilogue. Seven float arguments is past what fits in the caller-saved set, so the
 * whole prologue exists to survive two calls -- one of which may never happen.
 *
 * Note `$f20` takes `$f15` and `$f24` takes `$f14`: the copies are not in register
 * order, so reading the spill block as a mapping gets two of them swapped.
 *
 * ## THE TWO SCALES ARE MULTIPLIED BY THE RESOURCE'S OWN SCALE AND WRITTEN TO THE STACK
 *
 *     lwc1  $f0,12($16)        ; res->+0x0c
 *     mul.s $f1,$f20,$f0       ; scaleY * res scale  -> 40($29)
 *     mul.s $f0,$f24,$f0       ; scaleX * res scale  -> 0($29)
 *
 * `res->+0x0c` is the field `guiFixupAnimResourcePointers` multiplies by
 * `0.0032114752f` at load time, so that constant is folded into every draw through
 * here. The two products go to stack slots, not registers -- so
 * `guiEmitAnimDrawPackets` takes them through the scratch block, and the `swc1`s land
 * in the two `jal` delay slots.
 */
void guiDrawAnimAtFrame_Metropolis(void *res, unsigned int packed, float x, float y,
                                   float scaleX, float scaleY, float frame)
{
    unsigned char scratch[144];
    float resScale;

    if ((int)packed >> 24 == 0) {
        return;
    }
    guiBuildDrawStateOnStack(scratch);
    resScale = *(float *)((char *)res + R_SCALE);
    *(float *)(scratch + 40) = scaleY * resScale;
    *(float *)(scratch + 0) = scaleX * resScale;
    guiEmitAnimDrawPackets_Metropolis(res, packed, scratch, x, y, frame);
}
