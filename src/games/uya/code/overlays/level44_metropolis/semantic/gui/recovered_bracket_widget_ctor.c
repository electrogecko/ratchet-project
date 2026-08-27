/* Recovered text-bracket widget constructor (Task 18, gui/hud/matchHud cluster --
 * not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define W_CH_POSITION 0x00
#define W_CH_SCALE    0x04
#define W_CH_UNK08    0x08
#define W_CH_COLOR    0x0c
#define W_IMAGE_A     0x10   /* the sub-object guiTextBracketWidgetImagePairCtor builds */
#define W_IMAGE_B     0x4c   /* 76 */
#define W_TEXT        0x88   /* 136 -- the inline buffer's first byte, cleared here */

extern unsigned char *g_guiMissionDefBlock;  /* 0x242bd0 */
extern unsigned char g_guiBracketAnimDefA[]; /* 0x245550 */
extern unsigned char g_guiBracketAnimDefB[]; /* 0x245560 */

extern void memFillLike(void *dst, int value, int size);                 /* 0x11d534 */
extern void *guiArenaAllocBlock_Metropolis(void *arena);                 /* 0x4c6658 */
extern void *cppPlacementNewReturnBlock_Metropolis(int size, void *b);   /* 0x4dfb48 */
extern void guiAnimImageBehaviorInit_Metropolis(void *o, const void *def, void *arena);
extern void guiAnimBehaviorResolveResourceKey_Metropolis(void *o, void *widget, int key);
extern void guiAnimBehaviorSetCell2CScalar_0x4c5b90(void *o, float v);   /* 0x4c5b90 */
extern void guiBehaviorSetVisibleFloat_Metropolis(void *o, int visible); /* 0x4c55f0 */
extern unsigned int *guiBehaviorGetColorPtr_Metropolis(void *o);         /* 0x4c55a8 */

/* guiTextBracketWidgetCtor_Metropolis  0x4c68a0  520 bytes / 130 instructions
 * name     : TSV name retained.
 * contract : (void *widget, void *arena) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two 16-byte anim definitions at `0x245550`/`0x245560` are passed
 *            through without being read. The scalar fields below are named by offset.
 *
 * ## THE WIDGET OWNS FOUR CHANNEL CELLS, SEPARATELY FROM THE TWO SUB-OBJECTS
 *
 * Four `guiArenaAllocBlock` + placement-new pairs writing `widget[0]`, `widget[8]`,
 * `widget[4]` and `widget[12]` -- the same shuffled 0, 2, 1, 3 order as
 * `guiAnimBehaviorCtor` and `guiAnimBehaviorDtor`. So the widget has its **own**
 * position/scale/unknown/colour channels at `+0x00..+0x0f`, and the anim behaviours at
 * `+0x10` and `+0x4c` each have five more.
 *
 * This is the structure `guiTextBracketWidgetRender` reads when it computes
 * `addiu $16,$18,16` -- the setter object is the sub-object, and `lw $2,0($18)` is the
 * widget's own position cell. The two offset maps batch 2 refused to merge are now
 * both accounted for.
 *
 * ## THREE OF THE FOUR CELLS ARE ZEROED AND TWO GET CONSTANTS WRITTEN OVER THE ZEROS
 *
 *     cell(widget[0])  = { 255.0f, 108.0f, 0, 0 }
 *     cell(widget[8])  = { 0, 0, 0, 0 } then [0] = 0x600e5092
 *     cell(widget[4])  = { 0, 0, 0, 0 }
 *     cell(widget[12]) = { 0, 0, 0, 0 } then, at the very end, [0] = 0x8066ccff
 *
 * The second cell's `sw $0,0($2)` and `sw $3,0($2)` are four instructions apart, both
 * to the same word. `0x600e5092` is written as a raw word over a float-shaped cell.
 *
 * `0x8066ccff` is the colour Task 16 found in five match-setup functions -- the same
 * shared palette entry, reached here through a different code path.
 *
 * ## THE ARENA CHECK GUARDS ONLY THE ALLOCATIONS, NOT THE INITIALISATION
 *
 *     beqz  $20,0x4c69c4
 *     addiu $16,$19,16         ; delay slot: runs either way
 *
 * With a null arena the four channel pointers are left as they are and the function
 * proceeds to `guiAnimImageBehaviorInit`, `guiBehaviorSetVisibleFloat` and the two
 * colour writes -- all of which dereference those pointers. Same latent shape as
 * `guiAnimBehaviorCtor`. The `$16` computation is duplicated at 0x4c69c0 for the
 * non-null path.
 *
 * ## THE TWO SUB-OBJECTS ARE SET UP ASYMMETRICALLY
 *
 *   | | `+0x10` | `+0x4c` |
 *   |---|---|---|
 *   | anim def | `0x245550` | `0x245560` |
 *   | resource key | 12 | 13 |
 *   | `0x4c5b90(o, 0.02f)` | yes | **no** |
 *   | visible | 1 | 1 |
 *   | colour | `0x332299de` | `0x332299de` |
 *
 * Only the first gets the `0.02f` scalar. The two keys, 12 and 13, are the same pair
 * `guiMemoryMapBindHudResources` looks up eight times into `objects + 20688`/`+20704`.
 *
 * `0x332299de` is built once into `$18` at 0x4c69d8 -- in the **delay slot of the first
 * `guiAnimImageBehaviorInit` call** -- and survives both calls in a callee-saved
 * register to be stored twice.
 *
 * ## THE LAST TWO STORES ARE THREADED THROUGH THE EPILOGUE
 *
 *     ld $16,0($29) / lw $3,12($19) / ori $2,$2,0xccff / ld $17,8($29) / sw $2,0($3)
 *     sw $0,408($19) / lw $2,4($19) / ld $18 / ld $19 / ld $20 / ld $31 / sw $0,0($2)
 *
 * `widget[4]`'s cell is zeroed by the second-to-last instruction, after `$19` -- the
 * widget pointer -- has already been restored from the frame. The load of `4($19)` at
 * 0x4c6a88 happens before that restore; the store uses the value in `$2`.
 *
 * ## SEVEN SCALAR FIELDS BEFORE ANY OF IT
 *
 * `+0x88 = 0` (byte), `+392 = 0`, `+396 = 0`, `+424 = 0`, `+428 = 0`, `+436 = 40`,
 * `+400 = 1`, `+420 = 1`, then `memFillLike(widget + 440, 0, 120)`. `+420` is the mode
 * `guiTextBracketWidgetSetText` overwrites and `+436` is the text width it computes --
 * so the widget starts in mode 1 with a width of 40.
 */
void guiTextBracketWidgetCtor_Metropolis(void *widget, void *arena)
{
    char *w = (char *)widget;
    char *imageA = w + W_IMAGE_A;
    char *imageB = w + W_IMAGE_B;
    unsigned int *cell;

    w[W_TEXT] = 0;
    *(int *)(w + 396) = 0;
    *(int *)(w + 392) = 0;
    *(int *)(w + 424) = 0;
    *(int *)(w + 428) = 0;
    *(int *)(w + 436) = 40;
    *(int *)(w + 400) = 1;
    *(int *)(w + 420) = 1;
    memFillLike(w + 440, 0, 120);

    if (arena != 0) {
        cell = (unsigned int *)cppPlacementNewReturnBlock_Metropolis(
                   16, guiArenaAllocBlock_Metropolis(arena));
        *(void **)(w + W_CH_POSITION) = cell;
        *(float *)&cell[0] = 255.0f;
        *(float *)&cell[1] = 108.0f;
        cell[2] = 0; cell[3] = 0;

        cell = (unsigned int *)cppPlacementNewReturnBlock_Metropolis(
                   16, guiArenaAllocBlock_Metropolis(arena));
        *(void **)(w + W_CH_UNK08) = cell;
        cell[0] = 0; cell[1] = 0;
        cell[0] = 0x600e5092u;                     /* over the zero, four apart */
        cell[2] = 0; cell[3] = 0;

        cell = (unsigned int *)cppPlacementNewReturnBlock_Metropolis(
                   16, guiArenaAllocBlock_Metropolis(arena));
        *(void **)(w + W_CH_SCALE) = cell;
        cell[0] = 0; cell[1] = 0; cell[2] = 0; cell[3] = 0;

        cell = (unsigned int *)cppPlacementNewReturnBlock_Metropolis(
                   16, guiArenaAllocBlock_Metropolis(arena));
        *(void **)(w + W_CH_COLOR) = cell;
        cell[0] = 0; cell[1] = 0; cell[2] = 0; cell[3] = 0;
    }

    guiAnimImageBehaviorInit_Metropolis(imageA, g_guiBracketAnimDefA, arena);
    guiAnimBehaviorResolveResourceKey_Metropolis(imageA, g_guiMissionDefBlock + 28816, 12);
    guiAnimBehaviorSetCell2CScalar_0x4c5b90(imageA, 0.02f);
    guiBehaviorSetVisibleFloat_Metropolis(imageA, 1);
    *guiBehaviorGetColorPtr_Metropolis(imageA) = 0x332299deu;

    guiAnimImageBehaviorInit_Metropolis(imageB, g_guiBracketAnimDefB, arena);
    guiAnimBehaviorResolveResourceKey_Metropolis(imageB, g_guiMissionDefBlock + 28816, 13);
    guiBehaviorSetVisibleFloat_Metropolis(imageB, 1);
    *guiBehaviorGetColorPtr_Metropolis(imageB) = 0x332299deu;

    **(unsigned int **)(w + W_CH_COLOR) = 0x8066ccffu;
    *(int *)(w + 408) = 0;
    **(unsigned int **)(w + W_CH_SCALE) = 0;
}
