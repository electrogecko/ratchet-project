/* The effect-texture register cache (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned int *g_gifPacketCursor;   /* 0x249150 */
extern int g_gsAllocCursor;               /* 0x240470 */
extern int g_frameTexResidentCount;       /* 0x24807c */
extern int g_texturePageBase;             /* 0x248084 */
extern int g_gsReserveTail;               /* 0x245d34 */
extern unsigned long long g_effectTexCache[]; /* 0x25a080, 16 bytes per entry */
extern unsigned long long g_frameBufferTex;   /* 0x2426b0 -- memoised */
extern unsigned long long g_halfBufferTex;    /* 0x2426b8 -- memoised */
extern int g_zBufferPage;                     /* 0x2426c0 */

/* vaGetEffectTex  350 instructions
 * contract : (long long id) -> unsigned long long
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the two memoised upload packets are reproduced field by field; the meaning of
 *            the individual GIF words is not established here
 *
 * Returns a ready-to-use GS texture register for an effect id, allocating and uploading on
 * first use.
 *
 * ## NEGATIVE IDS ARE FRAMEBUFFER ALIASES, AND THEY SPLIT THREE WAYS
 *
 * | id | behaviour |
 * |---|---|
 * | `-5` | register built from `0x1fc5d8`, format `0x27` |
 * | `-6` | from `0x1fc5d4`, format `0x24` |
 * | `-7` | from `0x1fc5d0`, format `0x24` |
 * | `-8` | **returns immediately**, format `0x25b2`, different constant tail |
 * | `-1`, `-2` | memoised full-size copy, allocates `0x20000` |
 * | `-3`, `-4` | memoised half-size copy, allocates `0x2000` |
 *
 * The `-1/-2` and `-3/-4` pairs are selected with `(id + 2) < 2` and `(id + 4) < 2` on
 * *unsigned* values -- a two-value range test written as an add and a compare, which is why
 * the two ids in each pair are indistinguishable to the callee.
 *
 * ## THE TWO MEMOISED PATHS DIFFER IN SIX CONSTANTS AND NOTHING ELSE
 *
 * Same twenty-word packet, same structure, same cache-then-return. The full-size path
 * allocates `0x20000` and uses `0x8001`/`0x20000000`/`0x2040000`/`0x1a3c00`; the half-size one
 * allocates `0x2000` and uses `0x8002`/`0x10000000`/`0x2010000`/`0x1a3ef0`. A sixth twin pair,
 * inline rather than as separate functions.
 *
 * ## THE ALLOCATOR IS ALIGNED UP TO 8 KB BEFORE THE RESERVATION
 *
 * `(cursor + 0x1fff) & ~0x1fff` -- and the *unaligned* value is what gets shifted by 13 into
 * the packet, while the aligned one is shifted by 8 into the returned register. Two different
 * derivations of one address, one of which is deliberately pre-alignment.
 *
 * ## THE POSITIVE PATH IS A LAZY CACHE WITH A MEMORY-PRESSURE ESCAPE
 *
 * `g_effectTexCache[id]` is returned if non-zero. On a miss the register is built, **stored
 * to the cache**, and only then is the upload-list entry written -- and that write is skipped
 * when `g_gsAllocCursor > 0x3ff000 - g_gsReserveTail`.
 *
 * So under GS memory pressure the texture is cached and returned as valid **without ever
 * being uploaded**. The early return happens after the cache store, so the stale register
 * persists for the rest of the frame.
 *
 * ## The upload list is also capped at 64, silently
 *
 * The same `if (count < 0x40)` guard as `vaGetFrameTex` (batch 100), and the same consequence:
 * past 64 entries the GS memory is still consumed and the register still returned.
 *
 * ## Palette and texture pages are addressed by two different byte fields, both scaled by 64
 *
 * `g_texturePageBase + entry[0x0a] * 0x40` and `+ entry[0x08] * 0x40`. Two halfwords from the
 * same cache entry, sixteen bytes apart.
 */
unsigned long long vaGetEffectTex_Metropolis(long long id)
{
    unsigned char *entry;
    unsigned int aligned;
    unsigned int raw;
    unsigned long long reg;
    int base = g_gsAllocCursor;
    int texAddr;
    int palAddr;
    unsigned int mip;
    int index = (int)id;

    if (id >= 0) {
        goto positive;
    }

    if (id == -8) {
        return (long long)(*(int *)0x1FC5D4 >> 8) | 0x25B20000ULL
               | ((unsigned long long)g_zBufferPage << 0x25)
               | 0x640000000ULL | 0x2000000000000000ULL;
    }
    if (id == -5) {
        return (long long)(*(int *)0x1FC5D8 >> 8) | 0x27020000ULL | 0x640000000ULL;
    }
    if (id == -7) {
        return (long long)(*(int *)0x1FC5D0 >> 8) | 0x24020000ULL | 0x640000000ULL;
    }
    if (id == -6) {
        return (long long)(*(int *)0x1FC5D4 >> 8) | 0x24020000ULL | 0x640000000ULL;
    }

    if ((unsigned int)(index + 2) < 2) {
        if (g_frameBufferTex != 0) {
            return g_frameBufferTex;
        }
        raw = g_gsAllocCursor + 0x1FFF;
        aligned = raw & 0xFFFFE000;
        g_gsAllocCursor = aligned + 0x20000;

        g_gifPacketCursor[0] = 0x10000003;
        g_gifPacketCursor[1] = 0;
        g_gifPacketCursor[2] = 0;
        reg = (long long)((int)aligned >> 8) | 0x620210000ULL;
        g_gifPacketCursor[3] = 0x50000003;
        g_gifPacketCursor[4] = 0x8001;
        g_gifPacketCursor[5] = 0x20000000;
        g_gifPacketCursor[6] = 0xEE;
        g_gifPacketCursor[7] = 0;
        *(unsigned long long *)(g_gifPacketCursor + 8) =
            (long long)((int)raw >> 0xD) | 0x2040000ULL;
        g_gifPacketCursor[10] = 0x4D;
        g_gifPacketCursor[11] = 0;
        *(unsigned long long *)(g_gifPacketCursor + 12) =
            (long long)(*(int *)0x1FC5D4 >> 8) | 0x664020000ULL;
        g_gifPacketCursor[14] = 7;
        g_gifPacketCursor[15] = 0;
        g_gifPacketCursor[16] = 0x3000002F;
        g_gifPacketCursor[17] = 0x1A3C00;
        g_gifPacketCursor[18] = 0;
        g_gifPacketCursor[19] = 0x5000002F;
        g_frameBufferTex = reg;
        g_gifPacketCursor = g_gifPacketCursor + 0x14;
        return reg;
    }

    if ((unsigned int)(index + 4) < 2) {
        if (g_halfBufferTex != 0) {
            return g_halfBufferTex;
        }
        raw = g_gsAllocCursor + 0x1FFF;
        aligned = raw & 0xFFFFE000;
        g_gsAllocCursor = aligned + 0x2000;

        g_gifPacketCursor[0] = 0x10000003;
        g_gifPacketCursor[1] = 0;
        g_gifPacketCursor[2] = 0;
        g_gifPacketCursor[3] = 0x50000003;
        reg = (long long)((int)aligned >> 8) | 0x598204000ULL;
        g_gifPacketCursor[4] = 0x8002;
        g_gifPacketCursor[5] = 0x10000000;
        g_gifPacketCursor[6] = 0xEE;
        g_gifPacketCursor[7] = 0;
        *(unsigned long long *)(g_gifPacketCursor + 8) =
            (long long)((int)raw >> 0xD) | 0x2010000ULL;
        g_gifPacketCursor[10] = 0x4D;
        g_gifPacketCursor[11] = 0;
        *(unsigned long long *)(g_gifPacketCursor + 12) =
            (long long)(*(int *)0x1FC5D4 >> 8) | 0x664020000ULL;
        g_gifPacketCursor[14] = 7;
        g_gifPacketCursor[15] = 0;
        g_gifPacketCursor[16] = 0x3000002F;
        g_gifPacketCursor[17] = 0x1A3EF0;
        g_gifPacketCursor[18] = 0;
        g_gifPacketCursor[19] = 0x5000002F;
        g_halfBufferTex = reg;
        g_gifPacketCursor = g_gifPacketCursor + 0x14;
        return reg;
    }

positive:
    entry = (unsigned char *)&g_effectTexCache[index * 2];
    if (*(unsigned long long *)entry != 0) {
        return *(unsigned long long *)entry;
    }

    {
        unsigned char logW = entry[0x0C];
        unsigned char logH = entry[0x0D];

        mip = (unsigned int)(logW - 6);
        palAddr = g_gsAllocCursor >> 8;
        if ((int)mip < 0) {
            mip = 0;
        }
        texAddr = g_gsAllocCursor + 0x400;
        g_gsAllocCursor = texAddr + (1 << ((logW + logH) & 0x1F));

        reg = (long long)(texAddr >> 8)
              | ((unsigned long long)(1 << (mip & 0x1F)) << 0x0E)
              | ((unsigned long long)*(short *)(entry + 0x0E) << 0x14)
              | ((unsigned long long)logW << 0x1A)
              | ((unsigned long long)logH << 0x1E)
              | ((unsigned long long)palAddr << 0x25)
              | 0x400000000ULL | 0x8000000000000000ULL;

        *(unsigned long long *)entry = reg;

        if (g_gsAllocCursor > 0x3FF000 - g_gsReserveTail) {
            return reg;
        }
        if (g_frameTexResidentCount < 0x40) {
            unsigned char *list =
                (unsigned char *)(0x259C80 + g_frameTexResidentCount * 16);

            *(short *)(list + 0x06) = (short)((unsigned int)base >> 8);
            *(int *)(list + 0x00) =
                g_texturePageBase + (unsigned int)*(unsigned short *)(entry + 0x0A) * 0x40;
            *(short *)(list + 0x04) = 0;
            *(int *)(list + 0x08) =
                g_texturePageBase + (unsigned int)*(unsigned short *)(entry + 0x08) * 0x40;
            *(short *)(list + 0x0E) = (short)((unsigned int)texAddr >> 8);
            list[0x0C] = logW;
            list[0x0D] = logH;
            g_frameTexResidentCount++;
        }
    }
    return *(unsigned long long *)entry;
}
