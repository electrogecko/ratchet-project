/* Recovered HUD scratch bump allocator (Task 18, gui/hud/matchHud cluster --
 * not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

extern unsigned char *g_hudScratchBaseSource; /* 0x25b9c0 -- +128 of the layout
                                               * record written by
                                               * levelInitMemoryLayout at 0x45eb60 */
extern unsigned char *g_hudScratchCursor;     /* 0x248370 -- absolute `lui $1,0x25` */
extern unsigned char *g_hudScratchLimit;      /* 0x248374 -- absolute, likewise */

#define HUD_SCRATCH_BYTES 0x64000   /* 409600 = 400 KiB */

extern void hudScratchInitAllocator_Metropolis(void);   /* 0x45d188 */

/* hudScratchInitAllocator_Metropolis  0x45d188  44 bytes / 11 instructions
 * name     : TSV name retained.
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none.
 *
 * Publishes a 400 KiB bump region: cursor at the base, limit at base + 0x64000.
 * The base is read from `0x25b9c0`, which `levelInitMemoryLayout` writes as
 * `sw $3,128($16)` -- field `+0x80` of the layout record at `0x25b940`. So the
 * arena is carved out of the level's memory layout, not statically reserved.
 *
 * ## THE THREE GLOBALS USE THREE DIFFERENT BASES IN ELEVEN INSTRUCTIONS
 *
 *     lui $2,0x26 / lw $4,-17984($2)      ; 0x25b9c0
 *     lui $1,0x25 / sw $4,-31888($1)      ; 0x248370
 *     lui $1,0x25 / sw $3,-31884($1)      ; 0x248374
 *
 * The second `lui $1,0x25` is re-materialised rather than reused across two
 * consecutive stores four bytes apart. Preserve both.
 *
 * `0x248370` and `0x248374` are 560 and 564 bytes past `$gp`, well inside
 * `$gp`-relative reach, and retail still addresses them absolutely at every one of
 * the seven sites in this file. Do not "simplify" them to `$gp`.
 *
 * ## A DISPLACEMENT DOES NOT IDENTIFY A GLOBAL
 *
 * `-31808($28)` is `0x240500` and `-31808($1)` after `lui $1,0x25` is `0x2483c0`.
 * Cross-referencing on the displacement text alone conflates them, and did once
 * while this file was being written. Resolve the base register first.
 */
void hudScratchInitAllocator_Metropolis(void)
{
    unsigned char *base = g_hudScratchBaseSource;

    g_hudScratchCursor = base;
    g_hudScratchLimit = base + HUD_SCRATCH_BYTES;
}

/* hudScratchAllocAligned_Metropolis  0x45d1b8  124 bytes / 31 instructions
 * name     : TSV name retained.
 * contract : (int size, int unused, const char *file, int line) -> void *
 *            (NULL on exhaustion)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `file`/`line` are named from the call-site pattern, not from a use --
 *            the body reads neither. See "IT HAS FOUR PARAMETERS AND READS ONE".
 *
 * ## IT HAS FOUR PARAMETERS AND READS ONE
 *
 * Corrected after this file was first written with `(int size)`. All five call sites
 * in the overlay marshal `$4`-`$7`, always with the same shape:
 *
 *     daddu $4,$0,$0 / daddu $5,$0,$0 / daddu $6,$16,$0 / addiu $7,$0,382
 *     daddu $4,$17,$0 / daddu $5,$0,$0 / daddu $6,$21,$0 / addiu $7,$0,926
 *
 * `$5` is zero at every site, `$6` is a fixed data pointer per calling module, and
 * `$7` is a small number that increases with the call's position in its caller --
 * 382, 383, 384 in `hudNotifyInitSlotsAndBuffers`; 926 and 974 in
 * `levelLoadCopyHudTexturePayloads`. That is a `__FILE__`/`__LINE__` pair from a
 * debug allocator macro whose release body ignores them.
 *
 * The declaration matters even though the body does not use them: a one-parameter
 * prototype makes every call site look like it marshals three dead registers, and
 * the invariant gate's prototype checker exists precisely to catch that.
 *
 * ## THREE OF THE FIVE CALL SITES REQUEST ZERO BYTES
 *
 * `hudNotifyInitSlotsAndBuffers` passes `$4 = 0` three times. Zero passes the bounds
 * test, rounds to zero, and advances the cursor by nothing -- so all three calls
 * return the **same** pointer, the arena base, and the three globals they populate
 * alias each other. Not a misreading: `daddu $4,$0,$0` at 0x45cddc, 0x45cdf4 and
 * 0x45ce18.
 *
 * ## THE BOUNDS CHECK USES THE RAW SIZE AND THE CURSOR ADVANCES BY THE ROUNDED ONE
 *
 *     slt  $2,$2,$16          ; remaining < size          <- RAW size
 *     bnez $2,fail
 *     ...
 *     addiu $5,$16,15
 *     and   $16,$5,$3         ; ($3 = 0xfffffff0)         <- rounded, AFTER the test
 *     addu  $4,$4,$16
 *     sw    $4,-31888($1)     ; cursor += rounded
 *
 * A request that exactly fits the remaining space still rounds up, so the cursor
 * can be pushed **up to 15 bytes past the limit** and the next call sees a negative
 * remaining. Reproduce this; do not round before the test.
 *
 * ## THE TEST IS SIGNED
 *
 * `slt`, not `sltu`. A negative `size` makes `remaining < size` false, so it
 * succeeds, and `(size + 15) & ~15` then moves the cursor **backwards**. Nothing
 * rejects it.
 *
 * ## IT ROUNDS THE SIZE, NOT THE POINTER
 *
 * The returned pointer is the cursor as it stood -- `daddu $2,$4,$0` before the
 * advance -- with no alignment applied to it. The result is 16-aligned only because
 * every advance is a multiple of 16 and the initial base happens to be aligned. The
 * "Aligned" in the name describes the stride, not the return.
 *
 * ## INITIALISATION IS LAZY AND KEYED ON A NULL CURSOR
 *
 *     bnez $2,skip
 *     daddu $16,$4,$0         ; delay slot -- the size is captured either way
 *     jal  0x45d188
 *
 * An ordinary `bnez`, so the size reaches `$16` on both paths. A cursor that
 * legitimately reaches 0 would re-initialise the arena; it cannot here, because the
 * base comes from a level allocation.
 *
 * ## BOTH EXITS RESTORE `$16` SEPARATELY
 *
 *     beqz $0,done            ; unconditional
 *     ld   $16,0($29)         ; delay slot
 *   fail:
 *     ld   $16,0($29)         ; the same restore, duplicated
 *   done:
 *     ld $31,8($29) / jr $31 / addiu $29,$29,16
 *
 * Two copies of one instruction because the success path's `beqz $0` needed a delay
 * slot to fill. `$2` is zeroed in the *earlier* `bnez`'s delay slot, so the failure
 * return value is set long before the failure path is reached.
 */
void *hudScratchAllocAligned_Metropolis(int size, int unused, const char *file, int line)
{
    unsigned char *cursor;
    int rounded;

    (void)unused;    /* marshalled by every caller, read by none */
    (void)file;
    (void)line;

    if (g_hudScratchCursor == 0) {
        hudScratchInitAllocator_Metropolis();
    }

    cursor = g_hudScratchCursor;
    if ((int)(g_hudScratchLimit - cursor) < size) {   /* signed; raw size */
        return 0;
    }

    rounded = (size + 15) & ~15;
    g_hudScratchCursor = cursor + rounded;
    return cursor;                                    /* unrounded */
}
