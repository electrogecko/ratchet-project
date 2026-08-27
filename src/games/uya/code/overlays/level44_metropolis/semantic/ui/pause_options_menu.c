/* Pause options menu (Task 17, semantic reconstruction -- not linked).
 *
 * ---------------------------------------------------------------------------
 * A THIRD BYTE-IDENTICAL COPY OF THE WIDGET-SPEC WALKER.
 *
 * `uiBuildWidgetSpecList_Metropolis` (0x4aae78) is the same 184 instructions as
 * `uiBuildWidgetSpecListControls_Metropolis` (0x4ae320) and
 * `uiBuildWidgetSpecListAlt_Metropolis` (0x4a9498).  Mechanically diffed:
 *
 *     183 identical / A=184 B=184 instructions
 *     the ONLY difference:  addiu $2,$2,-10800  vs  addiu $2,$2,-10736
 *
 * Three copies, three switch tables -- 0x39d5b0, 0x39d5d0, 0x39d610 -- each
 * with six entries at the SAME six offsets from its own function's entry
 * (+0x68, +0xb4, +0xe0, +0x108, +0x134, +0x184).  One `static` helper
 * duplicated into three translation units.  **Do not factor them.**  Byte
 * matching needs all three, each with its own table.
 * ---------------------------------------------------------------------------
 * ADDRESSES BELOW 0x200000 ARE IN THE BASE EXECUTABLE, NOT THIS OVERLAY, which
 * is why `sprintfLike` (0x120048), `memsetLike` (0x11d534) and the call at
 * 0x1950f8 have no TSV entry.  Their absence from the symbol table is not a
 * gap in the export; they are simply out of its scope.
 * ---------------------------------------------------------------------------
 */
#include "uya_overlay_types.h"

extern int   uiGetActiveGroupIndex_Metropolis(void);                       /* 0x4d5e90 */
extern void *vaGetMissionDef_Metropolis(int group);                        /* 0x4dfbe8 */
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int slot);         /* 0x4ac380 */
extern void *uiUpdatePreloadedImageMenu_Metropolis(void *src, int sel);    /* 0x4acbf8 */
extern int   uiGetPreloadedImageMenuSelection_Metropolis(void *src);       /* 0x4ac408 */
extern void  uiSetPlayerGroupRecordState5_Metropolis(int group, int value);/* 0x49b250 */
extern int   uiPollPauseMenuReturnGate_Metropolis(void);                   /* 0x4ac148 */
extern int   uiGetPauseMenuReturnResult_Metropolis(void);                  /* 0x4ac068 */
extern void  levelRequestBlockingReload_Metropolis(int a, int b);          /* 0x45b700 */
extern void  metropolisBaseCall_001950f8(int a);        /* 0x1950f8, base ELF, unnamed */
extern int   uiHasPendingPauseControlsReturn_Metropolis(void);             /* 0x4adb00 */
extern void  uiClearPendingPauseControlsReturn_Metropolis(void);           /* 0x4adb08 */
extern void *uiGetPauseControlsReturnHandle_Metropolis(void);              /* 0x4adb10 */
extern void  uiQueueHandleInActiveGroupSlot_Metropolis(void *handle);      /* 0x4d5f50 */
extern void  uiResetMenuHandleState_Metropolis(void *handle);              /* 0x4d4ab0 */
extern void  uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(int g,
                                                                        int v);/* 0x4dfd90 */
extern void  uiSetPlayerActiveFlag_Metropolis(int group, int value);       /* 0x49ac40 */
extern void  soundPlayGlobalDefinition_Metropolis(int a, int b, int c);    /* 0x4b7a18 */
extern void *uiGetPlayerPauseRootMenuHandle_Metropolis(int group);         /* 0x4a8ad8 */
extern void *uiGetPlayerPauseOptionsMenuHandle_Metropolis(int group);      /* 0x4aa888 */
extern const char *vaUiMsgStringFunc_Metropolis(int messageId);            /* 0x45b988 */
extern int   sprintfLike(char *dst, const char *format, ...);              /* 0x120048 */

extern void  uiRefreshPlayerPauseOptionSelection_Metropolis(void);         /* 0x4ab2d8 */
extern void  uiHandlePlayerPauseOptionsInput_Metropolis(void *handle, int buttons);
                                                                           /* 0x4ab168 */
extern void  uiPatchPlayerPauseToggleLabels_Metropolis(void);              /* 0x4ab8a8 */

/* --- the widget create calls the walker dispatches to ------------------- */
extern int   vaCreateWidgetFrameContainer_Metropolis(int id);              /* 0x4d6c88 */
extern void  vaFrameContainerSetLocalFlag_Metropolis(int id, int a, int b);/* 0x4d6590 */
extern void  vaWidgetSetPosition_Metropolis(int id, float x, float y);     /* 0x4d4e78 */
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

/* 16-byte records at 0x243cf0.  The `enabled` byte at +4 and the handler at +8
 * are the only fields touched here -- and the handler is reached BOTH as
 * `0x243cf0 + sel*16 + 8` (for the call) and as `0x243cf8 + sel*16` (for the
 * null test).  Same word, two addressing forms; not two fields.
 */
typedef struct {
    int           messageId; /* +0  matched against 328 / 398 by 0x4ab3e0 */
    unsigned char enabled;   /* +4 */
    unsigned char pad5[3];
    void        (*handler)(void);  /* +8 */
    int           pad12;     /* +12 */
} UiPauseOptionRow_Metropolis;

extern UiPauseOptionRow_Metropolis g_uiPauseOptionRows_Metropolis[]; /* 0x243cf0, gp-17488 */

extern int g_uiPauseOptionSelection_Metropolis[4];     /* 0x243cc0, gp-17536 */
extern int g_uiPauseOptionPrevSelection_Metropolis[4]; /* 0x243cd0, gp-17520 */
extern int g_uiPauseOptionChangeTimer_Metropolis;      /* 0x243d30, gp-17424 */
extern int g_uiPauseOptionsState_Metropolis;           /* 0x243ce8, gp-17496 */
extern unsigned char g_uiPauseControlsSuppress_Metropolis; /* 0x242b2c */

/* ==========================================================================
 * uiBuildWidgetSpecList_Metropolis  0x4aae78  736 bytes / 184 words
 * proposed: name retained == TSV_symbol 0x4aae78
 * contract: (UiWidgetSpec_Metropolis *list) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 184 of 184 words)
 *
 * The third copy; see the file header for the diff.  Its switch table is at
 * 0x39d5d0 (`lui $2,0x3a` + `addiu $2,$2,-10800` = 0x3a0000 - 0x2a30), read
 * from the ELF: 0x4aaee0, 0x4aaf2c, 0x4aaf58, 0x4aaf80, 0x4aafac, 0x4aaffc,
 * case order == code order.
 *
 * The behaviour notes live on the controls-menu copy and hold identically:
 * `hAlign`/`vAlign` are seeded ABOVE the loop back-edge and carry between
 * specs; `kind >= 6` skips the switch but still runs the whole tail; the two
 * `beqzl` selectors decide "message id vs raw char*"; case 5 emits
 * `lw $6,12($16)` twice.
 */
void uiBuildWidgetSpecList_Metropolis(UiWidgetSpec_Metropolis *list)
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

/* ==========================================================================
 * uiRefreshPlayerPauseOptionSelection_Metropolis  0x4ab2d8  260 bytes / 65 words
 * proposed: name retained == TSV_symbol 0x4ab2d8
 * contract: (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 65 of 65 words)
 *
 * ---------------------------------------------------------------------------
 * SIX CALLS TO uiGetActiveGroupIndex IN SIXTY-FIVE WORDS.
 *
 * 0x4ab2ec, 0x4ab330, 0x4ab35c, 0x4ab368, 0x4ab39c, 0x4ab3a4.  A no-argument
 * function called six times, its result used once each.  The last four come in
 * two adjacent PAIRS: `B[g1] = A[g2]` is written with a separate call for each
 * subscript.  This is the far end of a pattern the cluster has hit repeatedly
 * -- the calls are not folded, and writing one `group` local and reusing it
 * changes the instruction count.  Every call is transcribed.
 * ---------------------------------------------------------------------------
 *
 * The slot map spells its case 3 with a `beql`, matching this file's other
 * copies rather than the controls menu's ordinary branches.
 */
void uiRefreshPlayerPauseOptionSelection_Metropolis(void)
{
    void *src;
    int   group, slot;

    slot  = 0;
    group = uiGetActiveGroupIndex_Metropolis();
    if      (group == 1) slot = 1;
    else if (group <  2) { /* slot stays 0 */ }
    else if (group == 2) slot = 2;
    else if (group == 3) slot = 3;

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    g_uiPauseOptionSelection_Metropolis[uiGetActiveGroupIndex_Metropolis()] =
        uiGetPreloadedImageMenuSelection_Metropolis(src);

    if (g_uiPauseOptionPrevSelection_Metropolis[uiGetActiveGroupIndex_Metropolis()]
        != g_uiPauseOptionSelection_Metropolis[uiGetActiveGroupIndex_Metropolis()])
        g_uiPauseOptionChangeTimer_Metropolis = 30;

    if (g_uiPauseOptionChangeTimer_Metropolis != 0)
        g_uiPauseOptionChangeTimer_Metropolis--;

    g_uiPauseOptionPrevSelection_Metropolis[uiGetActiveGroupIndex_Metropolis()] =
        g_uiPauseOptionSelection_Metropolis[uiGetActiveGroupIndex_Metropolis()];
}

/* ==========================================================================
 * uiHandlePlayerPauseOptionsInput_Metropolis  0x4ab168  368 bytes / 92 words
 * proposed: name retained == TSV_symbol 0x4ab168
 * contract: (void *menuHandle, int buttons) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 92 of 92 words)
 *
 * ---------------------------------------------------------------------------
 * ONE FIELD REACHED THROUGH TWO BASES.
 *
 *     4ab1d0:  addiu $4,$4,15608        ; 0x243cf8
 *     4ab1e4:  lw    $2,0($3)           ; $3 = 0x243cf8 + sel*16   -- the TEST
 *     4ab208:  addu  $3,$3,$18          ; $18 = 0x243cf0
 *     4ab20c:  lw    $2,8($3)           ; 0x243cf0 + sel*16 + 8    -- the CALL
 *
 * 0x243cf8 + sel*16 and 0x243cf0 + sel*16 + 8 are the SAME address.  The null
 * test and the indirect call read one field through two different bases.
 * Modelling them as two fields invents a member that does not exist.
 * ---------------------------------------------------------------------------
 *
 * `$4 = 5` is planted in the delay slots of BOTH guard branches (0x4ab1bc and
 * 0x4ab1ec), which are ordinary branches, so it is set on every path that
 * reaches the sound call -- one argument, two writes, neither redundant in the
 * sense of being removable.
 *
 * The selection is re-read from `g_uiPauseOptionSelection` through a fresh
 * `uiGetActiveGroupIndex` call at each of the three guard levels.
 */
void uiHandlePlayerPauseOptionsInput_Metropolis(void *menuHandle, int buttons)
{
    void *root;
    int   group;

    if (buttons & 0x40) {
        if (g_uiPauseOptionRows_Metropolis[
                g_uiPauseOptionSelection_Metropolis[
                    uiGetActiveGroupIndex_Metropolis()]].enabled != 0
            && g_uiPauseOptionRows_Metropolis[
                g_uiPauseOptionSelection_Metropolis[
                    uiGetActiveGroupIndex_Metropolis()]].handler != 0) {
            g_uiPauseOptionRows_Metropolis[
                g_uiPauseOptionSelection_Metropolis[
                    uiGetActiveGroupIndex_Metropolis()]].handler();
        } else {
            soundPlayGlobalDefinition_Metropolis(5, 0, 0);
        }
    }

    if (buttons & 0x900) {
        uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(
            uiGetActiveGroupIndex_Metropolis(), 0);
        uiSetPlayerActiveFlag_Metropolis(uiGetActiveGroupIndex_Metropolis(), 0);
        uiResetMenuHandleState_Metropolis(menuHandle);
    } else if (buttons & 0x10) {
        group = uiGetActiveGroupIndex_Metropolis();
        soundPlayGlobalDefinition_Metropolis(4, 0, 0);
        root = uiGetPlayerPauseRootMenuHandle_Metropolis(
                   uiGetActiveGroupIndex_Metropolis());
        uiQueueHandleInActiveGroupSlot_Metropolis(root);
        uiResetMenuHandleState_Metropolis(
            uiGetPlayerPauseOptionsMenuHandle_Metropolis(group));
    }
}

/* ==========================================================================
 * uiUpdatePlayerPauseOptionsMenu_Metropolis  0x4aac70  376 bytes / 94 words
 * proposed: name retained == TSV_symbol 0x4aac70
 * contract: (void *menuHandle) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 94 of 94 words)
 *
 * ---------------------------------------------------------------------------
 * $16 MEANS TWO DIFFERENT THINGS ON TWO MUTUALLY EXCLUSIVE PATHS.
 *
 * `$16` is loaded with the menu state at 0x4aac9c.  On the state==0 arm it is
 * immediately overwritten with the selection index from `def->[9524]+452`.  On
 * the state==1 arm it is NOT, so the comparison at 0x4aad74
 *
 *     4aad74:  bne $2,$16,0x4aad8c    ; result vs $16
 *
 * is against the STATE (which is 1 there), not against a selection.  Reading
 * `$16` as "the selection" throughout -- the obvious move, since that is what
 * it holds in the larger arm -- turns a state check into a nonsense
 * comparison.  Two meanings, one register, two arms of one `if`.
 * ---------------------------------------------------------------------------
 *
 * `sw $0,-17496($28)` sits in the delay slot of an ordinary `jal`, so the state
 * is cleared BEFORE the result is read, not after.
 *
 * The trailing pending-return block is the same shape as the one in
 * `uiUpdatePlayerPauseControlsMenu` and `uiUpdatePlayerPauseVisualMenuCore`.
 * Third copy; still not a shared helper.
 */
void uiUpdatePlayerPauseOptionsMenu_Metropolis(void *menuHandle)
{
    void *def, *src;
    int   state, sel, slot;

    slot = 0;
    def  = vaGetMissionDef_Metropolis(uiGetActiveGroupIndex_Metropolis());

    state = g_uiPauseOptionsState_Metropolis;
    if (state == 0) {
        int group;

        *(int *)(*(char **)((char *)def + 9524) + 460) = 2;
        sel = *(int *)(*(char **)((char *)def + 9524) + 452);

        uiSetPlayerGroupRecordState5_Metropolis(uiGetActiveGroupIndex_Metropolis(), 10);

        group = uiGetActiveGroupIndex_Metropolis();
        if      (group == 1) slot = 1;
        else if (group <  2) { /* slot stays 0 */ }
        else if (group == 2) slot = 2;
        else if (group == 3) slot = 3;

        src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
        uiUpdatePreloadedImageMenu_Metropolis(src, sel);

        uiRefreshPlayerPauseOptionSelection_Metropolis();
        uiHandlePlayerPauseOptionsInput_Metropolis(menuHandle, sel);
        uiPatchPlayerPauseToggleLabels_Metropolis();
    } else if (state == 1) {
        if (uiPollPauseMenuReturnGate_Metropolis() == 0) {
            g_uiPauseOptionsState_Metropolis = 0;   /* cleared BEFORE the read */
            if (uiGetPauseMenuReturnResult_Metropolis() == state) {
                levelRequestBlockingReload_Metropolis(-1, 1);
                metropolisBaseCall_001950f8(8);
            }
        }
    }

    if (uiHasPendingPauseControlsReturn_Metropolis() == 0)
        return;
    uiClearPendingPauseControlsReturn_Metropolis();
    uiResetMenuHandleState_Metropolis(menuHandle);
    if (g_uiPauseControlsSuppress_Metropolis != 0)
        return;
    uiQueueHandleInActiveGroupSlot_Metropolis(
        uiGetPauseControlsReturnHandle_Metropolis());
}

extern void  uiClearPlayerPauseMenuScratch_Metropolis(int group);          /* 0x4a8070 */
extern void  uiEnterPlayerPauseOptionsNoop_Metropolis(void);               /* 0x4ab158 */
extern void  vaFontSet_Metropolis(int font);                               /* 0x4534e8 */
extern int   vaGetTextWidthFunc_Metropolis(const char *text, int len,
                                           float scale);                   /* 0x4538e0 */
extern float lerpFloat_Metropolis(float a, float b, float t);              /* 0x477bd8 */
extern void  vaSetLayerInActiveGroup_Metropolis(int layer, int id);        /* 0x4d5ed0 */
extern void  vaWidgetSetVisible_Metropolis(int id, int on);                /* 0x4d5768 */
extern void  uiFrameWidgetSetFlagAndFadeTicks_Metropolis(int id, int flag,
                                                         int ticks);       /* 0x4d6260 */
extern void  uiCenterPreloadedImageMenuOnSelection_Metropolis(void *src,
                                                              int sel);    /* 0x4ac418 */
extern int   uiBuildPauseMenuChrome_Metropolis(int a, int b, int c, int d,
                                               int e, int f, int g, int h,
                                               float k, int i, const char *s,
                                               int j, int l, int m, int n); /* 0x4abbf8 */
extern void  uiRenderPlayerPauseOptionRows_Metropolis(void);               /* 0x4ab3e0 */

extern unsigned char g_renderSettings_Metropolis[];    /* 0x1a5990 */
extern int   g_uiPauseOptionToggleRowA_Metropolis;     /* 0x243ce0, gp-17504 */
extern int   g_uiPauseOptionToggleRowB_Metropolis;     /* 0x243ce4, gp-17500 */
extern float g_uiScreenWidthRecip_Metropolis;          /* 0x245db8 -- runtime-written */
extern UiWidgetSpec_Metropolis g_uiPauseOptionsSpecs_Metropolis[];  /* 0x3b7b18 */
extern char *uiGetPreloadedImageMenuCellString_Metropolis(void *src, int list,
                                                          int row);        /* 0x4ac658 */

/* ==========================================================================
 * uiPatchPlayerPauseToggleLabels_Metropolis  0x4ab8a8  396 bytes / 99 words
 * proposed: name retained == TSV_symbol 0x4ab8a8
 * contract: (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 99 of 99 words)
 *
 * ---------------------------------------------------------------------------
 * A FIVE-ARGUMENT sprintfLike, WITH THE FIFTH IN $8.
 *
 *     4ab988:  daddu $5,$20,$0     ; format, 0x243d48 = "%s %s: %s"
 *     4ab98c:  daddu $6,$17,$0     ; message 322
 *     4ab990:  daddu $7,$16,$0     ; message 398
 *     4ab994:  jal   0x120048
 *     4ab998:  daddu $8,$2,$0      ; the on/off string
 *
 * `$8` is a REAL argument here, not a spill -- the R5900 ABI passes eight
 * integer arguments in $4..$11, and the format has three conversions.  The
 * standing finding, exercised: on an o32-shaped ABI this would have to be a
 * stack slot, and reading it as one would drop the third substitution.
 * ---------------------------------------------------------------------------
 *
 * Both halves are guarded by `bltz` on their row index, so a row index of -1
 * means "this toggle is not on screen".  `uiEnterPlayerPauseOptionsMenu`
 * initialises the adjacent selection array to -1 with the same convention.
 */
void uiPatchPlayerPauseToggleLabels_Metropolis(void)
{
    void *src;
    char *cell;
    const char *onOff;
    int   group, slot;

    slot  = 0;
    group = uiGetActiveGroupIndex_Metropolis();
    if      (group == 1) slot = 1;
    else if (group <  2) { /* slot stays 0 */ }
    else if (group == 2) slot = 2;
    else if (group == 3) slot = 3;

    if (g_uiPauseOptionToggleRowA_Metropolis >= 0) {
        src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
        cell = uiGetPreloadedImageMenuCellString_Metropolis(
                   src, 0, g_uiPauseOptionToggleRowA_Metropolis);
        onOff = g_renderSettings_Metropolis[5]
              ? vaUiMsgStringFunc_Metropolis(373)
              : vaUiMsgStringFunc_Metropolis(374);
        sprintfLike(cell, "%s %s: %s",
                    vaUiMsgStringFunc_Metropolis(322),
                    vaUiMsgStringFunc_Metropolis(398),
                    onOff);
    }

    if (g_uiPauseOptionToggleRowB_Metropolis >= 0) {
        src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
        cell = uiGetPreloadedImageMenuCellString_Metropolis(
                   src, 0, g_uiPauseOptionToggleRowB_Metropolis);
        onOff = g_renderSettings_Metropolis[6]
              ? vaUiMsgStringFunc_Metropolis(373)
              : vaUiMsgStringFunc_Metropolis(374);
        sprintfLike(cell, "%s: %s",
                    vaUiMsgStringFunc_Metropolis(328),
                    onOff);
    }
}

/* ==========================================================================
 * uiEnterPlayerPauseOptionsMenu_Metropolis  0x4aa9e8  644 bytes / 161 words
 * proposed: name retained == TSV_symbol 0x4aa9e8
 * contract: (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: ONE marker, 2 words -- both verified zero at 0x4aaa50/0x4aaa54,
 *           i.e. two `nop`s (listed 159 of 161 words)
 *
 * ---------------------------------------------------------------------------
 * A NEW CONTEXT FOR THE ELISION FINDING.
 *
 * Every previous objdump `...` in this cluster was two `nop`s immediately
 * before a `div.s` -- FPU latency padding.  This one is not:
 *
 *     4aaa48:  sw    $4,0($2)
 *     4aaa4c:  addiu $3,$3,-1
 *     4aaa50:  (nop)            <- elided
 *     4aaa54:  (nop)            <- elided
 *     4aaa58:  bgez  $3,0x4aaa48
 *     4aaa5c:  addiu $2,$2,-4
 *
 * Two `nop`s inside a countdown loop body, nowhere near an FPU op.  Read out
 * of the ELF rather than assumed; both words are zero.  So the rule is
 * "objdump elides zero words", full stop -- the div.s association was a
 * property of the sample, not of the encoding, and should not be used to
 * predict where elisions can occur.
 * ---------------------------------------------------------------------------
 * A DELAY SLOT THAT CLOBBERS THE DIVISOR.
 *
 *     4aaaa0:  lwc1  $f0,23992($1)     ; $f0 = the screen-width reciprocal
 *     4aaaa4:  div.s $f1,$f1,$f0       ; used here
 *     4aaab0:  bc1f  0x4aaac4
 *     4aaab4:  sub.s $f0,$f20,$f21     ; DELAY of an ordinary branch: ALWAYS
 *     ...
 *     4aaad8:  div.s $f14,$f14,$f0     ; $f0 is now 0.48932f, NOT the reciprocal
 *
 * The second `div.s` divides by a completely different value from the first,
 * because an always-executed delay slot overwrote `$f0` in between.  Carrying
 * "$f0 is the screen reciprocal" across those twenty instructions gives the
 * wrong denominator and a plausible-looking wrong ratio.
 * ---------------------------------------------------------------------------
 *
 * The [6, 11] clamp after the lerp cannot fire: `t` is `(f1 - 0)/0.48932` with
 * `f1` already clamped to at most 0.48932 and at least 0, so `t` is in [0, 1]
 * and `lerp(6, 11, t)` is already in range.  Both clamps are in the image and
 * are transcribed; the `addiu $4,$0,263` that feeds the following call is
 * emitted TWICE, once in a `bc1fl` delay slot and once at the join.
 *
 * The -1 fill walks the selection array DOWNWARD -- the pointer starts at
 * 0x243cdc and decrements -- so it writes index 3 first.
 *
 * The chrome call is the same fourteen-integer shape as the one in
 * `uiEnterPlayerPauseControlsMenu`, with two differences: the float in $f12 is
 * the computed size rather than 0.0f, and stack slot +24 carries 292 rather
 * than 255.
 *
 * The final `vaGetPreLoadedImageBufferSource` is passed the RAW GROUP INDEX,
 * not a mapped slot -- unique in this cluster.  The map is the identity over
 * 0..3 so the behaviour matches, but the source shape differs and the slot
 * map is genuinely absent from that call site.
 */
void uiEnterPlayerPauseOptionsMenu_Metropolis(void)
{
    UiWidgetSpec_Metropolis *spec;
    void  *src;
    float  ratio, size;
    int    i, width;

    uiClearPlayerPauseMenuScratch_Metropolis(uiGetActiveGroupIndex_Metropolis());
    uiSetMissionDefGroupFlagAndClearPendingSelection_Metropolis(
        uiGetActiveGroupIndex_Metropolis(), 1);

    g_uiPauseOptionsState_Metropolis = 0;
    for (i = 3; i >= 0; i--)                       /* fills index 3 first */
        g_uiPauseOptionPrevSelection_Metropolis[i] = -1;

    uiEnterPlayerPauseOptionsNoop_Metropolis();

    vaFontSet_Metropolis(0);
    width = vaGetTextWidthFunc_Metropolis(vaUiMsgStringFunc_Metropolis(263),
                                          -1, 1.2f);
    ratio = (float)width / g_uiScreenWidthRecip_Metropolis;
    if (0.48932f < ratio)
        ratio = 0.48932f;

    size = lerpFloat_Metropolis(6.0f, 11.0f, (ratio - 0.0f) / 0.48932f);
    if (11.0f < size) size = 11.0f;   /* cannot fire; see the header */
    if (size < 6.0f)  size = 6.0f;    /* likewise */

    uiBuildPauseMenuChrome_Metropolis(16, 0xd000b, 0xd0000, 0xd0001,
                                      0xd0002, 0xd0003, 0xd0004, 0xd0005,
                                      size,
                                      0xd0008,
                                      vaUiMsgStringFunc_Metropolis(263),
                                      0xd0006, 292, 0xd0007, 3285);

    uiBuildWidgetSpecList_Metropolis(g_uiPauseOptionsSpecs_Metropolis);
    vaSetLayerInActiveGroup_Metropolis(17, 0x1c0000);

    spec = g_uiPauseOptionsSpecs_Metropolis;
    if (spec->id != 0) {
        do {
            vaWidgetSetFrameContainerFlags_Metropolis(spec->id, 8192, 1);
            spec++;
        } while (spec->id != 0);
    }

    uiRenderPlayerPauseOptionRows_Metropolis();
    uiPatchPlayerPauseToggleLabels_Metropolis();

    vaWidgetSetVisible_Metropolis(0x1c0003, 0);
    uiFrameWidgetSetFlagAndFadeTicks_Metropolis(0x1c0003, 1, 10);

    /* Raw group index, not the slot map -- see the header. */
    src = vaGetPreLoadedImageBufferSource_Metropolis(
              uiGetActiveGroupIndex_Metropolis());
    uiCenterPreloadedImageMenuOnSelection_Metropolis(
        src,
        g_uiPauseOptionSelection_Metropolis[uiGetActiveGroupIndex_Metropolis()]);
}

extern void  uiConfigurePreloadedImageMenuSource_Metropolis(void *src,
                                                            void *desc);    /* 0x4ac490 */
extern void  uiSetPreloadedImageMenuHighlightLayout_Metropolis(void *src, int k,
                                float a, float b, float c, float d, float e);/* 0x4ad258 */
extern void  uiSetPreloadedImageMenuScrollTickLayout_Metropolis(void *src, int k,
                                float a, float b, float c);                 /* 0x4acbe0 */
extern void  uiSetPreloadedImageMenuRootLayout_Metropolis(void *src,
                                float a, float b, float c, float d);        /* 0x4ad278 */
extern void  uiSetPreloadedImageMenuColumnVisible_Metropolis(void *src,
                                                             int col, int on);/* 0x4acaa0 */
extern void  uiSetPreloadedImageMenuColumnState_Metropolis(void *src, int col,
                                                           int state);      /* 0x4ac6b8 */
extern void  uiSetPreloadedImageMenuCellScale_Metropolis(void *src, int col,
                                int row, float sx, float sy);               /* 0x4ad5f8 */
extern int   uiGetPlayerPauseMenuScratch_Metropolis(void);                  /* 0x4a80a0 */
extern int  *g_activeCameraCount;                     /* pointer at 0x2412a0 */
extern float g_uiPauseOptionRowPitch_Metropolis;      /* 0x243d38, gp-17416 */
extern float g_uiPauseOptionFirstRowY_Metropolis;     /* 0x243d34, gp-17420 */

typedef struct {
    int   flags;      /* +0   512 */
    int   scratch;    /* +4   the uiGetPlayerPauseMenuScratch return */
    int   c;          /* +8   20 */
    int   d;          /* +12  the raw row count, unclamped */
    int   rows;       /* +16  min(rowCount, 6) here */
    int   cols;       /* +20  1 here */
    float scale;      /* +24 */
    float x0, y0;     /* +28 +32 */
    float x1, y1;     /* +36 +40 */
    float sx, sy;     /* +44 +48 */
    float w,  h;      /* +52 +56 */
    int   pad[6];     /* +60..+80, all zeroed */
} UiPreloadedImageMenuDesc_Metropolis;

/* ==========================================================================
 * uiRenderPlayerPauseOptionRows_Metropolis  0x4ab3e0  1220 bytes / 305 words
 * proposed: name retained == TSV_symbol 0x4ab3e0
 * contract: (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 305 of 305 words)
 *
 * ---------------------------------------------------------------------------
 * A THIRD SPELLING OF THE GROUP-TO-SLOT MAP.
 *
 * The same five-way map appears across this cluster in three different
 * encodings.  This copy uses `beqzl` for the group-0 arm AND `beql` for the
 * group-3 arm:
 *
 *     4ab440:  beqzl $3,0x4ab474
 *     4ab444:  daddu $21,$0,$0        ; runs only when taken
 *     4ab458:  beql  $3,$2,0x4ab474
 *     4ab45c:  addiu $21,$0,3         ; runs only when taken
 *
 * The controls menu spells the same map with ordinary branches throughout, and
 * the visual menu uses `beql` for group 3 only.  Same source, three schedules.
 * Do not normalise them to each other, and do not assume a copy you have
 * already transcribed will re-serve.
 * ---------------------------------------------------------------------------
 * THE TOGGLE ROW SEARCH USES `movz` FOR ONE ARM AND A BRANCH FOR THE OTHER.
 *
 *     4ab4ac:  beq   $2,$10,0x4ab4bc  ; messageId == 328 -> rowB = i
 *     4ab4b0:  xor   $2,$2,$9         ; DELAY, always: $2 = messageId ^ 398
 *     4ab4b8:  movz  $6,$20,$2        ; writes when $2 == 0, i.e. == 398
 *
 * `movz` writes on ZERO, and the zero it tests is an XOR result, so the second
 * arm is an equality test spelled as a conditional move.  Reading `movz` as
 * "write on nonzero" inverts the whole search.
 *
 * The loop counter increments in the delay slot of an ORDINARY branch, so it
 * runs on the final iteration too and ends holding the row count.
 * ---------------------------------------------------------------------------
 * TWO CALLS THAT SKIP THE SLOT MAP.
 *
 * `vaGetPreLoadedImageBufferSource` is called eleven times with the mapped
 * slot, and once -- at 0x4ab7b4 -- with a hard `$4 = 0`.  That is not the slot
 * variable; the map result is in `$21` and is used two instructions later.
 * Faithfully a literal zero.  `uiEnterPlayerPauseOptionsMenu` has the same
 * shape of omission in a different direction (it passes the raw group index).
 * ---------------------------------------------------------------------------
 *
 * `$16` is the cell pointer for the `sprintfLike` and then, four instructions
 * later, the row's `enabled` byte turned into its logical negation by
 * `sltiu $16,$16,1`.  One register, two meanings, inside one loop body.
 *
 * The highlight layout is re-issued ONCE PER ROW inside the loop, with the
 * 0.5f / 0.09f pair -- the same constants that distinguish page 2 from page 1
 * in the two-page menus.  Here there is only one page and the call is in the
 * loop; the values are not a page selector in this function.
 *
 * The first-row Y is computed as `0.5f - (n - 1) * 0.1394f * 0.5f` and stashed
 * in the gp block at 0x243d34 before being read back into the descriptor.
 */
void uiRenderPlayerPauseOptionRows_Metropolis(void)
{
    UiPreloadedImageMenuDesc_Metropolis desc;
    void  *src;
    char  *cell;
    float  viewX, viewY, viewA, viewSpan;
    int    group, slot, n, i, rowA, rowB;

    slot  = 0;
    group = uiGetActiveGroupIndex_Metropolis();
    if      (group == 1) slot = 1;
    else if (group <  2) { if (group == 0) slot = 0; }
    else if (group == 2) slot = 2;
    else if (group == 3) slot = 3;

    n = 0;
    g_uiPauseOptionToggleRowB_Metropolis = -1;
    g_uiPauseOptionToggleRowA_Metropolis = -1;

    if (g_uiPauseOptionRows_Metropolis[0].messageId > 0) {
        rowA = -1;
        rowB = -1;
        do {
            if (g_uiPauseOptionRows_Metropolis[n].messageId == 328)
                rowB = n;
            else if (g_uiPauseOptionRows_Metropolis[n].messageId == 398)
                rowA = n;   /* movz on (messageId ^ 398) */
            n++;
        } while (g_uiPauseOptionRows_Metropolis[n].messageId > 0);
        g_uiPauseOptionToggleRowB_Metropolis = rowB;
        g_uiPauseOptionToggleRowA_Metropolis = rowA;
    }

    group    = uiGetActiveGroupIndex_Metropolis();
    viewX    = 0.50037f;   /* 0x3f00182f */
    viewY    = 0.49970f;   /* 0x3effd977 */
    viewA    = 0.81482f;   /* 0x3f5097ea */
    viewSpan = 0.70947f;   /* 0x3f359fc3 */

    if (*g_activeCameraCount >= 3) {
        viewY    = 0.0f;
        viewA    = 0.80480f;   /* 0x3f4e088d */
        viewSpan = 10.0f;
        if      (group == 1) viewX = 1.5f;
        else if (group == 0) viewX = 0.5f;
        else if (group == 2) viewX = 0.5f;
        else if (group == 3) viewX = 1.5f;
    } else if (*g_activeCameraCount >= 2) {
        viewY    = 0.0f;
        viewA    = 0.80480f;
        viewSpan = 10.0f;
        if      (group == 0) viewX = 0.5f;
        else if (group == 1) viewX = 1.0f;
    }

    g_uiPauseOptionRowPitch_Metropolis  = 0.1394f;   /* 0x3e0ed784 */
    g_uiPauseOptionFirstRowY_Metropolis =
        0.5f - (float)(n - 1) * 0.1394f * 0.5f;

    desc.flags   = 512;
    desc.scratch = uiGetPlayerPauseMenuScratch_Metropolis();
    desc.c       = 20;
    desc.d       = n;
    desc.rows    = (n < 7) ? n : 6;        /* movn: min(n, 6) */
    desc.cols    = 1;
    desc.scale   = 1.0f;
    desc.x0      = g_uiPauseOptionFirstRowY_Metropolis;
    desc.y0      = g_uiPauseOptionRowPitch_Metropolis;
    desc.x1      = 0.5f;
    desc.y1      = 1.0f;
    desc.sx      = 1.0f;
    desc.sy      = 1.0f;
    desc.w       = 0.79521f;   /* 0x3f4b929f */
    desc.h       = 0.0f;
    desc.pad[0] = 0; desc.pad[1] = 0; desc.pad[2] = 0;
    desc.pad[3] = 0; desc.pad[4] = 0; desc.pad[5] = 0;

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiConfigurePreloadedImageMenuSource_Metropolis(src, &desc);

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuHighlightLayout_Metropolis(src, 0,
        viewX, viewA, 0.045f, 0.0425f, 0.35f);

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuRootLayout_Metropolis(src, viewX, viewY,
                                                 viewA, viewSpan);

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuScrollTickLayout_Metropolis(src, 1,
        0.03304f, 0.00666f, 0.03f);   /* 0x3d072b02 */

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuColumnVisible_Metropolis(src, 0, 1);

    for (i = 0; i < n; i++) {
        src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
        cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, i);
        sprintfLike(cell, "%s",
                    vaUiMsgStringFunc_Metropolis(
                        g_uiPauseOptionRows_Metropolis[i].messageId));

        /* Literal 0, not the slot -- see the header. */
        src = vaGetPreLoadedImageBufferSource_Metropolis(0);
        uiSetPreloadedImageMenuColumnState_Metropolis(
            src, i, g_uiPauseOptionRows_Metropolis[i].enabled == 0);

        if (*g_activeCameraCount >= 2) {
            src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            uiSetPreloadedImageMenuCellScale_Metropolis(src, 0, i + 1,
                                                        1.0f, 2.0f);
        }

        src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
        uiSetPreloadedImageMenuHighlightLayout_Metropolis(src, 0,
            0.5f, viewA, 0.09f, 0.0425f, 0.35f);
    }
}

extern void  uiMeasurePreloadedImageMenuString_Metropolis(const char *text,
                                float *a, float *b);                        /* 0x4ad678 */
extern int   uiEnsureFrameWidget30_Metropolis(int id);                      /* 0x49bf58 */
extern int   vaAddSixFramesToContainer_Metropolis(int c, int a, int b, int d,
                                                  int e, int f, int g);     /* 0x4d64c0 */
extern int   vaCreateWidgetText_Metropolis(int id, const char *text,
                                unsigned int rgba, float x, float y,
                                float w, float h);                          /* 0x4d6820 */
extern int   vaWidgetSetTexture_Metropolis(int id, unsigned int tex);       /* 0x4d5a98 */

/* Six consecutive floats at 0x243db0 (gp-17296 .. gp-17276) -- the chrome
 * rectangle geometry, all six read but none written here. */
extern float g_uiPauseChromeRect_Metropolis[6];    /* 0x243db0 */

/* Four parallel float arrays at 0x243d70/74/78/7c, 16-byte stride, four
 * entries each -- x, y, w, h for the four 0x59000n rectangles.  Declared as
 * one array of 4-float rows because that is exactly how they are walked. */
extern float g_uiPauseChromeRows_Metropolis[4][4]; /* 0x243d70 */

extern float g_uiViewportScale_Metropolis[];       /* 0x2412b0 */

/* ==========================================================================
 * uiBuildPauseMenuChrome_Metropolis  0x4abbf8  1128 bytes / 282 words
 * proposed: name retained == TSV_symbol 0x4abbf8
 * contract: (int layer, int container, int id0, int id1, int id2, int id3,
 *            int id4, int id5, float size, int id6, const char *text,
 *            int id7, int msg7, int id8, int msg8) -> int
 * confidence: high
 * matchable: NO -- mechanical retail classes: sq-lq-callee-saved-frame; evidence: `lq` and `sq` — YES for data movement, NO for the register frame
 * elisions: ONE marker, 2 words at 0x4abcd0/0x4abcd4 -- two `nop`s before the
 *           `div.s` at 0x4abcd8, the classic FPU pad (listed 280 of 282 words)
 *
 * ---------------------------------------------------------------------------
 * THIS FUNCTION'S PROLOGUE USES `sq`, NOT `sd`.
 *
 *     4abbfc:  sq $16,16($29)      ... 4ac04c:  lq $31,160($29)
 *
 * Every other function in this cluster saves callee-saved registers with `sd`
 * (64-bit).  This one saves and restores the full 128-bit registers.  That is
 * not a local code choice -- it is a translation-unit property, so **this
 * function is compiled with different flags from its neighbours** and its
 * shelf will need them.  Worth finding out before anyone spends time on a
 * byte-match that cannot converge with the cluster's usual flags.
 * ---------------------------------------------------------------------------
 * IT RETURNS A VALUE, AND BOTH KNOWN CALLERS IGNORE IT.
 *
 * `$30` is seeded from the first callee's result and then ANDed with
 * `sltu $2,$0,$2` after every subsequent call -- fourteen times -- and the
 * epilogue leaves `$30 & (last result != 0)` in `$2`.  So the contract is
 * `int`, meaning "every widget was created".  `uiEnterPlayerPauseControlsMenu`
 * and `uiEnterPlayerPauseOptionsMenu` both discard it; the externs in those
 * files have been corrected from `void` to `int`.
 *
 * The accumulator is interleaved with the calls rather than collected at the
 * end, so the `sltu`/`and` pairs between call sites are the return-value
 * bookkeeping, not part of the arguments to the next call.
 * ---------------------------------------------------------------------------
 * BOTH ELISION CONTEXTS NOW SIGHTED.
 *
 * This function's `...` is the familiar one: two `nop`s immediately before a
 * `div.s`.  `uiEnterPlayerPauseOptionsMenu` has one that is NOT -- two `nop`s
 * in a countdown loop.  Same encoding, two causes; read the words, do not
 * infer them from the neighbourhood.
 * ---------------------------------------------------------------------------
 *
 * The two optional text blocks are each guarded on their widget id being
 * nonzero, and inside each the message id is looked up only if IT is nonzero
 * -- a `beqzl` whose delay slot supplies the null when the id is zero.  So a
 * caller can pass a widget with no text, and both callers do pass nonzero.
 *
 * `dli $5,0xed5a` for the texture id: the zero-extending form, per the
 * standing rule about `dli`+`ori` versus `lui`+`ori`.  It says nothing about
 * the parameter's width.
 *
 * The scale divisor is `viewportScale[cameraCount - 1]`, indexed off
 * 0x2412b0 -- the same base whose element 0 is loaded unconditionally first.
 */
int uiBuildPauseMenuChrome_Metropolis(int layer, int container,
                                      int id0, int id1, int id2, int id3,
                                      int id4, int id5, float size,
                                      int id6, const char *text,
                                      int id7, int msg7, int id8, int msg8)
{
    float measured = 1.0f;
    float sizeCopy = size;
    float scale;
    const char *sub;
    int   ok, i;

    vaFontSet_Metropolis(0);
    uiMeasurePreloadedImageMenuString_Metropolis(text, &measured, &sizeCopy);

    ok = (uiEnsureFrameWidget30_Metropolis(container) != 0);

    scale = g_uiViewportScale_Metropolis[0]
          / g_uiViewportScale_Metropolis[*g_activeCameraCount - 1];

    ok &= (vaCreateWidget3d2d_Metropolis(id2, 53, 0x331465b7,
              g_uiPauseChromeRect_Metropolis[0], g_uiPauseChromeRect_Metropolis[1],
              1.0f, scale, sizeCopy) != 0);
    ok &= (vaCreateWidget3d2d_Metropolis(id3, 54, 0x802299de,
              g_uiPauseChromeRect_Metropolis[0], g_uiPauseChromeRect_Metropolis[1],
              1.0f, scale, sizeCopy) != 0);
    ok &= (vaCreateWidget3d2d_Metropolis(id0, 51, 0x332299de,
              g_uiPauseChromeRect_Metropolis[0], g_uiPauseChromeRect_Metropolis[1],
              1.0f, scale, sizeCopy) != 0);
    ok &= (vaCreateWidget3d2d_Metropolis(id1, 52, 0x332299de,
              g_uiPauseChromeRect_Metropolis[0], g_uiPauseChromeRect_Metropolis[1],
              1.0f, scale, sizeCopy) != 0);

    ok &= (vaCreateWidgetRectangle_Metropolis(id4, 0x331465b7, 0,
              g_uiPauseChromeRect_Metropolis[0], g_uiPauseChromeRect_Metropolis[1],
              g_uiPauseChromeRect_Metropolis[2], g_uiPauseChromeRect_Metropolis[3])
           != 0);

    ok &= (vaCreateWidget3c_Metropolis(id6, 0x332299de,
              g_uiPauseChromeRect_Metropolis[0], g_uiPauseChromeRect_Metropolis[1],
              g_uiPauseChromeRect_Metropolis[2], g_uiPauseChromeRect_Metropolis[3],
              g_uiPauseChromeRect_Metropolis[4], g_uiPauseChromeRect_Metropolis[5])
           != 0);

    ok &= (vaAddSixFramesToContainer_Metropolis(container, id0, id1,
                                                id2, id3, id4, id6) != 0);

    ok &= (vaCreateWidgetText_Metropolis(id5, text, 0x8066ccffu,
                                         0.5f, 0.07449f, measured, measured) != 0);
    ok &= (vaAddFrameToContainer_Metropolis(container, id5) != 0);
    ok &= (vaWidgetSetFrameContainerFlags_Metropolis(id5, 8256, 1), 1);

    if (id7 != 0) {
        sub = msg7 ? vaUiMsgStringFunc_Metropolis(msg7) : 0;
        ok &= (vaCreateWidgetText_Metropolis(id7, sub, 0x8066ccffu,
                                             0.16749f, 0.93200f,
                                             0.90000f, 0.90000f) != 0);
        vaWidgetSetFrameContainerFlags_Metropolis(id7, 8256, 1);
        ok &= (vaAddFrameToContainer_Metropolis(container, id7) != 0);
    }

    if (id8 != 0) {
        sub = msg8 ? vaUiMsgStringFunc_Metropolis(msg8) : 0;
        ok &= (vaCreateWidgetText_Metropolis(id8, sub, 0x8066ccffu,
                                             0.83250f, 0.93200f,
                                             0.90000f, 0.90000f) != 0);
        vaWidgetSetFrameContainerFlags_Metropolis(id8, 8256, 1);
        ok &= (vaAddFrameToContainer_Metropolis(container, id8) != 0);
    }

    for (i = 0; i < 4; i++) {
        ok &= (vaCreateWidgetRectangle_Metropolis(0x590000 + i, 0x332299de, 0,
                   g_uiPauseChromeRows_Metropolis[i][0],
                   g_uiPauseChromeRows_Metropolis[i][1],
                   g_uiPauseChromeRows_Metropolis[i][2],
                   g_uiPauseChromeRows_Metropolis[i][3]) != 0);
        ok &= (vaWidgetSetTexture_Metropolis(0x590000 + i, 0xed5a) != 0);
        ok &= (vaAddFrameToContainer_Metropolis(container, 0x590000 + i) != 0);
    }

    vaSetLayerInActiveGroup_Metropolis(layer, container);
    return ok;
}
