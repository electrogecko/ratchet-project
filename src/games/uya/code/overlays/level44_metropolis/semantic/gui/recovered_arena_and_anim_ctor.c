/* Recovered GUI block arena (init / alloc) and the anim-behaviour constructor that
 * drives it (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define A_BASE       0x00
#define A_LIMIT      0x04
#define A_BLOCKSIZE  0x08
#define A_CURSOR     0x0c
#define A_COUNT      0x10
#define A_FREE_LIST  0x14

#define B_CH_POSITION 0x00
#define B_CH_SCALE    0x04
#define B_CH_UNK08    0x08
#define B_CH_COLOR    0x0c
#define B_CH_VISIBLE  0x10
#define B_OWNED       0x14   /* four guard bytes, +0x14..+0x17 */
#define B_BYTE18      0x18
#define B_WORD1C      0x1c
#define B_ARENA       0x20

#define VT_ANIM_BASE  0x245408

extern unsigned char g_guiAssertFile[];    /* 0x2454c8 -- shared by both asserts */
extern unsigned char g_guiAssertInitMsg[]; /* 0x2454e8 */
extern unsigned char g_guiAssertAllocMsg[];/* 0x245510 */

extern void assertFail(const void *file, int line, const void *message);  /* 0x118e98 */
extern void *cppPlacementNewReturnBlock_Metropolis(int size, void *block); /* 0x4dfb48 */
extern void *guiAnimBehaviorBaseCtor_Metropolis(void *o);                  /* 0x4c5710 */
extern void guiBehaviorSetVisibleFloat_Metropolis(void *o, int visible);   /* 0x4c55f0 */
extern void *guiArenaAllocBlock_Metropolis(void *arena);                   /* 0x4c6658 */

/* guiInitLinearFreeListArena_Metropolis  0x4c65d0  124 bytes / 31 instructions
 * name     : TSV name retained -- and it is a good one: the arena is linear until
 *            exhausted and free-list-backed thereafter.
 * contract : (void *arena, int blockSize, void *base, void *limit) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * ## THE ASSERT IS UNSIGNED, SO A NEGATIVE BLOCK SIZE PASSES IT
 *
 *     sltiu $2,$17,4
 *     beqz  $2,ok
 *
 * `sltiu`, not `slti`. `blockSize < 4` fires the assert, but a negative size compares
 * as a very large unsigned and sails through -- and `guiArenaAllocBlock` then adds it
 * to the cursor with `addu`, moving the cursor backwards.
 *
 * ## THE ASSERT DOES NOT RETURN EARLY
 *
 * Execution falls straight into the six field stores whether or not `0x118e98` was
 * called. Whatever that routine does, this function assumes it comes back and then
 * builds the arena anyway.
 *
 * ## SIX STORES, AND THE CURSOR IS WRITTEN LAST
 *
 *     sw $18,0($16) / sw $19,4($16) / sw $17,8($16)
 *     sw $0,16($16) / sw $0,20($16) / sw $0,12($16)
 *
 * `+0x10` and `+0x14` before `+0x0c`, out of address order. All four callee-saved
 * registers are used to hold arguments across a call that happens on only one path.
 */
void guiInitLinearFreeListArena_Metropolis(void *arena, int blockSize, void *base,
                                           void *limit)
{
    char *a = (char *)arena;

    if ((unsigned int)blockSize < 4u) {
        assertFail(g_guiAssertFile, 38, g_guiAssertInitMsg);   /* and falls through */
    }
    *(void **)(a + A_BASE) = base;
    *(void **)(a + A_LIMIT) = limit;
    *(int *)(a + A_BLOCKSIZE) = blockSize;
    *(int *)(a + A_COUNT) = 0;
    *(void **)(a + A_FREE_LIST) = 0;
    *(int *)(a + A_CURSOR) = 0;
}

/* guiArenaAllocBlock_Metropolis  0x4c6658  140 bytes / 35 instructions
 * name     : TSV name retained.
 * contract : (void *arena) -> void *      (NULL after the assert)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * ## THE RETURN VALUE IS SET IN A DELAY SLOT ON EVERY ONE OF THE THREE PATHS
 *
 *     beqz  $4,linear
 *     daddu $2,$4,$0           ; free-list path: $2 = the head, set before the test
 *     ...
 *     beqz  $0,done
 *     addu  $2,$2,$6           ; linear path: $2 = base + old cursor
 *     ...
 *     jal   0x118e98
 *     daddu $2,$0,$0           ; hmm -- this one is AFTER the call, at 0x4c66d4
 *
 * The free-list path computes its result before it knows it will take that path, and
 * the linear path computes `base + cursor` in an unconditional branch's delay slot
 * using the cursor value loaded *before* it was advanced. Neither survives being
 * rewritten as a single `return` at the bottom.
 *
 * ## THE OVERFLOW TEST IS UNSIGNED AND IS THE ONLY BOUND
 *
 *     addu $4,$6,$3            ; cursor + blockSize
 *     sltu $2,$2,$4            ; limit < that
 *     bnezl $2,assert
 *
 * `sltu`, and no check that `cursor + blockSize` did not wrap. `limit` here is the
 * raw word at `+0x04`, which `guiInitLinearFreeListArena` sets from its fourth
 * argument -- so it is a size or an end pointer depending on what the caller passed,
 * and the arithmetic works either way only because `+0x00` is added separately.
 *
 * ## THE COUNT IS INCREMENTED ON BOTH SUCCESS PATHS, WITH TWO SEPARATE LOAD/STORE PAIRS
 *
 * `lw $3,16($5) / addiu $3,$3,1 / sw $3,16($5)` appears once in the free-list arm and
 * once in the linear arm. `guiArenaFreeBlock` has the matching decrement.
 *
 * ## THE ASSERT ARM RE-MATERIALISES A CONSTANT ITS OWN DELAY SLOT ALREADY BUILT
 *
 *     bnezl $2,0x4c66c0
 *     lui   $4,0x24            ; annulled on fall-through
 *   0x4c66c0: lui $6,0x24 / addiu $4,$4,21704 / addiu $6,$6,21776
 *
 * The `lui` for the file-name pointer lives in the branch-likely's delay slot and the
 * `addiu` that completes it lives at the target. Split across the branch, so reading
 * the target block alone leaves `$4` looking uninitialised.
 */
void *guiArenaAllocBlock_Metropolis(void *arena)
{
    char *a = (char *)arena;
    void *head = *(void **)(a + A_FREE_LIST);
    int cursor, blockSize;

    if (head != 0) {
        *(int *)(a + A_COUNT) = *(int *)(a + A_COUNT) + 1;
        *(void **)(a + A_FREE_LIST) = *(void **)head;
        return head;
    }

    cursor = *(int *)(a + A_CURSOR);
    blockSize = *(int *)(a + A_BLOCKSIZE);
    if ((unsigned int)*(int *)(a + A_LIMIT) < (unsigned int)(cursor + blockSize)) {
        assertFail(g_guiAssertFile, 84, g_guiAssertAllocMsg);
        return 0;
    }
    *(int *)(a + A_CURSOR) = cursor + blockSize;
    *(int *)(a + A_COUNT) = *(int *)(a + A_COUNT) + 1;
    return *(char **)(a + A_BASE) + cursor;
}

/* guiAnimBehaviorCtor_Metropolis  0x4c5728  292 bytes / 73 instructions
 * name     : TSV name retained.
 * contract : (void *object, int word1c, void *arena) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `word1c` is stored and not read anywhere in this batch.
 *
 * ## IT ALLOCATES **FIVE** CHANNEL CELLS, AND THE DESTRUCTOR FREES FOUR
 *
 * Five identical blocks -- `guiArenaAllocBlock`, placement-new 16 bytes into it, store
 * the pointer, zero all four words -- writing the pointers to `+0x00`, `+0x08`,
 * `+0x04`, `+0x0c` and `+0x10`, in that order.
 *
 * `guiAnimBehaviorDtor` frees `+0x00`, `+0x08`, `+0x04` and `+0x0c` -- the same four,
 * in the same shuffled order -- and **never frees `+0x10`.** Whether that is a leak
 * depends on whoever else owns the visible-channel cell; nothing in this batch does.
 *
 * This also settles the gap left open in `recovered_behavior_channel_setters.c`:
 * `+0x08` is a fifth 16-byte cell of exactly the same shape as the others, allocated
 * here, and it is `+0x10` -- not `+0x08` -- that the visible-float setter reads. The
 * channel map is now complete and read rather than inferred:
 *
 *   | offset | cell | written by |
 *   |---|---|---|
 *   | `+0x00` | float[4] | `guiBehaviorSetPositionVector` |
 *   | `+0x04` | float[4] | `guiBehaviorSetScaleVector` |
 *   | `+0x08` | 16 bytes, allocated and zeroed here | *(no setter found yet)* |
 *   | `+0x0c` | uint32[4] | the two progress-bar colour setters |
 *   | `+0x10` | float | `guiBehaviorSetVisibleFloat` |
 *
 * ## `operator new` IS A TWO-INSTRUCTION IDENTITY
 *
 *     jal 0x4dfb48
 *     addiu $4,$0,16
 *   0x4dfb48: jr $31 / daddu $2,$5,$0
 *
 * `cppPlacementNewReturnBlock` returns its second argument. The size 16 is passed and
 * discarded. Five calls to it, all with 16, all returning the block the arena just
 * handed back. Preserve the calls -- they are the placement-new operator the source
 * wrote, not dead code.
 *
 * ## THE ARENA POINTER IS STORED BEFORE THE NULL TEST DECIDES ANYTHING
 *
 *     beqz $4,skip
 *     sw   $4,32($16)          ; ordinary beqz -- `+0x20 = arena` even when null
 *
 * So an object built with no arena has `+0x20 == 0`, which is exactly the condition
 * `guiAnimBehaviorDtor` tests to skip all four frees. The two halves agree.
 *
 * **But the five channel pointers are then left uninitialised**, and the tail still
 * calls `guiBehaviorSetVisibleFloat`, which dereferences `+0x10`. A null-arena
 * construction dereferences garbage. Read as written; no caller in this batch passes
 * a null arena.
 *
 * ## THE ARENA IS RELOADED BEFORE EVERY ALLOCATION AFTER THE FIRST
 *
 * `lw $4,32($16)` four times, each scheduled into the *previous* block's tail -- so
 * the load for allocation N+1 sits between the placement-new call and the pointer
 * store of allocation N. The zeroing store `sw $0,12($2)` likewise lands in the next
 * `jal`'s delay slot four times over.
 *
 * ## THE FIVE GUARD BYTES ARE CLEARED IN THE ORDER 23, 20, 22, 21, 24
 *
 *     sb $0,23($16) / sb $0,20($16) / sb $0,22($16) / sb $0,21($16) / sb $0,24($16)
 *
 * Zero means "this cell is ours, free it" -- the sense the destructor's `bnezl` skip
 * implies. `+0x18` is cleared alongside them, in the final `jal`'s delay slot.
 */
void guiAnimBehaviorCtor_Metropolis(void *object, int word1c, void *arena)
{
    char *o = (char *)object;
    unsigned int *cell;

    *(void **)(o + B_ARENA) = arena;      /* stored even when null */
    if (arena != 0) {
        /* Five copies in retail, written out as five copies here. The first uses the
         * incoming register; the other four reload `+0x20`. */
        cell = (unsigned int *)cppPlacementNewReturnBlock_Metropolis(
                   16, guiArenaAllocBlock_Metropolis(arena));
        *(void **)(o + B_CH_POSITION) = cell;
        cell[0] = 0; cell[1] = 0; cell[2] = 0; cell[3] = 0;

        cell = (unsigned int *)cppPlacementNewReturnBlock_Metropolis(
                   16, guiArenaAllocBlock_Metropolis(*(void **)(o + B_ARENA)));
        *(void **)(o + B_CH_UNK08) = cell;
        cell[0] = 0; cell[1] = 0; cell[2] = 0; cell[3] = 0;

        cell = (unsigned int *)cppPlacementNewReturnBlock_Metropolis(
                   16, guiArenaAllocBlock_Metropolis(*(void **)(o + B_ARENA)));
        *(void **)(o + B_CH_SCALE) = cell;
        cell[0] = 0; cell[1] = 0; cell[2] = 0; cell[3] = 0;

        cell = (unsigned int *)cppPlacementNewReturnBlock_Metropolis(
                   16, guiArenaAllocBlock_Metropolis(*(void **)(o + B_ARENA)));
        *(void **)(o + B_CH_COLOR) = cell;
        cell[0] = 0; cell[1] = 0; cell[2] = 0; cell[3] = 0;

        cell = (unsigned int *)cppPlacementNewReturnBlock_Metropolis(
                   16, guiArenaAllocBlock_Metropolis(*(void **)(o + B_ARENA)));
        *(void **)(o + B_CH_VISIBLE) = cell;
        cell[0] = 0; cell[1] = 0; cell[2] = 0; cell[3] = 0;
    }

    *(int *)(o + B_WORD1C) = word1c;
    o[B_OWNED + 3] = 0;
    o[B_OWNED + 0] = 0;
    o[B_OWNED + 2] = 0;
    o[B_OWNED + 1] = 0;
    o[B_BYTE18] = 0;
    guiBehaviorSetVisibleFloat_Metropolis(object, 1);
}
