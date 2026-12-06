/* GIF packet paging, texture/GS upload, screen overlay, rectangle widget
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void memCopy_Metropolis(void *dst, const void *src, int bytes);
extern void gfxEmitWorldGifStatePacket_Metropolis(void);
extern void gfxBuildDynamicModelPassPackets_Metropolis(void);
extern void fontInvalidateGsTextureCache_Metropolis(void);
extern void vaVU0_addGSRegister_Metropolis(unsigned int regId, unsigned long long value);
extern int uiEnsureFrameWidget54_Metropolis(int widgetId);
extern int vaWidgetSetPosition_Metropolis(int widgetId, float x, float y);
extern int vaWidgetSetColor_Metropolis(int widgetId, unsigned int color);
extern int vaWidgetSetScale_Metropolis(int widgetId, float sx, float sy);
extern int vaWidgetSetTexture_Metropolis(int widgetId, unsigned int texture);
extern void *uiInitEngineState_Metropolis(void);
extern void *uiGetEngineCurrentGroupHandle_Metropolis(void *engine);
extern void *uiFindWidgetByIdInGroup_Metropolis(void *group, int widgetId);

extern unsigned int *g_gifPacketCursor;   /* 0x249150 */
extern unsigned int *g_gifPageTagA;       /* 0x248074 */
extern unsigned int *g_gifPageTagB;       /* 0x248078 */
extern int g_gifPageFlag;                 /* 0x24807c */
extern int g_gifClearCount;               /* 0x248080 */
extern int g_gsAllocCursor;               /* 0x240470 */
extern int g_gsAllocBase;                 /* 0x240474 */
extern unsigned char vaEngine_Metropolis[];
extern int g_uiEngineInited;              /* 0x2493d4 */
extern void *g_rectWidgetTypeTag;         /* 0x245e80 */

/* vaSetupGifPaging  75 instructions
 * contract : (long long keepTextures) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Starts a new GIF page: reserves a tag slot, rewinds the GS allocator and optionally
 * invalidates two texture-residency tables.
 *
 * ## THE GS ALLOCATOR IS REWOUND TO A BASE, NOT ZEROED
 *
 * `g_gsAllocCursor = g_gsAllocBase` -- so GS memory below the base is permanently reserved
 * and everything above it is reclaimed every page. `vaLoadTexToGs` and `vaLoadPalToGs` both
 * bump that cursor and never check it against a limit, which only works because of this
 * rewind.
 *
 * ## THE TWO INVALIDATION LOOPS USE DIFFERENT CRITERIA
 *
 * The first walks `count = *(table + 0x44)` entries at `0x248384` and clears a halfword
 * **only when** `residency >= globalStamp >> 8`. The second walks `*(table + 0x24)` entries at
 * `0x248388` and clears **unconditionally**. So one table is aged and the other is flushed
 * wholesale, on the same call.
 *
 * ## `keepTextures != 0` skips both loops but not the font cache
 *
 * `fontInvalidateGsTextureCache()` runs on every path. So a "keep" page still drops font
 * glyphs.
 *
 * ## The zero-fill loop strides by 8 and writes doublewords
 *
 * `*puVar1 = 0; puVar1 += 2;` on an `undefined8 *` -- sixteen bytes apart, eight written. It
 * clears the first half of each of `g_gifClearCount` sixteen-byte records.
 */
void vaSetupGifPaging_Metropolis(long long keepTextures)
{
    unsigned long long *slot;
    unsigned char *table;
    int count;
    int i;

    g_gifPageTagA = g_gifPacketCursor;
    g_gifPacketCursor = g_gifPacketCursor + 0x10;
    g_gsAllocCursor = g_gsAllocBase;
    g_gifPageFlag = 0;

    if (g_gifClearCount > 0) {
        slot = (unsigned long long *)0x25A080;
        i = g_gifClearCount;
        do {
            *slot = 0;
            i--;
            slot += 2;
        } while (i != 0);
    }

    *(int *)0x2426B0 = 0;
    *(int *)0x2426B8 = 0;
    *(int *)0x2426C0 = 0;

    if (keepTextures == 0) {
        table = *(unsigned char **)0x248378;

        count = *(int *)(table + 0x44);
        for (i = 0; i < count; i++) {
            unsigned char *entry = (unsigned char *)(i * 8 + *(int *)0x248384);

            if ((int)(unsigned int)*(unsigned short *)(entry + 4)
                >= (*(int *)0x1FC5D4 >> 8)) {
                *(short *)(entry + 4) = 0;
            }
            count = *(int *)(table + 0x44);
        }

        count = *(int *)(table + 0x24);
        for (i = 0; i < count; i++) {
            *(short *)(i * 8 + *(int *)0x248388 + 4) = 0;
            count = *(int *)(table + 0x24);
        }
    }

    fontInvalidateGsTextureCache_Metropolis();
}

/* vaDoGifPaging  66 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Closes the page by back-patching three DMA tags.
 *
 * ## THREE `0x20000000` TAGS FORMING A JUMP-BACK LOOP
 *
 * Tag A (reserved by `vaSetupGifPaging`) is pointed at the current cursor; the model and
 * state packets are then built; a *new* tag is emitted pointing back at `tagA + 4`; and
 * finally tag B is pointed at the cursor after that. So the chain runs forward through the
 * dynamic content and then jumps back into the middle of the page's own header.
 *
 * `0x20000000` is a `next`-type DMA tag, so each of these is "continue at this address".
 *
 * ## Tag B is reserved *inside* this function, not in the setup
 *
 * `g_gifPageTagB = cursor; cursor += 4;` at the top. So the two tags are allocated in
 * different functions and back-patched in the same one.
 *
 * ## Every tag writes four words but only two carry data
 *
 * Words 2 and 3 are always zero. Twelve of the sixteen words written across the three tags
 * are constant.
 */
void vaDoGifPaging_Metropolis(void)
{
    g_gifPageTagB = g_gifPacketCursor;
    g_gifPacketCursor = g_gifPacketCursor + 4;

    g_gifPageTagA[0] = 0x20000000;
    g_gifPageTagA[1] = (unsigned int)g_gifPacketCursor;
    g_gifPageTagA[2] = 0;
    g_gifPageTagA[3] = 0;

    gfxBuildDynamicModelPassPackets_Metropolis();
    gfxEmitWorldGifStatePacket_Metropolis();

    g_gifPacketCursor[0] = 0x20000000;
    g_gifPacketCursor[1] = (unsigned int)(g_gifPageTagA + 4);
    g_gifPacketCursor[2] = 0;
    g_gifPacketCursor[3] = 0;
    g_gifPacketCursor = g_gifPacketCursor + 4;

    g_gifPageTagB[0] = 0x20000000;
    g_gifPageTagB[1] = (unsigned int)g_gifPacketCursor;
    g_gifPageTagB[2] = 0;
    g_gifPageTagB[3] = 0;
}

/* vaLoadTexToGs  77 instructions
 * contract : (unsigned int texData, unsigned int logW, unsigned int logH,
 *             long long format) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Stages a texture upload and reserves GS memory for it.
 *
 * ## THE RESERVATION IS HALVED FOR FORMAT 0x14
 *
 * `blocks = (1 << (logW + logH)) >> 4` normally, `>> 5` for format `0x14`. So 0x14 is a
 * 4-bit format -- and it is the same value `vaLoadPalToGs` special-cases, where it selects a
 * 16-entry palette. The two agree: 0x14 means four bits per texel.
 *
 * ## The mip field repeats `vaConstructEffectTex`'s clamp
 *
 * `1 << max(logW - 6, 0)`, written into a *byte* at `+0x26` here and into a 64-bit field at
 * bit 14 there. Same expression, two encodings, two functions.
 *
 * ## The GS address is returned pre-shifted and also stored pre-shifted
 *
 * `return cursor >> 8` and `*(short *)(packet + 0x24) = cursor >> 8`, both from the value
 * captured *before* the advance. Identical to `vaLoadPalToGs`, including recomputing the
 * shift twice.
 *
 * ## Three packet fields OR the block count with different tags
 *
 * `blocks | 0x50000000`, `blocks | 0x8000`, `blocks | 0x30000000` at `+0x6c`, `+0x50` and
 * `+0x60`. One value, three GIF/GS registers.
 */
int vaLoadTexToGs_Metropolis(unsigned int texData, unsigned int logW, unsigned int logH,
                             long long format)
{
    unsigned char *packet;
    unsigned int mip = logW - 6;
    int texels = 1 << ((logW + logH) & 0x1F);
    unsigned int blocks = (unsigned int)texels >> 4;
    int base;

    if ((int)mip < 0) {
        mip = 0;
    }
    if (format == 0x14) {
        blocks = (unsigned int)texels >> 5;
        memCopy_Metropolis(g_gifPacketCursor, (const void *)0x3B8B80, 0x70);
    } else {
        memCopy_Metropolis(g_gifPacketCursor, (const void *)0x3B8BF0, 0x70);
    }
    base = g_gsAllocCursor;
    packet = (unsigned char *)g_gifPacketCursor;
    g_gsAllocCursor = base + blocks * 0x10;

    packet[0x26] = (unsigned char)(1 << (mip & 0x1F));
    *(unsigned int *)(packet + 100) = texData;
    *(short *)(packet + 0x24) = (short)((unsigned int)base >> 8);
    *(unsigned int *)(packet + 0x6C) = blocks | 0x50000000;
    *(int *)(packet + 0x30) = 1 << (logW & 0x1F);
    *(int *)(packet + 0x34) = 1 << (logH & 0x1F);
    *(unsigned int *)(packet + 0x50) = blocks | 0x8000;
    *(unsigned int *)(packet + 0x60) = blocks | 0x30000000;

    g_gifPacketCursor = (unsigned int *)(packet + 0x70);
    gfxEmitWorldGifStatePacket_Metropolis();
    return base >> 8;
}

/* vaDrawScreenOverlay  67 instructions
 * contract : (unsigned long long r, long long g, long long b, long long a) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Draws a full-screen tinted quad by bracketing a static packet with two register writes.
 *
 * ## THE SAME REGISTER IS WRITTEN BEFORE AND AFTER WITH ONE BIT DIFFERENT
 *
 *     addGSRegister(0x4e, (stamp >> 13) | 0x131000000)   -- before
 *     ... static packet at 0x1a3980 ...
 *     addGSRegister(0x4e, (stamp >> 13) | 0x031000000)   -- after
 *
 * Bit 32 is set going in and clear coming out, so the overlay enables something for the
 * duration of one packet and restores it. The rest of the value is identical.
 *
 * ## The colour is assembled from four separate parameters, one byte each
 *
 * `r | g << 8 | b << 16 | a << 24` into register 1. Four 64-bit parameters carrying eight bits
 * each -- the caller's types are much wider than the data.
 *
 * ## The quad itself is a fixed packet address
 *
 * `0x1a3980`, referenced by a `0x30000014` tag. Nothing here builds geometry; the overlay is
 * pre-authored and only its tint varies.
 */
void vaDrawScreenOverlay_Metropolis(unsigned long long r, long long g, long long b,
                                    long long a)
{
    vaVU0_addGSRegister_Metropolis(
        0x4E, (unsigned long long)(*(int *)0x1FC5D8 >> 13) | 0x131000000ULL);
    vaVU0_addGSRegister_Metropolis(
        1, r | ((unsigned long long)g << 8) | ((unsigned long long)b << 16)
               | ((unsigned long long)a << 24));

    g_gifPacketCursor[0] = 0x30000014;
    g_gifPacketCursor[1] = 0x1A3980;
    g_gifPacketCursor[2] = 0;
    g_gifPacketCursor[3] = 0x50000014;
    g_gifPacketCursor = g_gifPacketCursor + 4;

    vaVU0_addGSRegister_Metropolis(
        0x4E, (unsigned long long)(*(int *)0x1FC5D8 >> 13) | 0x31000000ULL);
}

/* vaCreateWidgetRectangle  77 instructions
 * contract : (int widgetId, unsigned int color, unsigned int textureId,
 *             float x, float y, float sx, float sy) -> int
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT WRITES THROUGH A NULL POINTER WHEN THE WIDGET IS NOT FOUND
 *
 * The tail resolves the widget again, and on failure sets `$4 = 0` -- then stores:
 *
 *     4d6a6c:  daddu $4, $0, $0      -- $4 = NULL on the failure path
 *     ...
 *     4d6a9c:  jr    $31
 *     4d6aa0:  sh    $0, 74($4)      -- delay slot: stores to 0x4a
 *
 * The store is in the **branch delay slot of the return**, after the whole epilogue has run,
 * and it is outside the null check that precedes it. A widget id that does not resolve, or
 * resolves to the wrong type, writes a halfword to address `0x4a`.
 *
 * Ghidra renders it as a plain `*(undefined2 *)(pvVar2 + 0x4a) = 0` before the return, which
 * hides both the delay slot and the fact that the pointer was just zeroed.
 *
 * This is a genuine defect. Reproduce it as written.
 *
 * ## The type tag is a fifth distinct one
 *
 * `0x245e80`, alongside frame `0x245d88`, container `0x245e20`, text area `0x245ee0` and the
 * generic `0x245df0`.
 *
 * ## Four floats, dispatched as two pairs
 *
 * `$f12`..`$f15` saved to `$f20`..`$f23`, then `SetPosition($f12,$f13)` and
 * `SetScale($f14,$f15)` -- the same shape as `vaCreateWidgetText`.
 */
int vaCreateWidgetRectangle_Metropolis(int widgetId, unsigned int color,
                                       unsigned int textureId, float x, float y,
                                       float sx, float sy)
{
    void *engine;
    void *widget;
    int ensured;
    int posOk;
    int colorOk;
    int scaleOk;
    int texOk;

    ensured = uiEnsureFrameWidget54_Metropolis(widgetId);
    posOk = vaWidgetSetPosition_Metropolis(widgetId, x, y);
    colorOk = vaWidgetSetColor_Metropolis(widgetId, color);
    scaleOk = vaWidgetSetScale_Metropolis(widgetId, sx, sy);
    texOk = vaWidgetSetTexture_Metropolis(widgetId, textureId);

    engine = vaEngine_Metropolis;
    if (g_uiEngineInited == 0) {
        engine = uiInitEngineState_Metropolis();
    }
    widget = uiGetEngineCurrentGroupHandle_Metropolis(engine);
    widget = uiFindWidgetByIdInGroup_Metropolis(widget, widgetId);
    if (widget == 0
        || (*(int (**)(void *, void *))(*(unsigned char **)((unsigned char *)widget + 8)
                                        + 0x10))(widget, g_rectWidgetTypeTag) == 0) {
        widget = 0;
    }

    /* unguarded: writes to 0x4a when `widget` is null -- see the note */
    *(short *)((unsigned char *)widget + 0x4A) = 0;

    return (((ensured && posOk != 0) && colorOk != 0) && scaleOk != 0) && texOk != 0;
}
