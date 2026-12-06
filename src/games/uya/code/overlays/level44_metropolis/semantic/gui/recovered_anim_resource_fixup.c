/* Recovered GUI widget anim-resource lookup and load-time pointer fixup (Task 18,
 * gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define W_RES_COUNT  0x18   /* widget: number of {key,value} pairs */
#define W_RES_TABLE  0x1c   /* widget: the pairs themselves, 8-byte stride */

#define R_SCALE      0x0c   /* resource: float, rescaled at fixup */
#define R_ENTRYCOUNT 0x06   /* resource: signed halfword */
#define R_PTR_10     0x10   /* five offset-to-pointer slots */
#define R_PTR_14     0x14
#define R_PTR_18     0x18   /* the 16-byte entry table */
#define R_PTR_1C     0x1c
#define R_PTR_20     0x20   /* optional: only relocated when nonzero */

extern int g_guiAnimResourceFixupCount;   /* 0x242bdc -- gp-21860 AND absolute */
extern unsigned char g_guiFixupScopeA[];  /* 0x245420 */
extern unsigned char g_guiFixupScopeB[];  /* 0x245460 */
extern unsigned char g_guiFixupScopeC[];  /* 0x245490 */

extern void debugScopeMarker(const void *label, ...);            /* 0x128bf0 */
extern void *guiFixupAnimResourcePointers_Metropolis(void *res); /* 0x4c43b0 */
extern int guiFindWidgetAnimResource_Metropolis(void *widget, int key); /* 0x4c6578 */

/* guiFindWidgetAnimResource_Metropolis  0x4c6578  80 bytes / 20 instructions
 * name     : TSV name retained.
 * contract : (void *widget, int key) -> int      (0 when absent)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * A linear scan of 8-byte `{key, value}` pairs at `widget + 0x1c`, count at
 * `widget + 0x18`. Absent and "present with value 0" are indistinguishable to the
 * caller -- `$7` is zeroed in the `blez`'s delay slot and returned unchanged.
 *
 * ## ENTRY 0 IS PEELED OUT OF THE LOOP AND USES A DIFFERENT ADDRESSING FORM
 *
 *     lw   $2,28($4)           ; widget + 0x1c, direct displacement
 *     bne  $2,$5,loop
 *     addiu $6,$6,1
 *     beqz $0,done
 *     lw   $7,4($9)            ; $9 = widget + 28, so value is 4($9)
 *   loop: ... sll $2,$6,0x3 / addu $2,$2,$9 / lw $3,0($2) ...
 *
 * The peeled test reads the key at `28($4)` and the value at `4($9)` -- two different
 * base registers for two words of the same entry.
 *
 * ## THE INDEX IS INCREMENTED IN THE MATCH TEST'S DELAY SLOT
 *
 *     bne  $3,$5,loop
 *     addiu $6,$6,1            ; ordinary bne: runs on the match too
 *     lw   $7,4($2)
 *
 * So on a hit the index is already one past, and the value is read through `$2`,
 * which still points at the matching entry. The index is never returned, so this is
 * only a hazard for anyone rewriting the loop to return it.
 */
int guiFindWidgetAnimResource_Metropolis(void *widget, int key)
{
    char *w = (char *)widget;
    int count = *(int *)(w + W_RES_COUNT);
    int *table = (int *)(w + W_RES_TABLE);
    int result = 0;
    int i = 0;

    if (count <= 0) {
        return 0;
    }
    if (table[0] == key) {
        return table[1];
    }
    for (i = 1; i < count; i++) {
        if (table[i * 2] == key) {
            result = table[i * 2 + 1];
            break;
        }
    }
    return result;
}

/* guiAnimBehaviorResolveResourceKey_Metropolis  0x4c5b60  48 bytes / 12 instructions
 * name     : TSV name retained.
 * contract : (void *behaviour, void *widget, int key) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * `behaviour->+0x34 = guiFindWidgetAnimResource(widget, key)`. The two arguments are
 * shuffled down a register each -- `$5`->`$4`, `$6`->`$5` -- with the second move in
 * the `jal` delay slot, and `$16` carries the behaviour across the call purely to
 * reach the store.
 */
void guiAnimBehaviorResolveResourceKey_Metropolis(void *behaviour, void *widget, int key)
{
    *(int *)((char *)behaviour + 0x34) =
        guiFindWidgetAnimResource_Metropolis(widget, key);
}

/* guiFixupWidgetAnimResources_Metropolis  0x4c64d8  156 bytes / 39 instructions
 * name     : TSV name retained.
 * contract : (void *widget) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x128bf0` is below the overlay base, so its contract is not readable
 *            here; it is called three times with three different string-shaped
 *            pointers and, once, with two extra arguments. Named as a debug scope
 *            marker on that shape alone.
 *
 * ## IT RELOCATES THE *VALUE* HALF OF EACH PAIR, IN PLACE, BEFORE RECURSING
 *
 *     lw   $2,4($16)           ; pair.value -- a file-relative offset
 *     addu $2,$2,$18           ; += the widget base
 *     sw   $2,4($16)
 *     jal  0x4c43b0            ; and fix up what it now points at
 *     daddu $4,$2,$0
 *
 * So the `value` returned by `guiFindWidgetAnimResource` is a *pointer* after fixup
 * and an offset before it. Anything reading that field has to know which side of load
 * time it is on.
 *
 * ## THE GLOBAL COUNTER IS READ ABSOLUTELY AND WRITTEN `$gp`-RELATIVE
 *
 *     lui $2,0x24 / lw $2,11228($2)     ; 0x242bdc
 *     addiu $2,$2,1
 *     sw $2,-21860($28)                 ; 0x242bdc
 *
 * The same address, both modes, in three consecutive instructions, and the store is
 * in the loop-back branch's delay slot so it runs on the final iteration too. Fourth
 * occurrence of this pattern in the cluster.
 *
 * ## THE FINAL MARKER'S CONSTANT IS SPLIT ACROSS THE LOOP GUARD
 *
 *     blez $17,tail
 *     lui  $4,0x24             ; delay slot -- the empty-table path's half
 *     ... loop ...
 *     lui  $4,0x24             ; the loop-exit path's half
 *   tail: jal 0x128bf0 / addiu $4,$4,21648
 *
 * Two `lui`s for one constant, one per path, completed by a single `addiu` at the
 * target. Reading the tail alone leaves `$4` looking uninitialised.
 */
void guiFixupWidgetAnimResources_Metropolis(void *widget)
{
    char *w = (char *)widget;
    int *pair = (int *)(w + W_RES_TABLE);
    int n = *(int *)(w + W_RES_COUNT);

    debugScopeMarker(g_guiFixupScopeA);
    debugScopeMarker(g_guiFixupScopeB, pair, n);

    while (n > 0) {
        char *res = (char *)(*(int *)((char *)pair + 4) + (int)w);

        *(char **)((char *)pair + 4) = res;
        guiFixupAnimResourcePointers_Metropolis(res);
        pair = (int *)((char *)pair + 8);
        g_guiAnimResourceFixupCount = g_guiAnimResourceFixupCount + 1;
        n--;
    }

    debugScopeMarker(g_guiFixupScopeC);
}

/* guiFixupAnimResourcePointers_Metropolis  0x4c43b0  244 bytes / 61 instructions
 * name     : TSV name retained.
 * contract : (void *resource) -> void *      (returns its argument)
 * confidence: medium-high
 * matchable: NO -- two `plzcw`
 * risks    : the four source words per entry are named by what the code does to them
 *            (two fixed-point shifts, two log2s), not by a consumer. `0x3b5279bc` is
 *            transcribed; its meaning is not identified.
 *
 * ## THE ONLY NON-MATCHABLE FUNCTION IN THIS CLUSTER
 *
 * The pre-batch triage over all 110 open entries found exactly one hand-written tell,
 * and it is here:
 *
 *     plzcw $4,$4
 *     subu  $4,$11,$4          ; $11 = 30
 *
 * `plzcw` counts leading bits equal to the sign bit, minus one, per word half. For a
 * positive power of two `2^k` that is `30 - k`, so `30 - plzcw(v)` **is `log2(v)`**.
 * The same idiom the hand-off records for `mode4PageCarouselUploadTextureRect` and
 * `loadingGifEmitScaledSprite`, and it makes this function permanently unmatchable:
 * MMI has a C spelling, but not one GCC will emit.
 *
 * Two of them, on the words at entry `+8` and `+12` -- so those two fields are
 * power-of-two dimensions and become exponents.
 *
 * ## FIVE OFFSET-TO-POINTER SLOTS, AND ONLY THE LAST IS OPTIONAL
 *
 * `+0x10`, `+0x14`, `+0x18` and `+0x1c` are relocated unconditionally; `+0x20` only
 * when nonzero. The four unconditional loads are issued before any of the stores, and
 * the store to `+0x1c` sits in the `beqz`'s delay slot -- so it happens on both arms.
 *
 * ## THE ENTRY IS REWRITTEN IN PLACE, HIGH HALF FIRST, LOW HALF ZEROED LAST
 *
 * Each 16-byte entry is read as four words and written back as four halfwords at
 * `+8`, `+10`, `+12`, `+14` plus an `sd $0,0(...)` that zeroes `+0..+7`:
 *
 *   | written | value |
 *   |---|---|
 *   | `+0x08` | `entry[1] >> 4` (arithmetic) |
 *   | `+0x0a` | `entry[0] >> 4` (arithmetic) |
 *   | `+0x0c` | `log2(entry[2])` |
 *   | `+0x0e` | `log2(entry[3])` |
 *   | `+0x00..+0x07` | zero |
 *
 * All four source words are loaded before the first store, so the in-place rewrite is
 * safe. `sra`, not `srl`: the two fixed-point fields are signed 28.4.
 *
 * ## THE TABLE POINTER IS RELOADED FIVE TIMES PER ITERATION
 *
 *     lw $2,24($8) / addu $2,$5,$2 / sh ...
 *     lw $3,24($8) / addu $3,$5,$3 / sh ...
 *     ... five times, once per store
 *
 * while the *source* pointer `$9` is held in a register and advanced by 16 at the
 * bottom. Two pointers to the same entry, one cached and one reloaded, in one loop.
 *
 * ## THE SCALE IS MULTIPLIED BY A CONSTANT NOBODY IN THIS BATCH READS
 *
 *     lui $1,0x3b52 / ori $1,$1,0x79bc / mtc1 $1,$f1
 *     mul.s $f0,$f0,$f1
 *     swc1  $f0,12($8)
 *
 * `0x3b5279bc` is `0.0032114752f`. It is not `pi/180`, not `1/60`, and not their
 * product; `1/0.0032114752` is 311.38, which matches nothing in the project's notes.
 * Recorded as a raw constant rather than folded into anything.
 *
 * The multiply happens **once**, before the loop, and its store is in the `blez`'s
 * delay slot -- so an entry count of zero still rescales the field.
 *
 * ## THE COUNT IS RE-READ FROM MEMORY EVERY ITERATION
 *
 *     lh $2,6($8)              ; before the loop
 *     ... loop body ...
 *     lh $2,6($8)              ; and again at the bottom
 *
 * A signed halfword, reloaded, so a callee that changed it would be observed -- there
 * is no callee. Two loads for one invariant.
 */
void *guiFixupAnimResourcePointers_Metropolis(void *resource)
{
    char *r = (char *)resource;
    int optional;
    unsigned char *entry;
    int i;

    *(char **)(r + R_PTR_10) = *(char **)(r + R_PTR_10) + (int)r;
    *(char **)(r + R_PTR_14) = *(char **)(r + R_PTR_14) + (int)r;
    *(char **)(r + R_PTR_18) = *(char **)(r + R_PTR_18) + (int)r;
    optional = *(int *)(r + R_PTR_20);
    *(char **)(r + R_PTR_1C) = *(char **)(r + R_PTR_1C) + (int)r;   /* delay slot */
    if (optional != 0) {
        *(char **)(r + R_PTR_20) = (char *)(optional + (int)r);
    }

    *(float *)(r + R_SCALE) = *(float *)(r + R_SCALE) * 0.0032114752f;

    entry = *(unsigned char **)(r + R_PTR_18);
    for (i = 0; i < *(short *)(r + R_ENTRYCOUNT); i++) {
        int w0 = *(int *)(entry + 0);
        int w1 = *(int *)(entry + 4);
        int w2 = *(int *)(entry + 8);
        int w3 = *(int *)(entry + 12);
        unsigned char *dst;

        dst = *(unsigned char **)(r + R_PTR_18) + i * 16;
        *(short *)(dst + 10) = (short)(w0 >> 4);
        dst = *(unsigned char **)(r + R_PTR_18) + i * 16;
        *(short *)(dst + 8) = (short)(w1 >> 4);
        dst = *(unsigned char **)(r + R_PTR_18) + i * 16;
        *(short *)(dst + 12) = (short)(30 - __builtin_plzcw(w2));   /* log2 */
        dst = *(unsigned char **)(r + R_PTR_18) + i * 16;
        *(short *)(dst + 14) = (short)(30 - __builtin_plzcw(w3));   /* log2 */
        dst = *(unsigned char **)(r + R_PTR_18) + i * 16;
        *(long long *)(dst + 0) = 0;
        entry += 16;
    }
    return resource;
}
