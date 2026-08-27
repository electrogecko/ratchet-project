/* Recovered GUI memory-map initialisation (Task 18, gui/hud/matchHud cluster --
 * not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define MM_ARENA        0x1fc90    /* 130192 -- the block arena header */
#define MM_MAP_OBJECTS  0x1fca8    /* 130216 -- what guiMemoryMapCtor builds */
#define MM_RESOURCES    28816
#define MM_ARENA_BYTES  28800      /* == 1800 * 16, the region cleared below */

extern unsigned char *g_guiMissionDefBlock;  /* 0x242bd0 -- read in batch 12 */
extern int g_guiMissionDefModeGate;          /* 0x24145c */
extern unsigned char g_guiInitScopeLabel[];  /* 0x245878 */
extern unsigned char g_guiInitUnalignedSrc[];/* 0x245898 -- 8 bytes, copied unaligned */

extern void guiArenaPreInit_0x4c65c8(void *arena);                        /* 0x4c65c8 */
extern void guiInitLinearFreeListArena_Metropolis(void *arena, int blockSize,
                                                  void *base, void *limit);
extern void *guiMemoryMapCtor_Metropolis(void *objects);                  /* 0x4cb2d0 */
extern void guiFixupWidgetAnimResources_Metropolis(void *widget);         /* 0x4c64d8 */
extern void guiMemoryMapBindHudResources_Metropolis(void *objects, void *map,
                                                    void *arena);         /* 0x4cb3e8 */
extern void debugScopeMarker(const void *label, ...);                     /* 0x128bf0 */
extern void memFillLike(void *dst, int value, int size);                  /* 0x11d534 */
extern void dmaWaitIdle(int channel);                                     /* 0x1264e0 */
extern void assetBindTexturePayload(void *dst, unsigned int src, int len); /* 0x487750 */
extern void assetCommitBoundPayloads(int mode);                           /* 0x4877b0 */
extern void *guiArenaScratchAt_0x4c6708(int offset);                      /* 0x4c6708 */
extern void *uiSelectRenderTarget_0x4a0270(int which);                    /* 0x4a0270 */
extern void uiPublishRenderTarget_0x4a0558(void *a, void *b, void *c);     /* 0x4a0558 */
extern void *hudTextureBindGroup_0x45eca0(int arg);                        /* 0x45eca0 */

/* guiMemoryMapInit_Metropolis  0x4cba40  836 bytes / 209 instructions
 * name     : TSV name retained.
 * contract : (void *map, void *scopeArg) -> void *      (returns `map`)
 * confidence: medium
 * matchable: NO -- unaligned `ldl`/`ldr`/`sdl`/`sdr`
 * risks    : nine of the callees are outside this task's scope and are named from
 *            their call shape only. The `0x1f0b80` table's field offsets are
 *            transcribed. The two asset paths at the tail are structurally read but
 *            their effect is not established.
 *
 * ## IT IS NOT MATCHABLE, FOR A REASON THE PRE-BATCH SCAN DID NOT LOOK FOR
 *
 *     ldl $2,7($5) / ldr $2,0($5)
 *     sdl $2,7($29) / sdr $2,0($29)
 *
 * An unaligned eight-byte copy from `0x245898` to the top of the frame. GCC will not
 * emit this pair from an ordinary struct copy, which is why the hand-off's batch 461
 * marks the same idiom non-matchable. Task 18's pass-2 scan missed it for the same
 * reason it missed `lq`/`sq`: it reused the decline scanner's `VU` regex, and that
 * covers `lqc2`/`sqc2`, not the integer-unit transfers.
 *
 * The destination is a stack slot that is never read afterwards. A dead unaligned
 * copy, and it still has to be emitted.
 *
 * ## THE CLEAR AND THE ARENA DESCRIBE THE SAME REGION, WHICH IS THE CROSS-CHECK
 *
 *     addiu $3,$0,1799 / ... sw $0,0($2) x4 / addiu $2,$2,16 / bne $3,$4
 *     ...
 *     jal 0x4c65d0 with $5 = 16, $6 = map + 4, $7 = 28800
 *
 * 1800 iterations x 16 bytes = **28800**, starting at `map + 4` -- exactly the base and
 * limit handed to `guiInitLinearFreeListArena`, and exactly its block size. The loop
 * counts down to -1 like every other loop in this cluster, so 1799 means 1800 passes.
 *
 * `map + 0` itself is skipped by the clear and written separately with
 * `(map + 0x24ee0 + 3) & ~3` -- a 4-aligned pointer past the arena, stored as the
 * map's first word.
 *
 * ## A NOP DELAY LOOP, THREE INSTRUCTIONS OF WHICH objdump HIDES
 *
 *     addiu $3,$3,1
 *   L: sltiu $2,$3,8
 *     ...        <- objdump prints a bare `...`: three zero words
 *     bnez  $2,L
 *     addiu $3,$3,1
 *
 * This function is one of the nine the triage flagged for elision (206 listed against
 * `836/4 = 209`). The missing words are `nop`s **inside the loop body**, so this is a
 * deliberate timing delay, not padding -- the same construction the hand-off's batch
 * 439 records as non-matchable on its own. Counting the listed instructions and
 * assuming the loop is empty loses the delay entirely.
 *
 * ## IT PUBLISHES THE MAP INTO THE GLOBAL BATCH 12 READS
 *
 *     lui $1,0x24 / sw $19,11216($1)        ; 0x242bd0 = map
 *
 * `guiMemoryMapRenderMissionDefOverlay` loads that pointer and clears two words at
 * `+0x20000 + 19876/19880` through it. This function zeroes the same two words plus
 * six neighbours during init, so the two functions agree on the layout.
 *
 * ## THE ASSET SELECTION IS A MODULO-10 TABLE LOOKUP ON THE MODE GATE
 *
 *     lw  $3,5212($3)          ; 0x24145c, the same gate guiMemoryMapUpdatePlayerHudBundles
 *                              ; compares against 39
 *     div $0,$3,$17            ; $17 = 10
 *     mfhi $2
 *     sll $2,$2,0x3 / addu $2,$2,$18 / lw $2,0($2)
 *
 * `$18 = 0x1f7594`, entries of 8 bytes. A **signed** `div`, so `mfhi` of a negative
 * gate is negative and indexes backwards. The nonzero and zero arms then run different
 * asset paths, and the whole `div`/`mfhi`/`sll`/`addu` sequence is issued **twice** --
 * once for the test and once for the payload -- rather than kept.
 *
 * ## THE TAIL IS TWO SYMMETRIC RENDER-TARGET PAIRS
 *
 * `uiSelectRenderTarget(1)`/`uiPublishRenderTarget` then the same for 2, on both arms
 * of a `< 2` test on `0x242e20`. The arms differ only in what they pass as the second
 * argument -- a bound texture on one, null on the other -- and both converge on
 * `daddu $2,$19,$0`, the `return map`.
 */
void *guiMemoryMapInit_Metropolis(void *map, void *scopeArg)
{
    char *m = (char *)map;
    unsigned int *p = (unsigned int *)(m + 4);
    unsigned char scratch[8];
    void *arena = m + MM_ARENA;
    void *resources = m + MM_RESOURCES;
    int i, sel;

    for (i = 0; i < 1800; i++) {
        p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0;
        p += 4;
    }

    guiArenaPreInit_0x4c65c8(arena);
    guiMemoryMapCtor_Metropolis(m + MM_MAP_OBJECTS);
    debugScopeMarker(g_guiInitScopeLabel, scopeArg);

    g_guiMissionDefBlock = (unsigned char *)m;
    *(unsigned int *)m = ((unsigned int)(m + 0x24ee0) + 3) & ~3u;
    *(unsigned int *)(m + 0x20000 + 19864) = 0x24ee0;

    assetBindTexturePayload(resources,
                            *(unsigned int *)0x1f7708 + *(unsigned int *)0x1f5454,
                            *(int *)0x1f770c);

    guiInitLinearFreeListArena_Metropolis(arena, 16, m + 4, (void *)MM_ARENA_BYTES);

    *(int *)(m + 0x20000 + 19900) = 0;
    *(int *)(m + 0x20000 + 19868) = 0;
    *(int *)(m + 0x20000 + 19872) = 0;
    *(int *)(m + 0x20000 + 19876) = 0;
    *(int *)(m + 0x20000 + 19880) = 0;
    *(int *)(m + 0x20000 + 19892) = 0;
    *(int *)(m + 0x20000 + 19896) = 0;

    memFillLike(m + 0x24dc0, 0, 32);
    memFillLike(m + 0x24de0, 0, 256);
    dmaWaitIdle(0);

    /* Unaligned, dead, and the reason this file is matchable: NO. */
    *(unsigned long long *)scratch = *(unsigned long long *)g_guiInitUnalignedSrc;

    for (i = 1; i < 8; i++) {
        /* three `nop`s here; objdump elides them as `...` */
    }

    assetCommitBoundPayloads(1);
    guiFixupWidgetAnimResources_Metropolis(resources);
    guiMemoryMapBindHudResources_Metropolis(m + MM_MAP_OBJECTS, m, arena);

    sel = *(int *)(0x1f7594 + (g_guiMissionDefModeGate % 10) * 8);
    if (sel != 0) {
        void *tex = guiArenaScratchAt_0x4c6708(sel << 11);
        void *a;

        assetBindTexturePayload(tex,
            *(unsigned int *)(0x1f0b80 + (g_guiMissionDefModeGate % 10) * 8 + 27104)
                + *(unsigned int *)0x1f5454,
            *(int *)(0x1f7594 + (g_guiMissionDefModeGate % 10) * 8));
        a = uiSelectRenderTarget_0x4a0270(0);
        uiPublishRenderTarget_0x4a0558(a, guiArenaScratchAt_0x4c6708(0), 0);
    } else {
        uiPublishRenderTarget_0x4a0558(uiSelectRenderTarget_0x4a0270(0), 0, 0);
    }

    if (*(int *)0x242e20 < 2) {
        uiPublishRenderTarget_0x4a0558(uiSelectRenderTarget_0x4a0270(1), 0, 0);
        uiPublishRenderTarget_0x4a0558(uiSelectRenderTarget_0x4a0270(2), 0, 0);
    } else {
        void *tex = hudTextureBindGroup_0x45eca0(*(int *)0x1f8724 << 11);

        assetBindTexturePayload(tex,
            *(unsigned int *)0x1f8720 + *(unsigned int *)0x1f5454,
            *(int *)0x1f8724);
        uiPublishRenderTarget_0x4a0558(uiSelectRenderTarget_0x4a0270(1),
                                       hudTextureBindGroup_0x45eca0(0), 0);
        uiPublishRenderTarget_0x4a0558(uiSelectRenderTarget_0x4a0270(2),
                                       hudTextureBindGroup_0x45eca0(0), 0);
    }
    return map;
}
