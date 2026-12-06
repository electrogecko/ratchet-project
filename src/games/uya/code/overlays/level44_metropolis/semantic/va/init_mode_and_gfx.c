/* Networked-gameplay init, mode-7 overlay freeze, packed grid lookup, GS texture setup
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int vaModeRequestChange_Metropolis(int mode, int push, int argA, int argB,
                                          unsigned char *ackFlag);
extern int vaModePopStackedChange_Metropolis(int argA, int argB);
extern void *vaGetMaster_Metropolis(int uid);
extern void *vaGetEffectTex_Metropolis(unsigned long long key);
extern void renderSetScreenClearRgb_Metropolis(int r, int g, int b);
extern void memCopy_Metropolis(void *dst, const void *src, int bytes);
extern void gfxEmitWorldGifStatePacket_Metropolis(void);
extern void uiInitPreloadedImageMenuSource_Metropolis(void *source);
extern void netRegisterCreate_Metropolis(void *fn);   /* 0x1999a8 */
extern void netRegisterDelete_Metropolis(void *fn);   /* 0x1999b0 */
extern void networkRegisterPacketHandlers_Metropolis(void);
extern void mobyClearTrackedOverflowTable_Metropolis(void);
extern void guberObjectPoolsInitAll_Metropolis(void);
extern void vehicleChildSystemInit_Metropolis(void);
extern void family2ObjectInitPools_Metropolis(void);
extern void guberEventInitPool_Metropolis(void);
extern void guberMobyRootCreate_Metropolis(void);
extern void attachedMoby1080ListClear_Metropolis(void);
extern void effectChildListClear_Metropolis(void);
extern void attachedMoby10adListClear_Metropolis(void);
extern void attachedMoby10aeChildListClear_Metropolis(void);
extern void playerCreateRemoteForSession_Metropolis(void);
extern void playerDeleteRemoteForSession_Metropolis(void);

extern unsigned int vaBEGIN_MOBY_PTR_Metropolis;
extern unsigned int mobyDynamicEnd_Metropolis;
extern int renderDeferredCallbackCount_Metropolis;
extern void **guberMasterFreeListByFamily_Metropolis;
extern void **guberMasterActiveListByFamily_Metropolis;
extern void *g_palStagingCursor;    /* 0x249150 */
extern int g_palGsAddress;          /* 0x240470 */
extern int g_preloadedImagesInited; /* 0x248e40 */
extern unsigned char g_preloadedImageSources[]; /* 0x2b2e30 */

#define MOBY_SIZE      0x100
#define MOBY_MODE_BITS 0x34

#define MASTER_UID  0x00
#define MASTER_NEXT 0x04
#define MASTER_PREV 0x08

#define IMAGE_SOURCE_SIZE 0xB4

/* vaInitNetworkedGameplaySystems  37 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Fifteen subsystem initialisers in a fixed order, bracketed by two scalar writes.
 *
 * ## THE ORDER IS THE CONTENT
 *
 * Guber object pools come up before the event pool, and the moby root is created *after*
 * both -- so the root is the first object allocated out of an initialised pool. The four
 * attached-moby and effect list clears run last, after the root exists.
 *
 * `vaShutdownNetworkedGameplaySystems` is not the mirror of this: it calls the same two
 * `0x1999a8`/`0x1999b0` registration hooks with null, clears the packet handlers, and zeroes
 * eight slots -- but tears down none of the pools this creates.
 *
 * ## The two hooks take function pointers, not flags
 *
 * `netRegisterCreate(playerCreateRemoteForSession)` and
 * `netRegisterDelete(playerDeleteRemoteForSession)`. The shutdown path passes 0 to both, so
 * the same two entry points serve as register and unregister.
 */
void vaInitNetworkedGameplaySystems_Metropolis(void)
{
    *(unsigned char *)0x1A5A46 = 0;
    *(int *)0x2412E0 = 5;

    netRegisterCreate_Metropolis(playerCreateRemoteForSession_Metropolis);
    netRegisterDelete_Metropolis(playerDeleteRemoteForSession_Metropolis);
    networkRegisterPacketHandlers_Metropolis();
    mobyClearTrackedOverflowTable_Metropolis();
    guberObjectPoolsInitAll_Metropolis();
    vehicleChildSystemInit_Metropolis();
    family2ObjectInitPools_Metropolis();
    *(int *)0x245F90 = 0;
    guberEventInitPool_Metropolis();
    guberMobyRootCreate_Metropolis();
    attachedMoby1080ListClear_Metropolis();
    effectChildListClear_Metropolis();
    attachedMoby10adListClear_Metropolis();
    attachedMoby10aeChildListClear_Metropolis();
}

/* vaEnterMode7OverlayFreeze  39 instructions
 * contract : (void *payload, int arg) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Pushes mode 7, blacks the screen and sets bit `0x80` on every dynamic moby's mode bits.
 *
 * ## THE MOBY WALK IS SOFTWARE-PIPELINED
 *
 *     bits = moby[0].modeBits;
 *     for (;;) {
 *         moby->modeBits = bits | 0x80;
 *         if (end <= moby + 0x100) break;
 *         bits = *(ushort *)(moby + 0x134);   -- the NEXT moby's field
 *         moby += 0x100;
 *     }
 *
 * The load for iteration *n+1* is issued during iteration *n*, reading through `+0x134`
 * (`0x100 + 0x34`) rather than `+0x34`. Rewriting it as a straightforward load-modify-store
 * loop produces different code. `vaExitMode7OverlayFreeze` uses the identical shape with
 * `& 0xff7f`.
 *
 * ## The two functions are not symmetric in what they restore
 *
 * Enter blacks the screen with literal zeros; exit restores from three globals at
 * `0x259bdc`. Enter also zeroes `renderDeferredCallbackCount` and stores the payload, and
 * exit does neither -- so the payload pointer outlives the freeze.
 */
void vaEnterMode7OverlayFreeze_Metropolis(void *payload, int arg)
{
    unsigned int moby;
    unsigned int end;
    unsigned short bits;

    vaModeRequestChange_Metropolis(7, 1, 0, 0, 0);
    renderDeferredCallbackCount_Metropolis = 0;
    *(void **)0x243EE8 = payload;
    *(int *)0x243EEC = arg;
    renderSetScreenClearRgb_Metropolis(0, 0, 0);

    end = mobyDynamicEnd_Metropolis;
    if (vaBEGIN_MOBY_PTR_Metropolis >= end) {
        return;
    }
    bits = *(unsigned short *)(vaBEGIN_MOBY_PTR_Metropolis + MOBY_MODE_BITS);
    moby = vaBEGIN_MOBY_PTR_Metropolis;
    for (;;) {
        *(unsigned short *)(moby + MOBY_MODE_BITS) = bits | 0x80;
        if (end <= moby + MOBY_SIZE) {
            return;
        }
        bits = *(unsigned short *)(moby + MOBY_SIZE + MOBY_MODE_BITS);
        moby += MOBY_SIZE;
    }
}

/* vaExitMode7OverlayFreeze  29 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The mirror of the above -- see its note for the pipelined walk.
 */
void vaExitMode7OverlayFreeze_Metropolis(void)
{
    unsigned int moby;
    unsigned int end;
    unsigned short bits;

    vaModePopStackedChange_Metropolis(0, 0);
    renderSetScreenClearRgb_Metropolis(*(int *)0x259BDC, *(int *)0x259BE0,
                                       *(int *)0x259BE4);

    end = mobyDynamicEnd_Metropolis;
    if (vaBEGIN_MOBY_PTR_Metropolis >= end) {
        return;
    }
    bits = *(unsigned short *)(vaBEGIN_MOBY_PTR_Metropolis + MOBY_MODE_BITS);
    moby = vaBEGIN_MOBY_PTR_Metropolis;
    for (;;) {
        *(unsigned short *)(moby + MOBY_MODE_BITS) = bits & 0xFF7F;
        if (end <= moby + MOBY_SIZE) {
            return;
        }
        bits = *(unsigned short *)(moby + MOBY_SIZE + MOBY_MODE_BITS);
        moby += MOBY_SIZE;
    }
}

/* vaCollResolvePackedGridPayload  40 instructions
 * contract : (see below) -> int
 * confidence: high
 * matchable: NO -- hand-written assembly
 * risks    : none
 *
 * ## IT TAKES ARGUMENTS IN `$at`, WHICH ONLY HAND-WRITTEN ASSEMBLY CAN DO
 *
 * The three coordinates arrive in `$1` (`$at`), `$2` and `$3`, the payload base in `$24`
 * (`$t8`), and the **result is returned in `$1`** rather than `$2`. `$at` is the assembler
 * temporary; using it as a parameter and return register requires `.set noat`. No compiler
 * emits this.
 *
 * That is a new tell for the ledger, alongside trapping arithmetic and MMI use -- and this
 * function has trapping `sub`/`add`/`addi` throughout as well.
 *
 * ## Ghidra models it as returning void
 *
 * The same failure class as `weaponPickup1af3PlayerAnchorPassesProbe`: the export shows a
 * function whose every path falls out with no value, when the assembly plainly loads a word
 * into `$1` and returns it. Reading the export alone would make this look like dead code.
 *
 * ## A three-level nested sparse grid, all offsets relative to one base
 *
 * Each level is `{ushort origin; ushort extent; entry table[]}`. The coordinate is biased by
 * the origin, bounds-checked against the extent, and used to index the table; a zero entry
 * fails. Level 1 entries are **halfwords scaled by 4**, levels 2 and 3 are **words**, and
 * every resulting pointer is re-based against `$24`.
 *
 * So the payload is fully relocatable -- it can be loaded anywhere and needs no fixups.
 *
 * ## Failure returns 0 via `addi $1, $0, 0` in a delay slot
 *
 * A single shared exit at `0x441b08`, reached by six separate branches.
 */
int vaCollResolvePackedGridPayload_Metropolis(int x, int y, int z, unsigned short *payload)
{
    unsigned short *level2;
    unsigned short *level3;
    int index;

    index = z - payload[0];
    if (index < 0 || (int)(payload[1] - index) <= 0) {
        return 0;
    }
    if (payload[index + 2] == 0) {
        return 0;
    }
    level2 = payload + payload[index + 2] * 2;

    index = y - level2[0];
    if (index < 0 || (int)(level2[1] - index) <= 0) {
        return 0;
    }
    if (*(int *)(level2 + index * 2 + 2) == 0) {
        return 0;
    }
    level3 = (unsigned short *)(*(int *)(level2 + index * 2 + 2)
                                + (int)(unsigned char *)payload);

    index = x - level3[0];
    if (index < 0 || (int)(level3[1] - index) <= 0) {
        return 0;
    }
    return *(int *)(level3 + index * 2 + 2);
}

/* vaConstructEffectTex  23 instructions
 * contract : (unsigned long long base, long long a, long long logSize, long long b,
 *             long long t0) -> unsigned long long
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the fifth parameter arrives in `$t0`; the field it occupies is exact, its
 *            meaning is not established here
 *
 * Builds a 64-bit GS texture register by OR-ing six fields at fixed bit positions.
 *
 * ## THE MIPMAP FIELD IS `1 << max(logSize - 6, 0)`
 *
 * Clamped at zero, so sizes at or below 64 texels all get shift 0. That clamp is a branchless
 * `if ((int)x < 0) x = 0` on the *unsigned* value, so it is testing the sign of the
 * subtraction, not the size.
 *
 * ## Two constant bits are OR-ed in unconditionally
 *
 * `0x400000000` (bit 34) and `0x8000000000000000` (bit 63). The high bit makes the value
 * negative as a signed long long, which is why the function's return is unsigned.
 */
unsigned long long vaConstructEffectTex_Metropolis(unsigned long long base, long long a,
                                                   long long logSize, long long b,
                                                   long long t0)
{
    unsigned int shift = (unsigned int)((int)logSize - 6);

    if ((int)shift < 0) {
        shift = 0;
    }
    return base
           | ((unsigned long long)(1 << (shift & 0x1F)) << 0x0E)
           | ((unsigned long long)t0 << 0x14)
           | ((unsigned long long)logSize << 0x1A)
           | ((unsigned long long)b << 0x1E)
           | ((unsigned long long)a << 0x25)
           | 0x400000000ULL
           | 0x8000000000000000ULL;
}

/* vaSetupEffectTex  40 instructions
 * contract : (unsigned char *packet, unsigned long long key, int clampIndex,
 *             long long extra) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Fills four quadwords of a GIF packet: the texture register from `vaGetEffectTex`, a fixed
 * `0xff9000000260`, a zero, and a clamp register assembled from four ints.
 *
 * ## THE CLAMP FIELDS ARE FOUR SEPARATE 32-BIT LOADS PACKED INTO 2-BIT SLOTS
 *
 * `0x3a1060` + `clampIndex * 0x14`, read as four consecutive words and shifted to bits 0, 2,
 * 4 and 6. Each contributes two bits, so the table stores a whole word per two-bit field --
 * twenty bytes per entry to encode eight bits.
 *
 * ## `param_3` is scaled in place before it is used as an offset
 *
 * `param_3 = param_3 * 0x14` overwrites the parameter, and the write to `+0x78` happens
 * between the scale and its first use.
 */
void vaSetupEffectTex_Metropolis(unsigned char *packet, unsigned long long key,
                                 int clampIndex, long long extra)
{
    void *tex = vaGetEffectTex_Metropolis(key);
    int off = clampIndex * 0x14;

    *(void **)(packet + 0x78) = tex;
    *(unsigned long long *)(packet + 0x80) = 0xFF9000000260ULL;
    *(unsigned long long *)(packet + 0x70) = 0;
    *(long long *)(packet + 0x88) =
        (long long)*(int *)(off + 0x3A1060)
        | ((long long)*(int *)(off + 0x3A1064) << 2)
        | ((long long)*(int *)(off + 0x3A1068) << 4)
        | ((long long)*(int *)(off + 0x3A106C) << 6)
        | (extra << 0x20);
}

/* vaLoadPalToGs  46 instructions
 * contract : (int palData, long long kind) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Stages a palette upload packet and advances a GS address allocator.
 *
 * ## THE TWO PALETTE KINDS ADVANCE THE ALLOCATOR BY DIFFERENT AMOUNTS
 *
 * Kind `0x14` copies a 0x70-byte template from `0x3b8c60` and advances by `0x100`; anything
 * else copies from `0x3b8cd0` and advances by `0x400`. Both templates are the same size --
 * only the reservation differs, so kind 0x14 is a 16-entry palette and the other is 256.
 *
 * ## The returned address is the pre-advance value shifted right by 8
 *
 * `iVar3 = g_palGsAddress >> 8` is computed **before** either branch runs, so the return is
 * the block this call claimed, not where the next one will go. The same pre-advance value is
 * also written into the packet at `+0x24`, again shifted by 8 -- computed twice from the same
 * saved register.
 *
 * ## The staging cursor is bumped by 0x70 with no bound check
 *
 * `g_palStagingCursor += 0x70` after the writes. Nothing here limits how many packets can be
 * staged before the emit.
 */
int vaLoadPalToGs_Metropolis(int palData, long long kind)
{
    int base = g_palGsAddress;
    int block = g_palGsAddress >> 8;
    unsigned char *cursor;

    if (kind == 0x14) {
        memCopy_Metropolis(g_palStagingCursor, (const void *)0x3B8C60, 0x70);
        g_palGsAddress += 0x100;
    } else {
        memCopy_Metropolis(g_palStagingCursor, (const void *)0x3B8CD0, 0x70);
        g_palGsAddress += 0x400;
    }

    cursor = (unsigned char *)g_palStagingCursor;
    *(int *)(cursor + 100) = palData;
    *(short *)(cursor + 0x24) = (short)((unsigned int)base >> 8);
    g_palStagingCursor = cursor + 0x70;
    gfxEmitWorldGifStatePacket_Metropolis();
    return block;
}

/* vaDeleteMaster  46 instructions
 * contract : (unsigned char *object) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Unlinks a guber master from its family's active list and pushes it onto the free list.
 *
 * ## THE FAMILY EXTRACTION DIFFERS FROM `vaGetMaster`'S BY A FACTOR OF FOUR
 *
 * Here: `(uid >> 0x18) & 0xf` -- a family *number*. There: `(uid >> 0x16) & 0x3c` -- the same
 * value pre-scaled to a byte offset. Both index the same tables; one pays a shift, the other
 * a multiply. A useful cross-check that the uid layout is right.
 *
 * ## The return is the successor, captured BEFORE the unlink
 *
 * `pGVar3 = pGVar2->next` is read at the top, so a caller iterating the active list can
 * delete the current node and keep walking. Null when the object was not found.
 *
 * ## `prev` is nulled on both arms of the head test
 *
 * The `if (head == this)` branch sets `*head = this->next; this->prev = 0;` and the else
 * branch sets only `this->prev = 0`. The same store is emitted twice rather than hoisted
 * below the `if`.
 *
 * ## The freed node keeps its `prev` pointer into the free list but the uid is poisoned
 *
 * `uid = -1` before the push. So a stale uid lookup fails cleanly rather than finding a
 * recycled node -- which is exactly what `vaGetMaster`'s slot-verification check relies on.
 */
void *vaDeleteMaster_Metropolis(unsigned char *object)
{
    unsigned int family = (*(unsigned int *)object >> 0x18) & 0xF;
    unsigned char *master;
    unsigned char *successor = 0;
    void **freeList;
    void **activeList;
    void *head;

    master = (unsigned char *)vaGetMaster_Metropolis(*(unsigned int *)object);
    if (master == 0) {
        return 0;
    }

    freeList = &guberMasterFreeListByFamily_Metropolis[family];
    activeList = &guberMasterActiveListByFamily_Metropolis[family];
    successor = *(unsigned char **)(master + MASTER_NEXT);

    if (*(void **)(master + MASTER_PREV) != 0) {
        *(void **)(*(unsigned char **)(master + MASTER_PREV) + MASTER_NEXT) = successor;
    }
    if (*(void **)(master + MASTER_NEXT) != 0) {
        *(void **)(*(unsigned char **)(master + MASTER_NEXT) + MASTER_PREV) =
            *(void **)(master + MASTER_PREV);
    }
    head = *activeList;

    if (head == master) {
        *activeList = *(void **)(master + MASTER_NEXT);
        *(void **)(master + MASTER_PREV) = 0;
    } else {
        *(void **)(master + MASTER_PREV) = 0;
    }

    *(int *)(master + MASTER_UID) = -1;
    *(void **)(master + MASTER_NEXT) = *freeList;
    if (*freeList != 0) {
        *(void **)((unsigned char *)*freeList + MASTER_PREV) = master;
    }
    *freeList = master;

    return successor;
}

/* vaGetPreLoadedImageBufferSource  34 instructions
 * contract : (int playerIndex) -> void *
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## LAZY INIT OF FOUR ENTRIES BY A COUNTDOWN FROM 3
 *
 * `iVar1 = 3; do { iVar1--; init(source); source += 0xb4; } while (iVar1 != -1);` -- four
 * iterations, the same 3-to-0 countdown shape as the two four-element loops in
 * `weapon/pickup_visual_1af3.c`. The terminator is `!= -1`, not `> -1`, so an entry count
 * that is not exactly four would run away.
 *
 * ## The flag is set after the loop, and the return is unguarded
 *
 * Nothing bounds `playerIndex`, so a fifth caller reads past the four initialised entries.
 */
void *vaGetPreLoadedImageBufferSource_Metropolis(int playerIndex)
{
    unsigned char *source;
    int i;

    if (g_preloadedImagesInited == 0) {
        source = g_preloadedImageSources;
        i = 3;
        do {
            i--;
            uiInitPreloadedImageMenuSource_Metropolis(source);
            source += IMAGE_SOURCE_SIZE;
        } while (i != -1);
        g_preloadedImagesInited = 1;
    }
    return &g_preloadedImageSources[playerIndex * IMAGE_SOURCE_SIZE];
}
