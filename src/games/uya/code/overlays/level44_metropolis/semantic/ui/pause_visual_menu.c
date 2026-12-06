/* Pause visual menu: the state-machine core and the input handler
 * (Task 17, semantic reconstruction -- not linked).
 *
 * ---------------------------------------------------------------------------
 * THE SYMBOL TABLE UNDER-REPORTS THIS FUNCTION BY 640 BYTES.
 *
 * `uiUpdatePlayerPauseVisualMenuCore` is the ONLY `ui`-prefixed entry in the
 * whole overlay with `range_count > 1`:
 *
 *     004a90a0  uiUpdatePlayerPauseVisualMenuCore  292  ranges=2
 *               004a90a0-004a9163, 004a93e4-004a9443
 *
 * The gap 0x4a9164..0x4a93e3 is where all six switch-case bodies live, and the
 * jump table at 0x39d590 points straight into it.  The function really spans
 * 0x4a90a0..0x4a9443 -- **932 bytes, not 292**.  `body_size` counts only the
 * two listed ranges, so the backlog byte total is short by 640 for this entry.
 *
 * **`fn.py` assumes contiguity and is therefore WRONG here**: asked for
 * 0x4a90a0 it prints 292 contiguous bytes, which runs past the end of range one
 * into case-1's body and never reaches the epilogue.  The listing used for this
 * reconstruction was cut from the objdump by address instead.
 *
 * All 45 multi-range entries overlay-wide were checked: only six are `ui`/`va`
 * prefixed and this is the only `ui` one, so no previously delivered function
 * in this cluster was affected.
 *
 * ---------------------------------------------------------------------------
 * SPLIT ADDRESSING, TIGHTEST SIGHTING YET: A READ AND ITS WRITE.
 *
 *     4a923c:  lui  $2,0x24
 *     4a9240:  lw   $2,5408($2)        ; READ  0x241520 via lui
 *     4a9244:  sltiu $2,$2,1
 *     4a9248:  jal  0x4aa590
 *     4a924c:  sw   $2,-27680($28)     ; WRITE 0x241520 via gp
 *
 * One variable, loaded one way and stored the other, three instructions apart.
 * `uiHandlePlayerPauseVisualInput` does the same with the handler table: the
 * entry at `0x243c24 + sel*12` is read once through `lui $2,0x24 /
 * addiu $2,$2,15396` and again through `addiu $2,$28,-17696` with a `+4`
 * displacement, which lands on the identical address.
 *
 * ---------------------------------------------------------------------------
 * `uiGetActiveGroupIndex` IS CALLED TWICE, BACK TO BACK.
 *
 *     4a90c0:  jal 0x4d5e90 / daddu $17,$0,$0
 *     4a90c8:  jal 0x4d5e90 / daddu $16,$2,$0
 *
 * Both results are used -- the first is kept in `$16`, the second feeds
 * `vaGetMissionDef`.  Two identical calls with no argument; not folded.
 *
 * The 0..3 mapping built from `$16` afterwards is DEAD in five of the six
 * cases: `$17` is overwritten with a table base in cases 1 and 3, and only
 * case 0 passes it on (twice, to `vaGetPreLoadedImageBufferSource`).
 * ---------------------------------------------------------------------------
 */
#include "uya_overlay_types.h"

extern int   uiGetActiveGroupIndex_Metropolis(void);                       /* 0x4d5e90 */
extern void *vaGetMissionDef_Metropolis(int group);                        /* 0x4dfbe8 */
extern int   uiPollPauseMenuReturnGate_Metropolis(void);                   /* 0x4ac148 */
extern int   uiGetPauseMenuReturnResult_Metropolis(void);                  /* 0x4ac068 */
extern void  uiArmPauseMenuReturnGate_Metropolis(int a, const char *b, const char *c,
                                                 const char *d, int e);    /* 0x4ac098 */
extern void  uiSetPauseMenuReturnPadMasks_Metropolis(int accept, int cancel); /* 0x4ac070 */
extern void  uiResetPauseMenuReturnGate_Metropolis(void);                  /* 0x4ac228 */
extern void  uiRefreshPauseVisualPreview_Metropolis(void);                 /* 0x4aa590 */
extern void  renderAdjustGsDisplayOffset_Metropolis(int dx, int dy, int apply); /* 0x4581a0 */
extern void  uiSetPlayerGroupRecordState5_Metropolis(int group, int value); /* 0x49b250 */
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int slot);         /* 0x4ac380 */
extern void *uiUpdatePreloadedImageMenu_Metropolis(void *src, int sel);    /* 0x4acbf8 */
extern int   uiGetPreloadedImageMenuSelection_Metropolis(void *src);       /* 0x4ac408 */
extern int   uiHasPendingPauseControlsReturn_Metropolis(void);             /* 0x4adb00 */
extern void  uiClearPendingPauseControlsReturn_Metropolis(void);           /* 0x4adb08 */
extern void *uiGetPauseControlsReturnHandle_Metropolis(void);              /* 0x4adb10 */
extern void  uiQueueHandleInActiveGroupSlot_Metropolis(void *handle);      /* 0x4d5f50 */
extern void  uiResetMenuHandleState_Metropolis(void *handle);              /* 0x4d4ab0 */
extern void  uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(int g, int v);
                                                                           /* 0x4dfd90 */
extern void  uiSetPlayerActiveFlag_Metropolis(int group, int value);       /* 0x49ac40 */
extern void *uiGetPlayerPauseOptionsMenuHandle_Metropolis(int group);      /* 0x4aa888 */
extern void  soundPlayGlobalDefinition_Metropolis(int a, int b, int c);    /* 0x4b7a18 */
extern const char *vaUiMsgStringFunc_Metropolis(int messageId);            /* 0x45b988 */
extern int   sprintfLike(char *dst, const char *format, ...);              /* 0x120048 */
extern int   uiUpdatePlayerPauseVisualMenu_Metropolis(void);               /* 0x4aa778 */
extern void  uiHandlePlayerPauseVisualInput_Metropolis(void *handle, int pad);
                                                                           /* 0x4a9cd8 */
extern void  uiPatchPlayerPauseVisualOptionLabels_Metropolis(void);        /* 0x4a9dc8 */
extern void  uiUpdatePauseVisualSliders_Metropolis(void);                  /* 0x4aa338 */

extern int  g_uiPauseVisualState_Metropolis;        /* 0x243c1c, gp-17700 */
extern int  g_uiPauseVisualSavedA_Metropolis;       /* 0x243bfc, gp-17732 */
extern int  g_uiPauseVisualSavedB_Metropolis;       /* 0x243bf8, gp-17736 */
extern int  g_uiPauseVisualHoldTicks_Metropolis;    /* 0x243c5c, gp-17636 */
extern int  g_uiPauseVisualRetries_Metropolis;      /* 0x243c60, gp-17632 */
extern int  g_uiPauseVisualSelection_Metropolis;    /* 0x243bf0, gp-17744 */
extern int  g_uiPauseVisualPreviewDirty_Metropolis; /* 0x241520 -- see the header */
extern unsigned char *g_cameraInputState_Metropolis;/* 0x2412e4 -- pointer */
extern unsigned char  g_uiPauseControlsSuppress_Metropolis; /* 0x242b2c */
extern char           g_uiPauseVisualScratch_Metropolis[];  /* 0x3b7958 */

/* 12-byte rows; +0 is a function pointer that doubles as the enable flag. */
extern unsigned char  g_uiPauseVisualHandlers_Metropolis[]; /* 0x243c24 */

/* --- additionally used by the two smaller updaters ---------------------- */
extern void vaWidgetGetSize_Metropolis(int id, float *w, float *h);        /* 0x4d4f60 */
extern void vaWidgetSetPosition_Metropolis(int id, float x, float y);      /* 0x4d4e78 */

extern unsigned char g_renderSettings_Metropolis[];  /* 0x1a5990; ints at +12 and +16 */
extern float g_uiPauseVisualTrackMin_Metropolis;     /* 0x243c0c, gp-17716 */
extern float g_uiPauseVisualTrackMax_Metropolis;     /* 0x243c10, gp-17712 */
extern float g_uiPauseVisualTrackPad_Metropolis;     /* 0x243c14, gp-17708 */

extern int g_uiPauseVisualRepeatInit_Metropolis;     /* 0x248db8, gp+3192 -- one-shot latch */
extern int g_uiPauseVisualRepeatCount_Metropolis[4]; /* 0x248da8, gp+3176 */
extern int g_uiPauseVisualRepeatReload_Metropolis;   /* 0x243ca8, gp-17560 */
extern int g_uiPauseVisualRepeatDelay_Metropolis;    /* 0x243cac, gp-17556 */
extern int g_uiPauseVisualPrevButtons_Metropolis[4]; /* 0x243cb0, gp-17552 */
extern int g_uiPauseVisualRepeatMask_Metropolis;     /* 0x243be8, gp-17752 */
#define VISUAL_HANDLER(i) \
    (*(void (**)(int))(g_uiPauseVisualHandlers_Metropolis + (i) * 12))

/* ==========================================================================
 * uiUpdatePlayerPauseVisualMenuCore_Metropolis  0x4a90a0
 * TRUE EXTENT 0x4a90a0..0x4a9443 = 932 bytes / 233 words
 * (the TSV reports 292 bytes across two ranges; see the header)
 * proposed: name retained == TSV_symbol 0x4a90a0
 * contract: (void *menuHandle) -> void
 * confidence: high
 * matchable: yes, but only against the full 932-byte extent
 * elisions: none
 *
 * Six-case jump table at 0x39d590, read out of the ELF:
 *
 *     case 0 -> 0x4a9388   case 2 -> 0x4a923c   case 4 -> 0x4a9318
 *     case 1 -> 0x4a9164   case 3 -> 0x4a925c   case 5 -> 0x4a9334
 *
 * Code order is 1, 2, 3, 4, 5, 0 -- **case 0's body is last**.  Third table in
 * this cluster whose case order differs from its code order.
 *
 * Every case falls into a shared tail at 0x4a93e4 that polls the pause-controls
 * return gate and, if a return is pending AND the suppress byte at 0x242b2c is
 * clear, queues the returning handle.
 */
void uiUpdatePlayerPauseVisualMenuCore_Metropolis(void *menuHandle)
{
    void *def, *src;
    int  group, slot, sel, r;
    const char *a, *b, *c;

    slot  = 0;
    group = uiGetActiveGroupIndex_Metropolis();
    def   = vaGetMissionDef_Metropolis(uiGetActiveGroupIndex_Metropolis());
    *(int *)(*(char **)((char *)def + 9524) + 460) = 2;

    /* Dead in five of six cases; live only in case 0. */
    if      (group == 1) slot = 1;
    else if (group <  2) { if (group == 0) slot = 0; }
    else if (group == 2) slot = 2;
    else if (group == 3) slot = 3;

    if ((unsigned int)g_uiPauseVisualState_Metropolis >= 6u)
        goto tail;

    switch (g_uiPauseVisualState_Metropolis) {

    case 1:
        if (uiPollPauseMenuReturnGate_Metropolis() != 0)
            goto tail;
        r = uiGetPauseMenuReturnResult_Metropolis();
        if (r == 2) { g_uiPauseVisualState_Metropolis = 0; goto tail; }
        if (r != 1) goto tail;
        g_uiPauseVisualHoldTicks_Metropolis = g_uiPauseVisualSavedA_Metropolis;
        g_uiPauseVisualRetries_Metropolis   = g_uiPauseVisualSavedB_Metropolis;
        a = vaUiMsgStringFunc_Metropolis(1297);
        b = vaUiMsgStringFunc_Metropolis(1298);
        c = vaUiMsgStringFunc_Metropolis(1299);
        sprintfLike(g_uiPauseVisualScratch_Metropolis,
                    (const char *)g_uiPauseVisualHandlers_Metropolis,
                    a, b, c, g_uiPauseVisualRetries_Metropolis);
        a = vaUiMsgStringFunc_Metropolis(2275);
        b = vaUiMsgStringFunc_Metropolis(2271);
        uiArmPauseMenuReturnGate_Metropolis(0, a, b,
                                            g_uiPauseVisualScratch_Metropolis, 0);
        uiSetPauseMenuReturnPadMasks_Metropolis(32, 16);
        g_uiPauseVisualState_Metropolis = 2;
        goto tail;

    case 2:
        /* Read through lui, written through gp; see the header. */
        g_uiPauseVisualPreviewDirty_Metropolis =
            (g_uiPauseVisualPreviewDirty_Metropolis == 0);
        uiRefreshPauseVisualPreview_Metropolis();
        g_uiPauseVisualState_Metropolis = 3;
        goto tail;

    case 3:
        a = vaUiMsgStringFunc_Metropolis(1297);
        b = vaUiMsgStringFunc_Metropolis(1298);
        c = vaUiMsgStringFunc_Metropolis(1299);
        sprintfLike(g_uiPauseVisualScratch_Metropolis,
                    (const char *)g_uiPauseVisualHandlers_Metropolis,
                    a, b, c, g_uiPauseVisualRetries_Metropolis);
        if (uiPollPauseMenuReturnGate_Metropolis() == 0) {
            r = uiGetPauseMenuReturnResult_Metropolis();
            if (r == 1) { g_uiPauseVisualState_Metropolis = 0; goto tail; }
            if (r != 2) goto tail;
            g_uiPauseVisualState_Metropolis = 4;
            goto tail;
        }
        g_uiPauseVisualHoldTicks_Metropolis =
            g_uiPauseVisualHoldTicks_Metropolis - 1;
        if (g_uiPauseVisualHoldTicks_Metropolis > 0)
            goto tail;
        g_uiPauseVisualRetries_Metropolis =
            g_uiPauseVisualRetries_Metropolis - 1;
        if (g_uiPauseVisualRetries_Metropolis <= 0) {
            uiResetPauseMenuReturnGate_Metropolis();
            g_uiPauseVisualState_Metropolis = 4;
        }
        g_uiPauseVisualHoldTicks_Metropolis = g_uiPauseVisualSavedA_Metropolis;
        goto tail;

    case 4:
        g_uiPauseVisualPreviewDirty_Metropolis =
            (g_uiPauseVisualPreviewDirty_Metropolis == 0);
        uiRefreshPauseVisualPreview_Metropolis();
        g_uiPauseVisualState_Metropolis = 0;
        goto tail;

    case 5:
        if (uiPollPauseMenuReturnGate_Metropolis() == 0) {
            g_uiPauseVisualState_Metropolis = 0;
            goto tail;
        }
        /* Two independent tri-state axes packed into one flag word. */
        {
            int flags = *(int *)(g_cameraInputState_Metropolis + 452);
            int dx = (flags & 0x8000) ? -1 : ((flags & 0x2000) != 0);
            int dy;
            flags = *(int *)(g_cameraInputState_Metropolis + 452);
            dy = (flags & 0x1000) ? -1 : ((flags & 0x4000) != 0);
            renderAdjustGsDisplayOffset_Metropolis(dx, dy, 1);
        }
        goto tail;

    case 0:                                     /* body is LAST in code order */
        uiSetPlayerGroupRecordState5_Metropolis(group, 10);
        sel = uiUpdatePlayerPauseVisualMenu_Metropolis();
        src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
        src = uiUpdatePreloadedImageMenu_Metropolis(src, sel);
        src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
        g_uiPauseVisualSelection_Metropolis =
            uiGetPreloadedImageMenuSelection_Metropolis(src);
        uiHandlePlayerPauseVisualInput_Metropolis(menuHandle, sel);
        uiPatchPlayerPauseVisualOptionLabels_Metropolis();
        uiUpdatePauseVisualSliders_Metropolis();
        goto tail;
    }

tail:
    if (uiHasPendingPauseControlsReturn_Metropolis() == 0)
        return;
    uiClearPendingPauseControlsReturn_Metropolis();
    uiResetMenuHandleState_Metropolis(menuHandle);
    if (g_uiPauseControlsSuppress_Metropolis != 0)
        return;
    uiQueueHandleInActiveGroupSlot_Metropolis(
        uiGetPauseControlsReturnHandle_Metropolis());
}

/* ==========================================================================
 * uiHandlePlayerPauseVisualInput_Metropolis  0x4a9cd8  240 bytes / 60 words
 * proposed: name retained == TSV_symbol 0x4a9cd8
 * contract: (void *menuHandle, int padMask) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 60 of 60 words)
 *
 * Three pad tests in priority order, and only the first can dispatch:
 *
 *     0xa040  accept/adjust -> the per-row handler, if the row has one
 *     0x0900  back          -> clear the group flag, drop the active flag,
 *                              play sound 4, reset the handle
 *     0x0010  options       -> play sound 4, queue the options menu handle
 *
 * The middle arm loads `$2 = pad & 0x10` into the delay slot of its own branch,
 * so the third test is already computed before the second is taken -- writing
 * the third test inside the else-branch reproduces it, hoisting it does not.
 *
 * The handler-table row is read TWICE through two different bases that resolve
 * to the same address (see the header): once as the null guard, once as the
 * pointer to call.
 */
void uiHandlePlayerPauseVisualInput_Metropolis(void *menuHandle, int padMask)
{
    int group;

    if ((padMask & 0xa040) != 0) {
        if (VISUAL_HANDLER(g_uiPauseVisualSelection_Metropolis) != 0)
            VISUAL_HANDLER(g_uiPauseVisualSelection_Metropolis)(padMask);
        return;
    }

    if ((padMask & 0x900) != 0) {
        group = uiGetActiveGroupIndex_Metropolis();
        uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(group, 0);
        group = uiGetActiveGroupIndex_Metropolis();
        uiSetPlayerActiveFlag_Metropolis(group, 0);
        soundPlayGlobalDefinition_Metropolis(4, 0, 0);
        uiResetMenuHandleState_Metropolis(menuHandle);
        return;
    }

    if ((padMask & 0x10) != 0) {                /* computed in a delay slot */
        soundPlayGlobalDefinition_Metropolis(4, 0, 0);
        group = uiGetActiveGroupIndex_Metropolis();
        uiQueueHandleInActiveGroupSlot_Metropolis(
            uiGetPlayerPauseOptionsMenuHandle_Metropolis(group));
        uiResetMenuHandleState_Metropolis(menuHandle);
    }
}

/* ==========================================================================
 * uiUpdatePauseVisualSliders_Metropolis  0x4aa338  248 bytes / 62 words
 * proposed: name retained == TSV_symbol 0x4aa338
 * contract: () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 62 of 62 words)
 *
 * Positions two slider knobs from two settings words.  Both are read with
 * `lwc1` followed by `cvt.s.w` -- the int-through-FPU idiom -- so the values at
 * `g_renderSettings + 12` and `+ 16` are INTEGERS, not floats, and the scale
 * factor is `1/1024` (0x3a800000) rather than anything derived.
 *
 * `vaWidgetGetSize` is called for its SECOND output only.  The first output
 * lands in the same stack slot that is then overwritten with the computed x --
 * `swc1 $f1,0($29)` at 0x4aa400 stores a value nothing ever reads, a dead store
 * in the delay slot of the first SetPosition.  The other slot (`8($29)`) is
 * overwritten the same way but IS read back for the second call.
 *
 * The track span is `(max - min - pad) - 0.008f` and the base is
 * `min + pad + 0.008f`, so the 0.008 inset is applied to both ends.
 */
void uiUpdatePauseVisualSliders_Metropolis(void)
{
    float sizeA, sizeAH, sizeB, sizeBH;
    float scaleA, scaleB, base, span;

    scaleB = (float)*(int *)(g_renderSettings_Metropolis + 16) * (1.0f / 1024.0f);
    scaleA = (float)*(int *)(g_renderSettings_Metropolis + 12) * (1.0f / 1024.0f);

    sizeA = sizeAH = sizeB = sizeBH = 0.0f;
    vaWidgetGetSize_Metropolis(0x1e0009, &sizeA, &sizeAH);
    vaWidgetGetSize_Metropolis(0x1e000c, &sizeB, &sizeBH);

    base = g_uiPauseVisualTrackMin_Metropolis + g_uiPauseVisualTrackPad_Metropolis;
    span = g_uiPauseVisualTrackMax_Metropolis - base;
    base = base + 0.008f;
    span = span - 0.008f;

    sizeB = base + span * scaleB;               /* read back below */
    sizeA = base + span * scaleA;               /* DEAD STORE, delay slot */

    vaWidgetSetPosition_Metropolis(0x1e0009, base + span * scaleA, sizeAH);
    vaWidgetSetPosition_Metropolis(0x1e000c, sizeB, sizeBH);
}

/* ==========================================================================
 * uiUpdatePlayerPauseVisualMenu_Metropolis  0x4aa778  272 bytes / 68 words
 * proposed: name retained == TSV_symbol 0x4aa778
 * contract: () -> int   (the pad word the caller feeds to the input handler)
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 68 of 68 words)
 *
 * A per-group button auto-repeat.  On the very first call a one-shot latch at
 * gp+3192 is set and the four repeat counters are seeded with
 * `g_uiPauseVisualRepeatDelay` -- via a 16-byte `ldl`/`ldr` + `sdl`/`sdr` copy
 * from four stack words.  **That unaligned-copy quartet is GCC expanding a
 * struct assignment whose alignment it cannot prove, not a hand-written tell**
 * (the standing `ldl`/`ldr` non-tell finding).
 *
 * Per call: if the current button word matches the one recorded for this group,
 * decrement the counter; at zero OR at exactly 255 the counter reloads and the
 * return value becomes `held & g_uiPauseVisualRepeatMask` instead of the raw
 * `+452` word.  The 255 test is a `bnel` against a freshly built constant, so
 * a counter that lands on 255 fires a repeat as if it had hit zero -- reachable
 * only if the reload value is above 255.
 *
 * `def->[9524]` is re-loaded THREE times across the arms rather than cached.
 */
int uiUpdatePlayerPauseVisualMenu_Metropolis(void)
{
    void *def;
    char *rec;
    int   group, held, cur;

    if (g_uiPauseVisualRepeatInit_Metropolis == 0) {
        int seed[4];
        g_uiPauseVisualRepeatInit_Metropolis = 1;
        seed[0] = g_uiPauseVisualRepeatDelay_Metropolis;
        seed[1] = g_uiPauseVisualRepeatDelay_Metropolis;
        seed[2] = g_uiPauseVisualRepeatDelay_Metropolis;
        seed[3] = g_uiPauseVisualRepeatDelay_Metropolis;
        /* ldl/ldr + sdl/sdr: a 16-byte unaligned copy, compiler output. */
        *(int *)&g_uiPauseVisualRepeatCount_Metropolis[0] = seed[0];
        *(int *)&g_uiPauseVisualRepeatCount_Metropolis[1] = seed[1];
        *(int *)&g_uiPauseVisualRepeatCount_Metropolis[2] = seed[2];
        *(int *)&g_uiPauseVisualRepeatCount_Metropolis[3] = seed[3];
    }

    group = uiGetActiveGroupIndex_Metropolis();
    def   = vaGetMissionDef_Metropolis(group);
    rec   = *(char **)((char *)def + 9524);

    cur  = *(int *)(rec + 448);
    held = *(int *)(rec + 452);                 /* delay slot */

    if (cur != 0 && cur == g_uiPauseVisualPrevButtons_Metropolis[group]) {
        int n = g_uiPauseVisualRepeatCount_Metropolis[group] - 1;
        g_uiPauseVisualRepeatCount_Metropolis[group] = n;
        if (n == 0 || n == 255) {               /* see the header on 255 */
            g_uiPauseVisualRepeatCount_Metropolis[group] =
                g_uiPauseVisualRepeatReload_Metropolis;
            rec  = *(char **)((char *)def + 9524);
            held = *(int *)(rec + 448) & g_uiPauseVisualRepeatMask_Metropolis;
        }
    } else {
        g_uiPauseVisualRepeatCount_Metropolis[group] =
            g_uiPauseVisualRepeatDelay_Metropolis;
    }

    rec = *(char **)((char *)def + 9524);
    g_uiPauseVisualPrevButtons_Metropolis[group] = *(int *)(rec + 448);
    return held;
}

/* --- the widget-spec walker and its vocabulary ------------------------- */
extern int   vaCreateWidgetFrameContainer_Metropolis(int id);              /* 0x4d6c88 */
extern void  vaFrameContainerSetLocalFlag_Metropolis(int id, int a, int b);/* 0x4d6590 */
extern void  vaWidgetSetScale_Metropolis(int id, float w, float h);        /* 0x4d5d40 */
extern void  vaCreateWidget3d2d_Metropolis(int id, int textId, int arg,
                                           float x, float y, float w,
                                           float h, float k);              /* 0x4d6728 */
extern void  vaCreateWidgetRectangle_Metropolis(int id, int arg, int textId,
                                                float x, float y,
                                                float w, float h);         /* 0x4d6970 */
extern void  vaCreateWidget3c_Metropolis(int id, int arg,
                                         float x, float y, float w, float h,
                                         float s0, float s1);              /* 0x4d6aa8 */
extern void  vaCreateWidgetDropShadowText_Metropolis(int id, const char *text,
                                                     int arg, float x, float y,
                                                     float w, float h,
                                                     float sx, float sy);   /* 0x4d68f0 */
extern void  vaCreateWidgetTextArea_Metropolis(int id, const char *text,
                                               int arg, float x, float y,
                                               float w, float h, float k);  /* 0x4d6b90 */
extern void  vaWidgetSetTextScale_Metropolis(int id, float s);              /* 0x4d5220 */
extern void  vaWidgetSetDropShadowOffset_Metropolis(int id, float x, float y);/* 0x4d5130 */
extern void  vaWidgetSetFrameContainerFlags_Metropolis(int id, int a, int b);/* 0x4d54a8 */
extern void  vaTextAreaWidgetSetJustifyFlags_Metropolis(int id, int a, int b);/* 0x4d6670 */
extern void  vaWidgetSetAlignmentFlags_Metropolis(int id, int h, int v);     /* 0x4d5598 */
extern void  vaAddFrameToContainer_Metropolis(int container, int frame);     /* 0x4d60d8 */

/* Same 48-byte record as the controls-menu copy; see that file's copy of this
 * walker for the field-by-field derivation.
 */
typedef struct {
    int   id;           /* +0   widget id; also the list terminator (0 ends it) */
    int   containerId;  /* +4   if nonzero, the widget is added to this container */
    int   kind;         /* +8   0..5, the switch selector; >=6 creates nothing */
    int   arg;          /* +12  passed straight through to the create call */
    float x;            /* +16 */
    float y;            /* +20 */
    float w;            /* +24 */
    float h;            /* +28 */
    int   alignFlags;   /* +32  bits 0,1 horizontal; bits 3,4 vertical */
    int   textId;       /* +36  message id, or a char* when flags&4 is clear */
    float textScale;    /* +40 */
    int   flags;        /* +44  bit0 container init, bit1 frame flag,
                         *      bit2 "textId is a message id", bit3 justify */
} UiWidgetSpec_Metropolis;

/* ==========================================================================
 * uiBuildWidgetSpecListAlt_Metropolis  0x4a9498  736 bytes / 184 words
 * proposed: name retained == TSV_symbol 0x4a9498
 * contract: (UiWidgetSpec_Metropolis *list) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 184 of 184 words)
 *
 * ---------------------------------------------------------------------------
 * A BYTE-IDENTICAL TWIN OF uiBuildWidgetSpecListControls (0x4ae320).
 *
 * Not "similar" -- mechanically diffed, ignoring addresses and branch targets:
 *
 *     183 identical / A=184 B=184 instructions
 *     the ONLY difference:
 *         A 4a94ec  addiu $2,$2,-10832     ; jump table 0x39d5b0
 *         B 4ae374  addiu $2,$2,-10736     ; jump table 0x39d610
 *
 * Both tables have six entries, both in case order == code order, and the six
 * targets sit at the SAME offsets from their function's entry point
 * (+0x68, +0xb4, +0xe0, +0x108, +0x134, +0x184).  So this is one source
 * function emitted twice, once per menu -- a `static` helper duplicated across
 * two translation units, not a shared routine reached from two callers.
 *
 * **Do not factor these two into one.**  That is the same standing rule this
 * cluster has hit at the level of a shared return tail and a shared
 * group-to-slot map; here it applies to an entire 736-byte function.  Byte
 * matching requires both copies to exist, each with its own switch table.
 *
 * Everything else about this function -- the alignment variables that live
 * outside the loop and carry between specs, the `sltiu $2,$3,6` guard that
 * lets `kind >= 6` run the whole tail with no widget created, the two
 * `beqzl` text selectors, the doubled `lw $6,12($16)` in case 5 -- is
 * documented on the controls-menu copy and holds identically here.  The
 * duplicate prose is deliberate: whoever matches this function will be looking
 * at this file, not that one.
 * ---------------------------------------------------------------------------
 */
void uiBuildWidgetSpecListAlt_Metropolis(UiWidgetSpec_Metropolis *list)
{
    UiWidgetSpec_Metropolis *spec;
    const char *text;
    int i;
    int hAlign = 3;   /* NOT reset per iteration -- seeded above the back-edge */
    int vAlign = 3;

    for (i = 0; list[i].id != 0; i++) {
        spec = &list[i];

        switch (spec->kind) {
        case 0:
            vaCreateWidgetFrameContainer_Metropolis(spec->id);
            if (spec->flags & 1) {
                vaFrameContainerSetLocalFlag_Metropolis(spec->id, 1, 1);
                vaWidgetSetPosition_Metropolis(spec->id, spec->x, spec->y);
                vaWidgetSetScale_Metropolis(spec->id, spec->w, spec->h);
            }
            break;

        case 1:
            vaCreateWidget3d2d_Metropolis(spec->id, spec->textId, spec->arg,
                                          spec->x, spec->y, spec->w, spec->h,
                                          0.0f);
            break;

        case 2:
            vaCreateWidgetRectangle_Metropolis(spec->id, spec->arg, spec->textId,
                                               spec->x, spec->y,
                                               spec->w, spec->h);
            break;

        case 3:
            vaCreateWidget3c_Metropolis(spec->id, spec->arg,
                                        spec->x, spec->y, spec->w, spec->h,
                                        spec->textScale, spec->textScale);
            break;

        case 4:
            text = (spec->flags & 4)
                 ? vaUiMsgStringFunc_Metropolis(spec->textId)
                 : (const char *)spec->textId;
            vaCreateWidgetDropShadowText_Metropolis(spec->id, text, spec->arg,
                                                    spec->x, spec->y,
                                                    spec->w, spec->h,
                                                    0.005f, 0.005f);
            break;

        case 5:
            text = (spec->flags & 4)
                 ? vaUiMsgStringFunc_Metropolis(spec->textId)
                 : (const char *)spec->textId;
            vaCreateWidgetTextArea_Metropolis(spec->id, text, spec->arg,
                                              spec->x, spec->y,
                                              spec->w, spec->h, 1.0f);
            vaWidgetSetTextScale_Metropolis(spec->id, spec->textScale);
            vaWidgetSetDropShadowOffset_Metropolis(spec->id,
                                                   spec->textScale * 0.005f,
                                                   spec->textScale * 0.005f);
            vaWidgetSetFrameContainerFlags_Metropolis(spec->id, 64, 1);
            if (spec->flags & 8)
                vaTextAreaWidgetSetJustifyFlags_Metropolis(spec->id, 1, 1);
            break;
        }

        /* Reached for every spec, including kind >= 6. */
        if (spec->alignFlags != 0) {
            if      (spec->alignFlags & 0x01) hAlign = 1;
            else if (spec->alignFlags & 0x02) hAlign = 2;
            if      (spec->alignFlags & 0x08) vAlign = 1;
            else if (spec->alignFlags & 0x10) vAlign = 2;
            vaWidgetSetAlignmentFlags_Metropolis(spec->id, hAlign, vAlign);
        }

        if (spec->flags & 2)
            vaWidgetSetFrameContainerFlags_Metropolis(spec->id, 1, 0);

        if (spec->containerId != 0)
            vaAddFrameToContainer_Metropolis(spec->containerId, spec->id);
    }
}

/* --- the preloaded-image menu vocabulary ------------------------------- */
extern int   uiGetPlayerPauseMenuScratch_Metropolis(void);                  /* 0x4a80a0 */
extern void  uiConfigurePreloadedImageMenuSource_Metropolis(void *src,
                                                            void *desc);    /* 0x4ac490 */
extern void  uiSetPreloadedImageMenuHighlightLayout_Metropolis(void *src, int k,
                                float a, float b, float c, float d, float e);/* 0x4ad258 */
extern void  uiSetPreloadedImageMenuScrollTickLayout_Metropolis(void *src, int k,
                                float a, float b, float c);                 /* 0x4acbe0 */
extern void  uiSetPreloadedImageMenuRootLayout_Metropolis(void *src,
                                float a, float b, float c, float d);        /* 0x4ad278 */
extern void  uiAlignPreloadedImageMenuColumns_Metropolis(void *src, int col,
                                                         int a, int b);     /* 0x4aca10 */
extern void  uiSetPreloadedImageMenuColumnVisible_Metropolis(void *src,
                                                             int col, int on);/* 0x4acaa0 */
extern void  uiFitPreloadedImageMenuColumns_Metropolis(int rows, int cols,
                                float *outScale, float *outSize, float span);/* 0x4ad798 */
extern void  uiSetPreloadedImageMenuCellScale_Metropolis(void *src, int col,
                                int row, float sx, float sy);               /* 0x4ad5f8 */
extern void  vaFontSet_Metropolis(int font);                                /* 0x4534e8 */
extern void *memsetLike(void *dst, int c, int n);      /* 0x11d534, unnamed in the TSV */

extern int *g_activeCameraCount;   /* pointer at 0x2412a0 -- cluster-owned name */

/* Six consecutive floats at 0x243c00.  Three of them already carry names in
 * this file from `uiUpdatePauseVisualSliders`; the panel corners and the
 * scroll-tick abscissa did not, and are named here.  Note the slider code and
 * this function read the same three words for different purposes -- the names
 * describe the slider use, not a second meaning.
 */
extern float g_uiPauseVisualPanelX_Metropolis;       /* 0x243c00, gp-17728 */
extern float g_uiPauseVisualScrollTickX_Metropolis;  /* 0x243c04, gp-17724 */
extern float g_uiPauseVisualPanelY_Metropolis;       /* 0x243c08, gp-17720 */
extern int   g_uiPauseVisualRowCount_Metropolis;     /* 0x243bec, gp-17748 */

/* The 84-byte descriptor handed to `uiConfigurePreloadedImageMenuSource`.
 * Identical layout to the controls-menu copy; see `pause_controls_menu.c`.
 */
typedef struct {
    int   flags;      /* +0   512 */
    int   scratch;    /* +4   the uiGetPlayerPauseMenuScratch return */
    int   c;          /* +8   20 */
    int   d;          /* +12  the raw row count, unclamped */
    int   rows;       /* +16  min(rowCount, 8) */
    int   cols;       /* +20  2 */
    float scale;      /* +24 */
    float x0, y0;     /* +28 +32 */
    float x1, y1;     /* +36 +40 */
    float sx, sy;     /* +44 +48 */
    float w,  h;      /* +52 +56 */
    int   pad[6];     /* +60..+80, all zeroed */
} UiPreloadedImageMenuDesc_Metropolis;

/* ==========================================================================
 * uiEnterPlayerPauseVisualMenu_Metropolis  0x4a9778  1360 bytes / 340 words
 * proposed: name retained == TSV_symbol 0x4a9778
 * contract: (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 340 of 340 words)
 *
 * ---------------------------------------------------------------------------
 * THE SAME JOB AS uiRenderPauseControlsBindingRows, SPELLED DIFFERENTLY.
 *
 * Both build a two-page preloaded-image menu from the same 84-byte descriptor
 * and end by scaling every cell.  Three places where they diverge, and none of
 * them is cosmetic:
 *
 *  1. THE CELL SCALING IS A NESTED LOOP HERE, ten straight-line calls there.
 *     0x4a9c00..0x4a9c50 has two backward branches; 0x4af240..0x4af360 has
 *     none.  Same set of (column, row) pairs, two different constructions.
 *     The standing test decided it: a backward branch exists or it does not.
 *
 *  2. THE CLAMP USES A BRANCH-LIKELY.
 *
 *         4a9ae4:  bc1tl 0x4a9aec
 *         4a9ae8:  swc1  $f20,112($29)   ; runs ONLY when taken
 *
 *     `bc1tl`, and its target is its own fall-through -- a conditional
 *     execute.  The controls menu writes the identical clamp with an ordinary
 *     `bc1f` plus an unconditional store riding the delay slot.  One idiom is
 *     not the other, and only one of them has a side effect on the taken path.
 *
 *  3. There is NO text-width loop here.  `vaFontSet(1)` is followed straight
 *     by the column fit; the controls menu measures three strings in between.
 *
 * What they SHARE, exactly: the two-constant difference between page 1 and
 * page 2 of the highlight layout -- argument 3 goes from the view-dependent
 * value to a literal 0.5f, and argument 5 from 0.045f to 0.09f.  The same two
 * constants, in the same two argument slots, in both menus.
 * ---------------------------------------------------------------------------
 * SPLIT ADDRESSING, SIXTH SIGHTING -- AND THE TIGHTEST YET.
 *
 * `g_activeCameraCount` is reached three times in the first forty
 * instructions, two ways:
 *
 *     4a97e0:  lw $2,-28320($28)          ; $gp-relative
 *     4a97f4:  lw $2,-28320($28)          ; $gp-relative
 *     4a9814:  lui $2,0x24 / lw $2,4768($2)  ; absolute
 *
 * Same symbol, same function, on alternative paths through one `if`.  Reading
 * the absolute form as a different object would split one global in two.
 * ---------------------------------------------------------------------------
 * THE $2 TRAP AGAIN, IDENTICALLY.
 *
 *     4a98dc:  addiu $2,$0,512
 *     4a98e0:  sw    $2,0($29)     ; desc.flags = 512
 *     4a98ec:  jal   0x4a80a0      ; $2 is now the RETURN VALUE
 *     4a9940:  sw    $2,4($29)     ; desc.scratch, NOT 512
 *
 * The controls menu does the same thing at 0x4ae9fc/0x4aea7c.  Two independent
 * sightings of the same shape; the reading is not a one-off guess.
 * ---------------------------------------------------------------------------
 *
 * `desc.rows` is `movn`-clamped: `$6` starts at 8 and `movn $6,$5,$3` with
 * `$3 = (count < 9)` overwrites it with the count when the count is small.
 * `movn` writes on NONZERO, so this is `min(count, 8)` -- and `desc.d` keeps
 * the unclamped value in the adjacent slot.
 *
 * The viewport registers carry the same three values as the controls menu but
 * in DIFFERENT registers: here `$f21` is the view abscissa and `$f23` is the
 * one zeroed, which is the reverse of 0x4ae8a0.  Do not carry a register-name
 * mapping between the two functions.
 *
 * `uiPatchPlayerPauseVisualOptionLabels` is called twice -- once before the
 * camera-count test and once at the end of the two-view block -- and the two
 * column-visibility calls sit after the join, so they run on both paths.
 */
void uiEnterPlayerPauseVisualMenu_Metropolis(void)
{
    UiPreloadedImageMenuDesc_Metropolis desc;
    float fit[2];
    float rowScale;
    float viewX, viewSpan, viewY, scaleY;
    void *src;
    int   group, slot, count, i, j;

    slot  = 0;
    group = uiGetActiveGroupIndex_Metropolis();

    viewX    = 0.5f;
    viewSpan = 10.4390f;   /* 0x412706ab */
    viewY    = 0.5f;

    if      (group == 1) slot = 1;
    else if (group <  2) { /* slot stays 0 */ }
    else if (group == 2) slot = 2;
    else if (group == 3) slot = 3;

    count = *g_activeCameraCount;
    if (count >= 3) {
        viewY    = 0.0f;
        viewSpan = 10.0f;
        if      (group == 1) viewX = 1.5f;
        else if (group == 0) viewX = 0.5f;
        else if (group == 2) viewX = 0.5f;
        else if (group == 3) viewX = 1.5f;
    } else if (count >= 2) {
        viewY    = 0.0f;
        viewSpan = 10.0f;
        if      (group == 0) viewX = 0.5f;
        else if (group == 1) viewX = 1.0f;
    }

    g_uiPauseVisualRowCount_Metropolis = 4;
    g_uiPauseVisualPanelY_Metropolis   = 0.1394f;   /* 0x3e0ed784 */
    g_uiPauseVisualPanelX_Metropolis   = 0.2908f;   /* 0x3e94de5d */

    desc.flags   = 512;
    desc.scratch = uiGetPlayerPauseMenuScratch_Metropolis();   /* NOT 512 */
    desc.c       = 20;
    desc.d       = g_uiPauseVisualRowCount_Metropolis;
    desc.rows    = (g_uiPauseVisualRowCount_Metropolis < 9)
                 ?  g_uiPauseVisualRowCount_Metropolis : 8;    /* movn: min(v,8) */
    desc.cols    = 2;
    desc.scale   = 1.0f;
    desc.x0      = g_uiPauseVisualPanelX_Metropolis;
    desc.y0      = g_uiPauseVisualPanelY_Metropolis;
    desc.x1      = g_uiPauseVisualTrackMin_Metropolis;
    desc.y1      = g_uiPauseVisualTrackMax_Metropolis;
    desc.sx      = 1.0f;
    desc.sy      = 1.0f;
    desc.w       = g_uiPauseVisualTrackPad_Metropolis;
    desc.h       = (g_uiPauseVisualTrackMax_Metropolis
                    - g_uiPauseVisualTrackMin_Metropolis)
                   - g_uiPauseVisualTrackPad_Metropolis;
    desc.pad[0] = 0; desc.pad[1] = 0; desc.pad[2] = 0;
    desc.pad[3] = 0; desc.pad[4] = 0; desc.pad[5] = 0;

    /* ---- page 1 ---------------------------------------------------- */
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiConfigurePreloadedImageMenuSource_Metropolis(src, &desc);

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuHighlightLayout_Metropolis(src, 0,
        viewX,      /* page 2 uses a literal 0.5f here */
        0.81733f,   /* 0x3f513d53 */
        0.045f,     /* 0x3d3851ec -- page 2 uses 0.09f */
        0.0425f,    /* 0x3d2e147b */
        0.35f);     /* 0x3eb33333 */

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuRootLayout_Metropolis(src, viewX, viewY,
                                                 0.81733f, viewSpan);

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuScrollTickLayout_Metropolis(src, 1,
        g_uiPauseVisualScrollTickX_Metropolis, 0.00666f, 0.03f);

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiAlignPreloadedImageMenuColumns_Metropolis(src, 0, 1, 3);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiAlignPreloadedImageMenuColumns_Metropolis(src, 1, 2, 3);

    uiPatchPlayerPauseVisualOptionLabels_Metropolis();

    if (*g_activeCameraCount >= 2) {
        /* ---- page 2 ------------------------------------------------ */
        rowScale = 1.0f;
        memsetLike(fit, 0, 8);
        vaFontSet_Metropolis(1);

        uiFitPreloadedImageMenuColumns_Metropolis(desc.rows, desc.cols,
            &rowScale, fit,
            g_uiPauseVisualTrackMax_Metropolis - g_uiPauseVisualTrackMin_Metropolis);

        /* bc1tl onto its own fall-through -- a conditional execute. */
        if (1.0f < rowScale)
            rowScale = 1.0f;

        scaleY     = rowScale;
        desc.w     = fit[0];
        desc.h     = fit[1];
        desc.scale = scaleY;

        src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
        uiConfigurePreloadedImageMenuSource_Metropolis(src, &desc);

        src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
        uiSetPreloadedImageMenuHighlightLayout_Metropolis(src, 0,
            0.5f,       /* LITERAL here; page 1 passes viewX */
            0.81733f,
            0.09f,      /* 0x3db851ec; page 1 passes 0.045f */
            0.0425f,
            0.35f);

        src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
        uiSetPreloadedImageMenuRootLayout_Metropolis(src, viewX, viewY,
                                                     0.81733f, viewSpan);

        src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
        uiSetPreloadedImageMenuScrollTickLayout_Metropolis(src, 1,
            g_uiPauseVisualScrollTickX_Metropolis, 0.00666f, 0.03f);

        src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
        uiAlignPreloadedImageMenuColumns_Metropolis(src, 0, 1, 3);
        src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
        uiAlignPreloadedImageMenuColumns_Metropolis(src, 1, 2, 3);

        /* beqzl onto its own fall-through -- see the controls-menu twin. */
        if (*g_activeCameraCount >= 2)
            scaleY = scaleY + scaleY;

        /* A real nested loop; the controls menu spells this straight-line. */
        for (i = 0; i < desc.rows; i++) {
            for (j = 0; j < desc.cols; j++) {
                src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
                uiSetPreloadedImageMenuCellScale_Metropolis(src, j, i + 1,
                                                            rowScale, scaleY);
            }
        }

        uiPatchPlayerPauseVisualOptionLabels_Metropolis();
    }

    /* Both paths join here. */
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuColumnVisible_Metropolis(src, 0, 1);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuColumnVisible_Metropolis(src, 1, 1);
}

/* The option table at 0x243c20: 12-byte records, four of them live.
 *
 * NOTE ON AN EARLIER DECLARATION IN THIS FILE.  `g_uiPauseVisualHandlers_Metropolis`
 * is declared above at 0x243c24, which is not the start of anything -- it is
 * the `handler` field of record 0 of THIS array.  The earlier declaration
 * points four bytes into the object.  Left in place because other prose refers
 * to it, but the array below is the real shape.
 *
 * Shipped contents (read from the ELF):
 *     { 326, 0x4aa600, 1 }
 *     { 564, 0x4aa648, 3 }
 *     { 563, 0x4aa6c0, 4 }
 *     { 398, 0x4aa738, 7 }
 *     { 0, 0, 0 }
 * The dispatch below handles eight ids; only these four appear in the shipped
 * table.  That does NOT make the other four dead -- nothing here proves the
 * table is never rewritten -- so all eight are transcribed.
 */
typedef struct {
    int   optionId;   /* +0 */
    void *handler;    /* +4  == g_uiPauseVisualHandlers_Metropolis */
    int   index;      /* +8 */
} UiPauseVisualOption_Metropolis;

extern UiPauseVisualOption_Metropolis g_uiPauseVisualOptions_Metropolis[]; /* 0x243c20 */

/* ==========================================================================
 * uiPatchPlayerPauseVisualOptionLabels_Metropolis  0x4a9dc8  1392 bytes / 348 words
 * proposed: name retained == TSV_symbol 0x4a9dc8
 * contract: (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 348 of 348 words)
 *
 * ---------------------------------------------------------------------------
 * A SWITCH WITH NO JUMP TABLE.
 *
 * The eight cases are 326, 328, 397, 398, 563, 564, 1288 and 1289 -- sparse
 * over a range of 963 -- so GCC emitted a comparison tree rather than a table:
 * test 398, then `slti 399` to pick a half, and so on.  There is nothing to
 * read out of the ELF here, and nothing to get wrong about case order; the
 * order is in the branches.  Worth stating because every other switch in this
 * cluster needed its table read from the image, and this one does not have one.
 *
 * Six of the eight cases converge on a SHARED `sprintfLike` at 0x4aa248, with
 * `$4` and `$5` already set by each case.  That is a compiler-merged tail --
 * written per-case in C, merged in codegen.  Do not try to write the merge.
 * ---------------------------------------------------------------------------
 * ONE VALUE CELL FORMATTED WITH A FORMAT THAT HAS NO CONVERSION.
 *
 * Cases 563 and 564 finish with `sprintfLike(cell, " ")` -- 0x243c88 is a
 * single space.  `$6` still holds the row index from the
 * `uiGetPreloadedImageMenuCellString` call in the preceding delay slot; it is
 * stale, not an argument.  Same shape as the `"  "` fill in
 * `uiRenderPauseControlsBindingRows`, second sighting.
 * ---------------------------------------------------------------------------
 *
 * The four format strings, all in the gp block: 0x243c78 "%s:", 0x243c80 "%s",
 * 0x243c88 " ", 0x243c90 "%s %s:".  The last takes TWO substitutions and is
 * used only by cases 397 and 398, which prefix message 322 to their label.
 *
 * The toggle cells all read a byte or word of state and pick message 373 or
 * 374 -- the same on/off pair the option text table uses.  The state lives at
 * five different offsets of `g_renderSettings_Metropolis` (+4, +5, +6, +8 as a
 * word, +173) and, for case 1289, at `g_uiPauseVisualPreviewDirty_Metropolis`.
 *
 * `$19` is zeroed in the prologue delay slot AND again at 0x4a9e40 on the
 * group-0 arm of the slot map.  The second write is redundant and is in the
 * image; the group-to-slot map in this file's other functions does not have it.
 */
void uiPatchPlayerPauseVisualOptionLabels_Metropolis(void)
{
    void *src;
    char *cell;
    const char *text;
    int   group, slot, i;

    slot  = 0;
    group = uiGetActiveGroupIndex_Metropolis();
    if      (group == 1) slot = 1;
    else if (group <  2) { if (group == 0) slot = 0; }   /* redundant re-zero */
    else if (group == 2) slot = 2;
    else if (group == 3) slot = 3;

    for (i = 0; i < g_uiPauseVisualRowCount_Metropolis; i++) {
        switch (g_uiPauseVisualOptions_Metropolis[i].optionId) {

        case 326:
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, i);
            sprintfLike(cell, "%s:", vaUiMsgStringFunc_Metropolis(326));
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, i);
            text = (*(int *)&g_renderSettings_Metropolis[8])
                 ? vaUiMsgStringFunc_Metropolis(567)
                 : vaUiMsgStringFunc_Metropolis(566);
            sprintfLike(cell, "%s", text);
            break;

        case 328:
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, i);
            sprintfLike(cell, "%s:", vaUiMsgStringFunc_Metropolis(328));
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, i);
            text = g_renderSettings_Metropolis[6]
                 ? vaUiMsgStringFunc_Metropolis(373)
                 : vaUiMsgStringFunc_Metropolis(374);
            sprintfLike(cell, "%s", text);
            break;

        case 564:
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, i);
            sprintfLike(cell, "%s:", vaUiMsgStringFunc_Metropolis(564));
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, i);
            sprintfLike(cell, " ");   /* TWO arguments; 0x243c88 is one space */
            break;

        case 563:
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, i);
            sprintfLike(cell, "%s:", vaUiMsgStringFunc_Metropolis(563));
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, i);
            sprintfLike(cell, " ");
            break;

        case 1288:
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, i);
            sprintfLike(cell, "%s:", vaUiMsgStringFunc_Metropolis(1288));
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, i);
            text = g_renderSettings_Metropolis[173]
                 ? vaUiMsgStringFunc_Metropolis(373)
                 : vaUiMsgStringFunc_Metropolis(374);
            sprintfLike(cell, "%s", text);
            break;

        case 1289:
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, i);
            sprintfLike(cell, "%s:", vaUiMsgStringFunc_Metropolis(1289));
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, i);
            text = g_uiPauseVisualPreviewDirty_Metropolis
                 ? vaUiMsgStringFunc_Metropolis(373)
                 : vaUiMsgStringFunc_Metropolis(374);
            sprintfLike(cell, "%s", text);
            break;

        case 398:
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, i);
            sprintfLike(cell, "%s %s:",
                        vaUiMsgStringFunc_Metropolis(322),
                        vaUiMsgStringFunc_Metropolis(398));
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, i);
            text = g_renderSettings_Metropolis[5]
                 ? vaUiMsgStringFunc_Metropolis(373)
                 : vaUiMsgStringFunc_Metropolis(374);
            sprintfLike(cell, "%s", text);
            break;

        case 397:
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, i);
            sprintfLike(cell, "%s %s:",
                        vaUiMsgStringFunc_Metropolis(322),
                        vaUiMsgStringFunc_Metropolis(397));
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, i);
            text = g_renderSettings_Metropolis[4]
                 ? vaUiMsgStringFunc_Metropolis(373)
                 : vaUiMsgStringFunc_Metropolis(374);
            sprintfLike(cell, "%s", text);
            break;
        }
    }
}
