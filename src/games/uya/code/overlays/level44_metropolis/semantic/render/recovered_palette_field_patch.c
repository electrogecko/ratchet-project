/* Recovered direct-call palette field patch over a render list (Task 16, unnamed recovered-call
 * tier -- not linked). Brief: .agents/tasks/16_unnamed_directcall_tier.md */
#include "uya_overlay_types.h"

extern int            g_renderObjectIndices[];   /* 0x2be100, negative-terminated */
extern unsigned char *g_renderObjectTable[];     /* 0x2b6c00, one pointer per index */
extern unsigned short g_palettePairs[];          /* 0x2bdb00, two shorts per entry */

#define OBJ_COUNT     0x000F   /* byte */
#define OBJ_ELEMENTS  0x001C

#define EL_FIELD_A    0x0000
#define EL_FIELD_B    0x0020
#define EL_PAL_INDEX  0x0033   /* byte */
#define EL_STRIDE     80

#define FIELD_MASK    0xFFFFC000u   /* keeps the top 18 bits, clears the low 14 */

/* metropolisRecoveredDirectCall_004ba5c0  192 bytes / 48 instructions
 * proposed : renderPatchElementPaletteFields  == metropolisRecoveredDirectCall_004ba5c0 0x4ba5c0
 * evidence : sole caller `renderFrameViewPass`; it walks a terminated index list and rewrites a
 *            14-bit field in two words of every element from a palette pair.
 * contract : (void) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : all three globals are unnamed elsewhere; "palette" is from the two-shorts-per-index
 *            shape, and the 14-bit field's meaning is not visible
 *
 * ## `lui` + `ori` IS CORRECT HERE FOR A BIT-31 CONSTANT -- AND THAT REFINES THE BATCH-4 RULE
 *
 *     lui $6,0xffff
 *     ori $6,$6,0xc000        ; -> 0xffffffffffffc000 in 64 bits
 *     and $2,$2,$6
 *
 * Batch 4 recorded that a 32-bit literal with bit 31 set must be built `dli`/`dsll`/`ori`, because
 * `lui` sign-extends. That is true **when the upper 32 bits matter** -- when the value is stored
 * whole or compared 64-bit. Here the constant is only ever an `and` mask whose result is written
 * back with `sw`, so the sign-extended upper word is discarded and the cheaper `lui`+`ori` is
 * both correct and what the compiler chose.
 *
 * **The rule is about the use, not the constant.** A mask feeding a 32-bit store may use
 * `lui`+`ori`; a value that is stored or compared as 64 bits may not. Three prior sightings
 * (batches 4, 12, 25) were all the second kind, which is why the distinction had not surfaced.
 *
 * ## THE LIST IS NEGATIVE-TERMINATED, NOT `-1`-TERMINATED
 *
 *     bltz $3,return          ; entry check before the loop
 *     ...
 *     bgez $2,outer           ; loop-tail check
 *
 * Both tests are sign tests, so **any** negative value ends the walk. Writing `!= -1` is a
 * narrower condition that happens to agree on the data as it stands.
 *
 * ## THE TWO PATCHES SHARE A LOAD THROUGH TWO BRANCH-LIKELY SLOTS
 *
 *     beqzl $3,0x4ba63c
 *       lh $3,2($5)           ; annulled: fetch the SECOND short
 *     ... patch field A with the first short ...
 *     lh $3,2($5)             ; and fetch it again here
 *     beqzl $3,0x4ba658
 *       lbu $2,15($8)         ; annulled: reload the element count
 *
 * The second short is loaded on both paths -- once from the annulled slot when the first short was
 * zero, once inline after the first patch. Two textual loads of one value. Likewise the element
 * count is re-read from `obj[+0x0f]` on both paths rather than held, so a callee changing it would
 * change the loop bound -- except there is no callee; this is pure aliasing conservatism.
 *
 * A zero short means "leave this field alone", and the two fields are gated independently: an
 * entry may patch `+0x00`, `+0x20`, both, or neither.
 *
 * ## Two nested walks with different terminators
 *
 * The outer walk is over a negative-terminated **index** list, indirecting through a pointer table.
 * The inner walk is a plain count over 80-byte elements. So an object with `count == 0` is skipped
 * by a `beqz` before its element pointer is ever used -- but that pointer is loaded first, in the
 * `beqz` delay slot.
 */
void renderPatchElementPaletteFields_Metropolis(void)
{
    int *cursor = g_renderObjectIndices;

    if (*cursor < 0) {
        return;
    }

    do {
        unsigned char *object = g_renderObjectTable[*cursor];
        unsigned char *element = *(unsigned char **)(object + OBJ_ELEMENTS);
        int i = 0;

        if (object[OBJ_COUNT] != 0) {
            do {
                unsigned short *pair = &g_palettePairs[element[EL_PAL_INDEX] * 2];

                if (pair[0] != 0) {
                    *(unsigned int *)(element + EL_FIELD_A) =
                        (*(unsigned int *)(element + EL_FIELD_A) & FIELD_MASK) | pair[0];
                }
                if (pair[1] != 0) {
                    *(unsigned int *)(element + EL_FIELD_B) =
                        (*(unsigned int *)(element + EL_FIELD_B) & FIELD_MASK) | pair[1];
                }
                i++;
                element += EL_STRIDE;
            } while (i < object[OBJ_COUNT]);
        }
        cursor++;
    } while (*cursor >= 0);
}
