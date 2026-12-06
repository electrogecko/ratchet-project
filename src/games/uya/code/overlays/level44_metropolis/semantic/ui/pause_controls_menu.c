/* Pause controls menu: the per-frame update
 * (Task 17, semantic reconstruction -- not linked).
 *
 * ---------------------------------------------------------------------------
 * AN EXACT DIVISION BY 1472, DONE WITH A MODULAR INVERSE.
 *
 *     4ae1fc:  lui   $3,0x22
 *     4ae200:  lui   $5,0xe9bd
 *     4ae208:  addiu $3,$3,22784          ; $3 = 0x225900
 *     4ae20c:  ori   $5,$5,0x37a7         ; $5 = 0xe9bd37a7
 *     4ae214:  subu  $3,$4,$3             ; byte offset into the record array
 *     4ae21c:  mult  $3,$3,$5             ; THREE-OPERAND: $3 = LOW word
 *     4ae220:  sra   $3,$3,0x6
 *
 * This is **not** the usual signed-divide-by-constant sequence, which keeps the
 * HIGH word via `mfhi`.  It keeps the LOW word, which only computes a quotient
 * when the dividend is known to be an exact multiple of the divisor.
 *
 * `0xe9bd37a7` is the multiplicative inverse of **23** modulo 2^32, and the
 * shift is by 6, so the divisor is `64 * 23 = 1472`.  Given
 * `offset = 1472 * n`, the product `offset * inv(23)` is exactly `64 * n` in
 * 32-bit arithmetic and the shift recovers `n`.  So the record stride in the
 * array at 0x225900 is 1472 bytes and the line means:
 *
 *     g_uiPauseControlsRecordIndex = (rec - 0x225900) / 1472;
 *
 * Transcribing it as a shift, or as `mfhi`-style division, gives a different
 * function.  **The three-operand `mult` is normal R5900 GCC output and is not a
 * hand-written tell** -- the standing finding, met again.
 *
 * ---------------------------------------------------------------------------
 * The group-index-to-slot map and the shared return tail are the same shapes as
 * `pause_visual_menu.c`; the two menus differ only in which helpers they call
 * between them.  The tail is identical instruction for instruction, including
 * the suppress-byte check at 0x242b2c -- two copies, not a shared helper.
 * ---------------------------------------------------------------------------
 */
#include "uya_overlay_types.h"

extern int   uiGetActiveGroupIndex_Metropolis(void);                       /* 0x4d5e90 */
extern void *vaGetMissionDef_Metropolis(int group);                        /* 0x4dfbe8 */
extern void  uiSetPlayerGroupRecordState5_Metropolis(int group, int value); /* 0x49b250 */
extern void *vaGetPreLoadedImageBufferSource_Metropolis(int slot);         /* 0x4ac380 */
extern void *uiUpdatePreloadedImageMenu_Metropolis(void *src, int sel);    /* 0x4acbf8 */
extern void  uiHandlePlayerPauseControlsInput_Metropolis(void *handle);    /* 0x4af570 */
extern void  uiPatchPlayerPauseControlsOptionLabels_Metropolis(void);      /* 0x4af650 */
extern void  uiPopulatePauseControlsBindingText_Metropolis(void);          /* 0x4af7f8 */
extern void  uiMeasureAllPauseControlsBindingLabels_Metropolis(void);      /* 0x4afc80 */
extern void  uiUpdatePauseControlsSensitivitySlider_Metropolis(void);      /* 0x4b0318 */
extern int   uiHasPendingPauseControlsReturn_Metropolis(void);             /* 0x4adb00 */
extern void  uiClearPendingPauseControlsReturn_Metropolis(void);           /* 0x4adb08 */
extern void *uiGetPauseControlsReturnHandle_Metropolis(void);              /* 0x4adb10 */
extern void  uiQueueHandleInActiveGroupSlot_Metropolis(void *handle);      /* 0x4d5f50 */
extern void  uiResetMenuHandleState_Metropolis(void *handle);              /* 0x4d4ab0 */

extern unsigned char g_uiPauseControlsSuppress_Metropolis;  /* 0x242b2c */
extern unsigned char g_uiPauseControlsRecords_Metropolis[]; /* 0x225900, 1472-byte stride */
extern int           g_uiPauseControlsRecordIndex_Metropolis; /* 0x243dfc, gp-17220 */

/* --- used by the two label-patching routines below --------------------- */
extern void  vaWidgetSetText_Metropolis(int widgetId, const char *text);   /* 0x4d58e0 */
extern char *uiGetPreloadedImageMenuCellString_Metropolis(void *src,
                                                         int   listId,
                                                         int   row);       /* 0x4ac658 */
extern int   sprintfLike(char *dst, const char *format, ...);              /* 0x120048 */

/* The option table at 0x3b7c98.  Addressing is `base + row*48 + group*12`,
 * so it is six rows of four 12-byte records, one record per group.  Only
 * field +0 is ever read by the routines in this file.
 *
 * Field +8 is 1 or 2 in the image, and `uiBuildPauseControlsTextTables` below
 * settles what it means: the rows carrying 2 (rows 0 and 3) are exactly the
 * rows whose third text column gets a real message id, and the rows carrying
 * 1 get message id 0 there.  So +8 is the HIGHEST selectable index, not a
 * count.  That reading comes from the builder, not from any read of the field.
 */
typedef struct {
    int sel;      /* +0  index of the selected value; 0 everywhere at load
                   *     except row 3, which ships as 1 */
    int unused4;  /* +4  zero in the image, never touched here */
    int maxIndex; /* +8  highest selectable index; 1 or 2 */
} UiPauseControlsOption_Metropolis;

extern UiPauseControlsOption_Metropolis
             g_uiPauseControlsOptionState_Metropolis[6][4];  /* 0x3b7c98 */

/* TWO adjacent text tables, not one.  0x2b3148 is 0x2b3100 + 6*12, so it is
 * tempting to read them as one 18-row array entered at row 6 -- but
 * `uiBuildPauseControlsTextTables` re-materialises the base with a second
 * `lui`+`addiu` pair before filling the upper block, and every offset it would
 * have needed (72..212) fits the 16-bit displacement it already had.  A
 * compiler does not throw away a live base pointer to rebuild the same value.
 * Two symbols.
 */
extern const char *g_uiPauseControlsOptionText_Metropolis[6][3];   /* 0x2b3100 */
extern const char *g_uiPauseControlsBindingText_Metropolis[12][3]; /* 0x2b3148 */
extern int   g_uiPauseControlsOptionRowCount_Metropolis;     /* 0x243e00, gp-17216; 6 */

extern const char *vaUiMsgStringFunc_Metropolis(int messageId);            /* 0x45b988 */

/* The four gp-region text objects the builder plants in the binding table.
 * Bytes 0x16 and 0x17 are font glyph codes (22 and 23), not printable ASCII.
 */
extern char g_uiPauseControlsGlyphPairText_Metropolis[];  /* 0x243e68, "\x16 / \x17" */
extern char g_uiPauseControlsGlyph23Text_Metropolis[];    /* 0x243e20, "\x17" */
extern char g_uiPauseControlsCombo22Text_Metropolis[32];  /* 0x243e28, built below */
extern char g_uiPauseControlsCombo23Text_Metropolis[32];  /* 0x243e48, built below */

/* 0x248f10 / 0x248f00.  Names taken from `mission_pause_adapters.c`, which
 * already owns both.  `uiEnterPlayerPauseControlsMenu` below writes them as
 * `int[4]` indexed by group, which is what confirms the array reading the
 * unreachable block in `uiPatchPlayerPauseControlsOptionLabels` depends on.
 */
extern int g_pauseControlCurrentChoice_Metropolis[4];        /* 0x248f10 */
extern int g_pauseControlOriginalChoice_Metropolis[4];       /* 0x248f00 */

/* ==========================================================================
 * uiUpdatePlayerPauseControlsMenu_Metropolis  0x4ae188  324 bytes / 81 words
 * proposed: name retained == TSV_symbol 0x4ae188
 * contract: (void *menuHandle) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 81 of 81 words)
 *
 * `uiGetActiveGroupIndex` is called THREE times -- once to build the slot map,
 * once to feed `vaGetMissionDef`, once to feed `uiSetPlayerGroupRecordState5`.
 * Three identical no-argument calls; not folded.
 *
 * `def->[9524]` is loaded twice, either side of the `sw $6,460($4)` that writes
 * the mode, and the second load is what the division consumes.
 */
void uiUpdatePlayerPauseControlsMenu_Metropolis(void *menuHandle)
{
    void *def, *src;
    char *rec;
    int   group, slot, sel;

    slot  = 0;
    group = uiGetActiveGroupIndex_Metropolis();
    if      (group == 1) slot = 1;
    else if (group <  2) { /* slot stays 0 */ }
    else if (group == 2) slot = 2;
    else if (group == 3) slot = 3;

    def = vaGetMissionDef_Metropolis(uiGetActiveGroupIndex_Metropolis());
    *(int *)(*(char **)((char *)def + 9524) + 460) = 2;

    rec = *(char **)((char *)def + 9524);
    sel = *(int *)(rec + 452);
    /* Exact divide by 1472 via the inverse of 23; see the header. */
    g_uiPauseControlsRecordIndex_Metropolis =
        (int)(rec - (char *)g_uiPauseControlsRecords_Metropolis) / 1472;

    uiSetPlayerGroupRecordState5_Metropolis(uiGetActiveGroupIndex_Metropolis(), 10);

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiUpdatePreloadedImageMenu_Metropolis(src, sel);

    uiHandlePlayerPauseControlsInput_Metropolis(menuHandle);
    uiPatchPlayerPauseControlsOptionLabels_Metropolis();
    uiPopulatePauseControlsBindingText_Metropolis();
    uiMeasureAllPauseControlsBindingLabels_Metropolis();
    uiUpdatePauseControlsSensitivitySlider_Metropolis();

    /* Byte-for-byte the same tail as uiUpdatePlayerPauseVisualMenuCore. */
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
 * uiPatchPlayerPauseControlsOptionLabels_Metropolis  0x4af650  424 bytes / 106 words
 * proposed: name retained == TSV_symbol 0x4af650
 * contract: (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 106 of 106 words)
 *
 * ---------------------------------------------------------------------------
 * AN UNREACHABLE BLOCK GUARDED BY AN ARRAY'S OWN ADDRESS.
 *
 *     4af714:  bne   $16,$2,0x4af770     ; i != 2 -> generic path
 *     4af71c:  lui   $2,0x25
 *     4af720:  addiu $2,$2,-28912        ; $2 = 0x248f10  -- an ADDRESS
 *     4af724:  bnez  $2,0x4af770         ; ALWAYS TAKEN
 *
 * `lui`+`addiu` here builds an address, not a loaded value: there is no `lw`.
 * 0x248f10 is a fixed nonzero constant, so the branch at 0x4af724 is taken on
 * every execution and the block at 0x4af72c..0x4af768 is dead code.  It is
 * still in the image and must be transcribed, or the function will not match.
 *
 * The C that produces this is an array tested in boolean context -- the array
 * decays to its address, which is never null, and GCC 3.2.3 at -O2 does not
 * fold the test away.  When this was first written the object at 0x248f10 was
 * a guess; `uiEnterPlayerPauseControlsMenu` (0x4adcb8, later in this file)
 * settles it by indexing 0x248f10 as `int[4]` by group, and the cluster
 * already names it `g_pauseControlCurrentChoice_Metropolis`.  So the array
 * reading is confirmed and the unreachability follows from it.
 *
 * Two further oddities, both inside that dead block:
 *   - `movn $3,$2,$6` writes on NONZERO, so the column is `sel ? 0 : 1` --
 *     inverted with respect to every other use of `sel` in this file.
 *   - `$22` (= &state[2][group]) is computed in the loop *prologue*, before
 *     the loop is entered, even though only the dead block reads it.  GCC
 *     hoisted it; leave the address computation where it is.
 * ---------------------------------------------------------------------------
 *
 * The count at gp-17216 is 6, so `i` runs 0..5 and `i == 3` is skipped, which
 * leaves five rows actually patched.  Row 3 is also the one row that ships
 * with `sel == 1`; the two facts are consistent but neither proves the other.
 *
 * The constant 3 is hoisted into $23 while the constant 2 is rebuilt inside
 * the loop each iteration -- $2 is the loop-bound temp and is clobbered at
 * the bottom.  Asymmetric, and it is what the compiler emitted.
 */
void uiPatchPlayerPauseControlsOptionLabels_Metropolis(void)
{
    int   group, slot, i;
    void *src;
    char *cell;

    slot  = 0;
    group = uiGetActiveGroupIndex_Metropolis();
    if      (group == 1) slot = 1;
    else if (group <  2) { /* slot stays 0 */ }
    else if (group == 2) slot = 2;
    else if (group == 3) slot = 3;

    for (i = 0; i < g_uiPauseControlsOptionRowCount_Metropolis; i++) {
        if (i == 2 && g_pauseControlCurrentChoice_Metropolis) {
            /* UNREACHABLE -- see the header.  Present in the image. */
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, 2);
            sprintfLike(cell, "%s",
                g_uiPauseControlsOptionText_Metropolis[2][
                    g_uiPauseControlsOptionState_Metropolis[2][group].sel ? 0 : 1]);
        } else if (i != 3) {
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, i);
            sprintfLike(cell, "%s",
                g_uiPauseControlsOptionText_Metropolis[i][
                    g_uiPauseControlsOptionState_Metropolis[i][group].sel]);
        }
    }
}

/* ==========================================================================
 * uiPopulatePauseControlsBindingText_Metropolis  0x4af7f8  404 bytes / 101 words
 * proposed: name retained == TSV_symbol 0x4af7f8
 * contract: (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 101 of 101 words)
 *
 * ---------------------------------------------------------------------------
 * TWELVE STRAIGHT-LINE CALLS WHOSE ROW ORDER IS PERMUTED.
 *
 * Widget ids ascend by 4 from 0x54000a to 0x540036.  The table rows they read
 * do not ascend with them.  Byte offsets from the base, in call order, are:
 *
 *     0, 12, 24, 36, 48, 60, 120, 132, 96, 84, 72, 108
 *
 * -- rows 0,1,2,3,4,5,10,11,8,7,6,9.  The last six widgets are fed in a
 * scrambled order.  There is NO backward branch: twelve separate call sites,
 * not a loop.  Do not fold them, and do not "fix" the order.
 *
 * The permutation is confirmed independently: a twelve-entry row-to-widget
 * table sits at 0x243e70 in the image --
 *
 *     0x54000a 0x54000e 0x540012 0x540016 0x54001a 0x54001e
 *     0x540032 0x54002e 0x54002a 0x540036 0x540022 0x540026
 *
 * -- which is exactly the inverse of the call order here.  This function does
 * not read that table (it uses immediates), but the two agree, so the
 * scramble is the game's, not a transcription error.
 *
 * The column index is re-loaded from memory before every call, because
 * `vaWidgetSetText` may write through and GCC cannot prove otherwise.  Twelve
 * loads of the same address is correct output, not redundancy to clean up.
 *
 * Register-allocation artifacts worth leaving alone: the first address is
 * built as `addu $2,$2,$16` (index + base) and the other eleven as
 * `addu $3,$16,$3` (base + index); and the twelfth clobbers $16 itself
 * (`addu $16,$16,$3`) because the base is dead after it.
 * ---------------------------------------------------------------------------
 *
 * The scheme column comes from option row 0, which is why 0x4af650 patching
 * that row and this function reading it are two halves of one behaviour.
 */
void uiPopulatePauseControlsBindingText_Metropolis(void)
{
    int group = uiGetActiveGroupIndex_Metropolis();
    UiPauseControlsOption_Metropolis *opt =
        &g_uiPauseControlsOptionState_Metropolis[0][group];

    vaWidgetSetText_Metropolis(0x54000a, g_uiPauseControlsBindingText_Metropolis[ 0][opt->sel]);
    vaWidgetSetText_Metropolis(0x54000e, g_uiPauseControlsBindingText_Metropolis[ 1][opt->sel]);
    vaWidgetSetText_Metropolis(0x540012, g_uiPauseControlsBindingText_Metropolis[ 2][opt->sel]);
    vaWidgetSetText_Metropolis(0x540016, g_uiPauseControlsBindingText_Metropolis[ 3][opt->sel]);
    vaWidgetSetText_Metropolis(0x54001a, g_uiPauseControlsBindingText_Metropolis[ 4][opt->sel]);
    vaWidgetSetText_Metropolis(0x54001e, g_uiPauseControlsBindingText_Metropolis[ 5][opt->sel]);
    vaWidgetSetText_Metropolis(0x540022, g_uiPauseControlsBindingText_Metropolis[10][opt->sel]);
    vaWidgetSetText_Metropolis(0x540026, g_uiPauseControlsBindingText_Metropolis[11][opt->sel]);
    vaWidgetSetText_Metropolis(0x54002a, g_uiPauseControlsBindingText_Metropolis[ 8][opt->sel]);
    vaWidgetSetText_Metropolis(0x54002e, g_uiPauseControlsBindingText_Metropolis[ 7][opt->sel]);
    vaWidgetSetText_Metropolis(0x540032, g_uiPauseControlsBindingText_Metropolis[ 6][opt->sel]);
    vaWidgetSetText_Metropolis(0x540036, g_uiPauseControlsBindingText_Metropolis[ 9][opt->sel]);
}

/* ==========================================================================
 * uiBuildPauseControlsTextTables_Metropolis  0x4af990  748 bytes / 187 words
 * proposed: name retained == TSV_symbol 0x4af990
 * contract: (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 187 of 187 words)
 *
 * ---------------------------------------------------------------------------
 * THE STORES ARE COLUMN-MAJOR.
 *
 * Every store in this function is a plain `sw` at a constant displacement, so
 * the order is readable directly, and it is columns and not rows: the whole of
 * column 0 for every row, then column 1, then column 2.  Transcribing it
 * row-major builds the same table at runtime and a different function.
 * ---------------------------------------------------------------------------
 * TWO SEPARATE TABLES.
 *
 * The first block is based at 0x2b3100 and the second at 0x2b3148 -- and the
 * second base is rebuilt with a fresh `lui`+`addiu` pair:
 *
 *     4afac8:  lui   $16,0x2b
 *     4afad0:  sw    $2,12616($16)      ; 0x2b3148 + 0
 *     4afad8:  addiu $16,$16,12616
 *
 * If this were one 18-row array, $16 already held the base and every offset
 * the upper block needs (72..212) fits a 16-bit displacement.  Discarding a
 * live base pointer to rebuild the same value is not something the compiler
 * does.  See the declarations at the top of this file.
 * ---------------------------------------------------------------------------
 * A DELAY SLOT THAT STORES THE PREVIOUS CALL RESULT.
 *
 *     4afc08:  jal   0x45b988           ; $4 was set to 6174 at 4afc00
 *     4afc0c:  sw    $2,20($16)         ; DELAY SLOT: stores lookup(6475)
 *     4afc10:  sw    $2,56($16)         ; stores lookup(6174)
 *
 * The `sw` in the delay slot runs before the callee, so the $2 it writes is
 * the return of the PREVIOUS lookup, not of the call it sits under.  Reading
 * it as belonging to that call swaps two table entries.
 * ---------------------------------------------------------------------------
 *
 * Message id 0 is looked up in earnest for the third column of option rows 1,
 * 2, 4 and 5.  Those are exactly the rows whose state record carries 1 in
 * field +8, which is what fixes that field as the highest selectable index --
 * rows 0 and 3 carry 2 and get real ids there.  Note the call is still made:
 * the slot is filled with whatever `vaUiMsgStringFunc(0)` returns rather than
 * left null, so the id-0 lookups are not dead and must not be dropped.
 *
 * Binding row 2 is the one row given text objects instead of message ids in
 * all three columns, and row 3 gets one in its third column.  The two runtime
 * buffers are formatted between the two table blocks, in that position.
 */
void uiBuildPauseControlsTextTables_Metropolis(void)
{
    /* ---- option value text, column-major ---- */
    g_uiPauseControlsOptionText_Metropolis[0][0] = vaUiMsgStringFunc_Metropolis(4953);
    g_uiPauseControlsOptionText_Metropolis[1][0] = vaUiMsgStringFunc_Metropolis(402);
    g_uiPauseControlsOptionText_Metropolis[2][0] = vaUiMsgStringFunc_Metropolis(402);
    g_uiPauseControlsOptionText_Metropolis[3][0] = vaUiMsgStringFunc_Metropolis(571);
    g_uiPauseControlsOptionText_Metropolis[4][0] = vaUiMsgStringFunc_Metropolis(374);
    g_uiPauseControlsOptionText_Metropolis[5][0] = vaUiMsgStringFunc_Metropolis(374);

    g_uiPauseControlsOptionText_Metropolis[0][1] = vaUiMsgStringFunc_Metropolis(4951);
    g_uiPauseControlsOptionText_Metropolis[1][1] = vaUiMsgStringFunc_Metropolis(403);
    g_uiPauseControlsOptionText_Metropolis[2][1] = vaUiMsgStringFunc_Metropolis(403);
    g_uiPauseControlsOptionText_Metropolis[3][1] = vaUiMsgStringFunc_Metropolis(570);
    g_uiPauseControlsOptionText_Metropolis[4][1] = vaUiMsgStringFunc_Metropolis(373);
    g_uiPauseControlsOptionText_Metropolis[5][1] = vaUiMsgStringFunc_Metropolis(373);

    g_uiPauseControlsOptionText_Metropolis[0][2] = vaUiMsgStringFunc_Metropolis(4952);
    g_uiPauseControlsOptionText_Metropolis[1][2] = vaUiMsgStringFunc_Metropolis(0);
    g_uiPauseControlsOptionText_Metropolis[2][2] = vaUiMsgStringFunc_Metropolis(0);
    g_uiPauseControlsOptionText_Metropolis[3][2] = vaUiMsgStringFunc_Metropolis(569);
    g_uiPauseControlsOptionText_Metropolis[4][2] = vaUiMsgStringFunc_Metropolis(0);
    g_uiPauseControlsOptionText_Metropolis[5][2] = vaUiMsgStringFunc_Metropolis(0);

    /* ---- the two glyph-prefixed runtime strings ---- */
    sprintfLike(g_uiPauseControlsCombo22Text_Metropolis, "%c %s",
                22, vaUiMsgStringFunc_Metropolis(6182));
    sprintfLike(g_uiPauseControlsCombo23Text_Metropolis, "%c %s",
                23, vaUiMsgStringFunc_Metropolis(6173));

    /* ---- binding label text, column-major ---- */
    g_uiPauseControlsBindingText_Metropolis[ 0][0] = vaUiMsgStringFunc_Metropolis(6157);
    g_uiPauseControlsBindingText_Metropolis[ 1][0] = vaUiMsgStringFunc_Metropolis(6154);
    g_uiPauseControlsBindingText_Metropolis[ 2][0] = g_uiPauseControlsGlyphPairText_Metropolis;
    g_uiPauseControlsBindingText_Metropolis[ 3][0] = vaUiMsgStringFunc_Metropolis(6155);
    g_uiPauseControlsBindingText_Metropolis[ 4][0] = vaUiMsgStringFunc_Metropolis(6153);
    g_uiPauseControlsBindingText_Metropolis[ 5][0] = vaUiMsgStringFunc_Metropolis(6172);
    g_uiPauseControlsBindingText_Metropolis[ 6][0] = vaUiMsgStringFunc_Metropolis(6158);
    g_uiPauseControlsBindingText_Metropolis[ 7][0] = vaUiMsgStringFunc_Metropolis(6475);
    g_uiPauseControlsBindingText_Metropolis[ 8][0] = vaUiMsgStringFunc_Metropolis(6160);
    g_uiPauseControlsBindingText_Metropolis[ 9][0] = vaUiMsgStringFunc_Metropolis(6161);
    g_uiPauseControlsBindingText_Metropolis[10][0] = vaUiMsgStringFunc_Metropolis(6156);
    g_uiPauseControlsBindingText_Metropolis[11][0] = vaUiMsgStringFunc_Metropolis(2278);

    g_uiPauseControlsBindingText_Metropolis[ 0][1] = vaUiMsgStringFunc_Metropolis(6166);
    g_uiPauseControlsBindingText_Metropolis[ 1][1] = vaUiMsgStringFunc_Metropolis(6475);
    g_uiPauseControlsBindingText_Metropolis[ 2][1] = g_uiPauseControlsGlyph23Text_Metropolis;
    g_uiPauseControlsBindingText_Metropolis[ 3][1] = vaUiMsgStringFunc_Metropolis(6163);
    g_uiPauseControlsBindingText_Metropolis[ 4][1] = vaUiMsgStringFunc_Metropolis(6174);
    g_uiPauseControlsBindingText_Metropolis[ 5][1] = vaUiMsgStringFunc_Metropolis(6172);
    g_uiPauseControlsBindingText_Metropolis[ 6][1] = vaUiMsgStringFunc_Metropolis(6166);
    g_uiPauseControlsBindingText_Metropolis[ 7][1] = vaUiMsgStringFunc_Metropolis(6475);
    g_uiPauseControlsBindingText_Metropolis[ 8][1] = vaUiMsgStringFunc_Metropolis(6168);
    g_uiPauseControlsBindingText_Metropolis[ 9][1] = vaUiMsgStringFunc_Metropolis(6169);
    g_uiPauseControlsBindingText_Metropolis[10][1] = vaUiMsgStringFunc_Metropolis(6165);
    g_uiPauseControlsBindingText_Metropolis[11][1] = vaUiMsgStringFunc_Metropolis(2278);

    g_uiPauseControlsBindingText_Metropolis[ 0][2] = vaUiMsgStringFunc_Metropolis(6176);
    g_uiPauseControlsBindingText_Metropolis[ 1][2] = vaUiMsgStringFunc_Metropolis(6475);
    g_uiPauseControlsBindingText_Metropolis[ 2][2] = g_uiPauseControlsCombo22Text_Metropolis;
    g_uiPauseControlsBindingText_Metropolis[ 3][2] = g_uiPauseControlsCombo23Text_Metropolis;
    g_uiPauseControlsBindingText_Metropolis[ 4][2] = vaUiMsgStringFunc_Metropolis(6174);
    g_uiPauseControlsBindingText_Metropolis[ 5][2] = vaUiMsgStringFunc_Metropolis(6181);
    g_uiPauseControlsBindingText_Metropolis[ 6][2] = vaUiMsgStringFunc_Metropolis(6176);
    g_uiPauseControlsBindingText_Metropolis[ 7][2] = vaUiMsgStringFunc_Metropolis(6475);
    g_uiPauseControlsBindingText_Metropolis[ 8][2] = vaUiMsgStringFunc_Metropolis(6178);
    g_uiPauseControlsBindingText_Metropolis[ 9][2] = vaUiMsgStringFunc_Metropolis(6179);
    g_uiPauseControlsBindingText_Metropolis[10][2] = vaUiMsgStringFunc_Metropolis(6175);
    g_uiPauseControlsBindingText_Metropolis[11][2] = vaUiMsgStringFunc_Metropolis(2278);
}

/* --- the widget-spec walker and its vocabulary ------------------------- */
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

/* The 48-byte spec record this walker consumes.  Field names come from how
 * each field is used, not from any header.
 */
typedef struct {
    int   id;           /* +0   widget id; also the list terminator (0 ends it) */
    int   containerId;  /* +4   if nonzero, the widget is added to this container */
    int   kind;         /* +8   0..5, the switch selector; >=5 creates nothing */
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
 * uiBuildWidgetSpecListControls_Metropolis  0x4ae320  736 bytes / 184 words
 * proposed: name retained == TSV_symbol 0x4ae320
 * contract: (UiWidgetSpec_Metropolis *list) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 184 of 184 words)
 *
 * ---------------------------------------------------------------------------
 * THE ALIGNMENT VARIABLES ARE NOT RESET PER ITERATION.
 *
 * `$19` and `$18` are both seeded with 3 -- $18 at 0x4ae334 in the prologue,
 * $19 at 0x4ae350 in a delay slot -- and the loop back-edge at 0x4ae5d8 jumps
 * to 0x4ae358, which is PAST both.  Inside the loop each is only ever assigned
 * on a flag bit being set, so a spec whose `alignFlags` has neither bit
 * inherits the value the previous spec left behind.
 *
 * That is behaviour, not a transcription detail: the two variables belong
 * outside the loop, and hoisting them inside it (which reads more naturally)
 * changes what the game draws.  The seed of 3 is therefore only the value the
 * FIRST such spec sees.
 * ---------------------------------------------------------------------------
 * THE JUMP TABLE, read from the ELF at 0x39d610 -- note the address:
 * `lui $2,0x3a; addiu $2,$2,-10736` is 0x3a0000 - 0x29f0 = 0x39d610, NOT
 * 0x3ad610.  Six entries, all distinct, and this time case order DOES match
 * code order:
 *
 *     0 -> 0x4ae388  frame container
 *     1 -> 0x4ae3d4  3d2d
 *     2 -> 0x4ae400  rectangle
 *     3 -> 0x4ae428  3c
 *     4 -> 0x4ae454  drop-shadow text
 *     5 -> 0x4ae4a4  text area
 *
 * The guard is `sltiu $2,$3,6`, so `kind >= 6` skips the switch entirely and
 * still runs the whole tail -- alignment, frame flags and container attach are
 * applied to a widget that was never created.
 * ---------------------------------------------------------------------------
 * TWO BRANCH-LIKELY TEXT SELECTORS.
 *
 *     4ae45c:  beqzl $2,0x4ae46c
 *     4ae460:  lw    $2,36($16)      ; runs ONLY when the branch is taken
 *
 * `flags & 4` clear -> branch taken, delay slot runs, `$2` is the raw +36
 * field used as a pointer.  `flags & 4` set -> fall through, delay slot
 * annulled, `vaUiMsgStringFunc(+36)` supplies `$2`.  So the bit means "+36 is
 * a message id"; without it the field is already a `char *`.  Modelling the
 * `beqzl` as an ordinary branch makes the raw load unconditional and silently
 * discards the lookup result.
 *
 * The case-5 copy has a second wrinkle: `lw $6,12($16)` is emitted twice, at
 * 0x4ae4c0 in an unconditional branch's delay slot and again at 0x4ae4c4 as
 * the branch-likely target.  Both paths load the same field the same way.
 * Leave both.
 * ---------------------------------------------------------------------------
 *
 * The stride constant 48 is rebuilt three times (0x4ae5b8, 0x4ae5c4, 0x4ae5dc)
 * and once more at the loop head, and the index multiply is done twice per
 * iteration -- once for the loop guard, once to form `spec`. Ordinary output
 * for `for (i = 0; list[i].id; i++)` with `spec = &list[i]` inside.
 */
void uiBuildWidgetSpecListControls_Metropolis(UiWidgetSpec_Metropolis *list)
{
    UiWidgetSpec_Metropolis *spec;
    const char *text;
    int i;
    int hAlign = 3;   /* NOT reset per iteration -- see the header */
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

/* --- additional vocabulary for the enter path -------------------------- */
extern int   uiBuildPauseMenuChrome_Metropolis(int a, int b, int c, int d,
                                               int e, int f, int g, int h,
                                               float k, int i, const char *s,
                                               int j, int l, int m, int n); /* 0x4abbf8 -- returns int; result discarded here */
extern void  uiRefreshPauseControlsMissionDef_Metropolis(void);            /* 0x4af3b0 */
extern void  metropolisRecoveredDirectCall_004af3a8(void);                 /* 0x4af3a8 */
extern void  vaSetLayerInActiveGroup_Metropolis(int layer, int id);        /* 0x4d5ed0 */
extern void  vaWidgetSetFrameId_Metropolis(int id, float a, float b);      /* 0x4d5048 */
extern void  vaWidgetSetTextFontMode_Metropolis(int id, int mode);         /* 0x4d5b70 */
extern void *uiGetPlayerHudImageProvider_Metropolis(int slot);             /* 0x4a01b8 */
extern void  uiSetFrameWidgetDataSource_Metropolis(int id, void *src);     /* 0x4d61b8 */
extern void  vaAddThreeFramesToContainer_Metropolis(int c, int a,
                                                    int b, int d);         /* 0x4d63a0 */
extern void  vaWidgetSetColor_Metropolis(int id, unsigned int rgba);       /* 0x4d59c0 */
extern void  uiRenderPauseControlsBindingRows_Metropolis(void);            /* 0x4ae8a0 */

/* 0x243e04..0x243e18, six floats: 0.5872f, 0.05122f, 0.11024f, 0.8847f,
 * 0.44f, 0.028f.  Read as an array because the six loads are gp-relative at
 * consecutive word offsets, not because anything indexes it.
 */
extern float g_uiPauseControlsLayout_Metropolis[6];        /* 0x243e04 */

/* The spec list handed to uiBuildWidgetSpecListControls: three real 48-byte
 * records at 0x3b7bd8 followed by an all-zero record at 0x3b7c68, which is
 * the terminator the walker stops on.  The option table begins immediately
 * after at 0x3b7c98 -- adjacent, but the terminator is its own record and not
 * the option table's first word.
 */
extern UiWidgetSpec_Metropolis g_uiPauseControlsSpecs_Metropolis[];  /* 0x3b7bd8 */

/* 0x1a5990 is used here as a STRUCTURE BASE -- `lbu` at +164 past a
 * def-supplied byte offset.  The name is the one `pause_visual_menu.c`
 * already uses for this address in the same cluster.
 * `frame_and_engine_callbacks.c` declares it as a scalar
 * `int g_renderWideLayoutEnabled_Metropolis` instead, which cannot be
 * reconciled with either the +12/+16 float reads in
 * `uiUpdatePauseVisualSliders` or the +164 byte read here.  Two readings of
 * one address; recorded, not resolved, and nothing outside `ui` renamed.
 */
extern unsigned char g_renderSettings_Metropolis[];        /* 0x1a5990 */

/* ==========================================================================
 * uiEnterPlayerPauseControlsMenu_Metropolis  0x4adcb8  1232 bytes / 308 words
 * proposed: name retained == TSV_symbol 0x4adcb8
 * contract: (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 308 of 308 words)
 *
 * ---------------------------------------------------------------------------
 * THE SCHEME-TO-SELECTION MAP SWAPS 1 AND 2.
 *
 * The same byte is decoded twice, once at the top of the function and once at
 * the bottom, from the same place.  The second decode writes both the choice
 * array and option row 0:
 *
 *     scheme 0 -> choice[group] = 0,  optionState[0][group].sel = 0
 *     scheme 1 -> choice[group] = 1,  optionState[0][group].sel = 2
 *     scheme 2 -> choice[group] = 2,  optionState[0][group].sel = 1
 *
 * The 1 and 2 cases are crossed.  Nothing in the listing suggests a mistake in
 * reading it: the `addiu $4,$0,2` that supplies the value for scheme 1 sits in
 * the delay slot at 0x4ae12c, and scheme 2 reaches 0x4ae144 with $4 still
 * holding the 1 loaded back at 0x4ae0bc.  Transcribe the crossing; it is
 * exactly the shape that gets "corrected" by someone tidying up.
 *
 * A scheme byte outside 0..2 falls through to 0x4ae148 and writes neither
 * array, leaving both at whatever the top-of-function decode left.
 * ---------------------------------------------------------------------------
 * FOUR FP REGISTERS, TWO CONSTANTS.
 *
 * 0x3b656042 (0.0035f) is materialised into $f23 at 0x4adcf0 and AGAIN into
 * $f21 at 0x4add84; 0x3bc49ba6 (0.006f) into $f24 at 0x4add00 and again into
 * $f20 at 0x4adda4.  Both pairs stay live to the end: $f21/$f20 feed the
 * `vaWidgetSetFrameId` call and the two `vaCreateWidget3c` calls, while
 * $f23/$f24 are doubled in place (`add.s $f1,$f23,$f23`) for the rectangle.
 * Two source constants that happen to be equal, not one CSE failure -- and
 * the doubling is `x + x`, not `2.0f * x`.
 *
 * 3.0f is built as `addiu $2,$0,3` + `mtc1` + `cvt.s.w`, the int-through-FPU
 * idiom, rather than loaded from .rodata.  The source expression converts an
 * integer; it does not name a float literal.
 * ---------------------------------------------------------------------------
 *
 * The twelve `vaWidgetSetTextFontMode` calls run in ASCENDING widget order
 * here (0x54000a..0x540036 by 4), unlike `uiPopulatePauseControlsBindingText`,
 * which feeds the same twelve ids in a permuted order.  Same ids, different
 * order, in the same file: neither is a typo for the other.
 *
 * The argument marked `k` below is the 0.0f in $f12 at the
 * `uiBuildPauseMenuChrome` call.  On this ABI FP arguments occupy $f12..$f19
 * alongside eight integer arguments in $4..$11, so the listing does NOT pin
 * where the float sits in the parameter list -- only that there is one.  Its
 * position here is a guess; the fourteen integer arguments are not.
 */
void uiEnterPlayerPauseControlsMenu_Metropolis(void)
{
    void *def;
    int   group, scheme;

    group = uiGetActiveGroupIndex_Metropolis();
    def   = vaGetMissionDef_Metropolis(group);

    scheme = g_renderSettings_Metropolis[*(int *)((char *)def + 9540) + 164];
    if (scheme == 2 || scheme == 1)
        g_pauseControlCurrentChoice_Metropolis[group] = scheme;
    else
        g_pauseControlCurrentChoice_Metropolis[group] = 0;

    g_pauseControlOriginalChoice_Metropolis[group] =
        g_pauseControlCurrentChoice_Metropolis[group];

    uiBuildPauseControlsTextTables_Metropolis();
    uiRefreshPauseControlsMissionDef_Metropolis();
    metropolisRecoveredDirectCall_004af3a8();

    uiBuildPauseMenuChrome_Metropolis(16, 0xd000b, 0xd0000, 0xd0001,
                                      0xd0002, 0xd0003, 0xd0004, 0xd0005,
                                      0.0f,
                                      0xd0008,
                                      vaUiMsgStringFunc_Metropolis(274),
                                      0xd0006, 255, 0xd0007, 3285);

    uiBuildWidgetSpecListControls_Metropolis(g_uiPauseControlsSpecs_Metropolis);

    vaSetLayerInActiveGroup_Metropolis(17, 0x540000);
    vaWidgetSetFrameId_Metropolis(0x540002, 0.0035f, 0.006f);

    vaWidgetSetTextFontMode_Metropolis(0x54000a, 1);
    vaWidgetSetTextFontMode_Metropolis(0x54000e, 1);
    vaWidgetSetTextFontMode_Metropolis(0x540012, 1);
    vaWidgetSetTextFontMode_Metropolis(0x540016, 1);
    vaWidgetSetTextFontMode_Metropolis(0x54001a, 1);
    vaWidgetSetTextFontMode_Metropolis(0x54001e, 1);
    vaWidgetSetTextFontMode_Metropolis(0x540022, 1);
    vaWidgetSetTextFontMode_Metropolis(0x540026, 1);
    vaWidgetSetTextFontMode_Metropolis(0x54002a, 1);
    vaWidgetSetTextFontMode_Metropolis(0x54002e, 1);
    vaWidgetSetTextFontMode_Metropolis(0x540032, 1);
    vaWidgetSetTextFontMode_Metropolis(0x540036, 1);

    uiSetFrameWidgetDataSource_Metropolis(
        0x540003, uiGetPlayerHudImageProvider_Metropolis(0));

    uiRenderPauseControlsBindingRows_Metropolis();

    vaCreateWidgetFrameContainer_Metropolis(0x54003a);

    vaCreateWidget3c_Metropolis(
        0x54003d, 0x706ec8ff,
        g_uiPauseControlsLayout_Metropolis[2] + g_uiPauseControlsLayout_Metropolis[4],
        g_uiPauseControlsLayout_Metropolis[0] + g_uiPauseControlsLayout_Metropolis[1] * 3.0f,
        0.01953f, 0.04086f,
        0.0035f, 0.006f);

    vaCreateWidget3c_Metropolis(
        0x54003c, 0x332299de,
        ((g_uiPauseControlsLayout_Metropolis[2] + g_uiPauseControlsLayout_Metropolis[4])
         + g_uiPauseControlsLayout_Metropolis[3]) * 0.5f,
        g_uiPauseControlsLayout_Metropolis[0] + g_uiPauseControlsLayout_Metropolis[1] * 3.0f,
        g_uiPauseControlsLayout_Metropolis[3]
         - (g_uiPauseControlsLayout_Metropolis[2] + g_uiPauseControlsLayout_Metropolis[4]),
        g_uiPauseControlsLayout_Metropolis[5],
        0.0035f, 0.006f);

    vaCreateWidgetRectangle_Metropolis(
        0x54003b, 0x332299de, 0,
        (g_uiPauseControlsLayout_Metropolis[2] + g_uiPauseControlsLayout_Metropolis[4])
         + 0.0035f,
        g_uiPauseControlsLayout_Metropolis[0] + g_uiPauseControlsLayout_Metropolis[1] * 3.0f,
        (g_uiPauseControlsLayout_Metropolis[3]
         - (g_uiPauseControlsLayout_Metropolis[2] + g_uiPauseControlsLayout_Metropolis[4]))
         - (0.0035f + 0.0035f),
        g_uiPauseControlsLayout_Metropolis[5] - (0.006f + 0.006f));

    vaWidgetSetAlignmentFlags_Metropolis(0x54003b, 1, 3);
    vaAddThreeFramesToContainer_Metropolis(0x54003a, 0x54003b, 0x54003c, 0x54003d);
    vaAddFrameToContainer_Metropolis(0x540000, 0x54003a);
    vaWidgetSetColor_Metropolis(0x54003c, 0x331465b7u);
    vaWidgetSetColor_Metropolis(0x54003b, 0x60000000u);

    /* Second decode of the same byte -- see the header for the 1/2 crossing. */
    scheme = g_renderSettings_Metropolis[*(int *)((char *)def + 9540) + 164];
    if (scheme == 1) {
        g_pauseControlCurrentChoice_Metropolis[group] = 1;
        g_uiPauseControlsOptionState_Metropolis[0][group].sel = 2;
    } else if (scheme == 2) {
        g_pauseControlCurrentChoice_Metropolis[group] = 2;
        g_uiPauseControlsOptionState_Metropolis[0][group].sel = 1;
    } else if (scheme == 0) {
        g_pauseControlCurrentChoice_Metropolis[group] = 0;
        g_uiPauseControlsOptionState_Metropolis[0][group].sel = 0;
    }

    uiPatchPlayerPauseControlsOptionLabels_Metropolis();
    uiMeasureAllPauseControlsBindingLabels_Metropolis();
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
extern void  uiSetPreloadedImageMenuCellScale_Metropolis(void *src, int list,
                                int row, float sx, float sy);               /* 0x4ad5f8 */
extern void  vaFontSet_Metropolis(int font);                                /* 0x4534e8 */
extern int   vaGetTextWidthFunc_Metropolis(const char *text, int len,
                                           float scale);                    /* 0x4538e0 */
extern void *memsetLike(void *dst, int c, int n);      /* 0x11d534, unnamed in the TSV */

extern int *g_activeCameraCount;   /* pointer at 0x2412a0 -- cluster-owned name */

/* The 84-byte descriptor this function builds on the stack and hands to
 * `uiConfigurePreloadedImageMenuSource` twice.  Field names are from use.
 */
typedef struct {
    int   flags;      /* +0   512 */
    int   scratch;    /* +4   the uiGetPlayerPauseMenuScratch return */
    int   c;          /* +8   20 */
    int   d;          /* +12  5 */
    int   rows;       /* +16  5, read back for uiFitPreloadedImageMenuColumns */
    int   cols;       /* +20  2, likewise */
    float scale;      /* +24 */
    float x0, y0;     /* +28 +32 */
    float x1, y1;     /* +36 +40 */
    float sx, sy;     /* +44 +48 */
    float w,  h;      /* +52 +56 */
    int   pad[6];     /* +60..+80, all zeroed */
} UiPreloadedImageMenuDesc_Metropolis;

/* ==========================================================================
 * uiRenderPauseControlsBindingRows_Metropolis  0x4ae8a0  2824 bytes / 706 words
 * proposed: name retained == TSV_symbol 0x4ae8a0
 * contract: (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 706 of 706 words)
 *
 * ---------------------------------------------------------------------------
 * PREDICTION MISSED, RECORDED AS SUCH.
 *
 * The handoff note for this function predicted it would READ the twelve-entry
 * row-to-widget table at 0x243e70 that `uiPopulatePauseControlsBindingText`
 * spells out as immediates.  It does not.  0x243e70 is never touched here.
 * This function fills menu CELL STRINGS through
 * `uiGetPreloadedImageMenuCellString` + `sprintfLike`, and never names a
 * widget id at all.  Whoever consumes 0x243e70 is still unidentified.
 * ---------------------------------------------------------------------------
 * TWO NEAR-IDENTICAL BLOCKS THAT DIFFER IN EXACTLY TWO PLACES.
 *
 * The body is a first page (always built) and a second page (built only when
 * `*g_activeCameraCount >= 2`).  The two call sequences look interchangeable
 * and are not.  Every difference, in full:
 *
 *   uiSetPreloadedImageMenuHighlightLayout, argument 3 (`$f12`):
 *       page 1  `mov.s $f12,$f23`   -- the view-dependent value
 *       page 2  0x3f000000 = 0.5f   -- a literal
 *   uiSetPreloadedImageMenuHighlightLayout, argument 5 (`$f14`):
 *       page 1  0x3d3851ec = 0.045f
 *       page 2  0x3db851ec = 0.09f
 *
 * Everything else -- the scroll-tick layout, the root layout, both column
 * alignments, both visibility calls, and all ten message ids -- is identical.
 * Two constants apart in 2824 bytes.  This is the case the standing rule is
 * for: **never extrapolate near-identical blocks.**  Copying page 1 into page
 * 2 and adjusting what looks different would have produced working-looking
 * code with the wrong highlight geometry on split screen.
 * ---------------------------------------------------------------------------
 * A REGISTER THAT MEANS TWO DIFFERENT THINGS TWENTY-SEVEN INSTRUCTIONS APART.
 *
 *     4ae9fc:  addiu $2,$0,512
 *     4aea10:  sw    $2,0($29)        ; desc.flags = 512
 *     4aea24:  jal   0x4a80a0         ; $2 is now the RETURN VALUE
 *     4aea7c:  sw    $2,4($29)        ; desc.scratch = that return, NOT 512
 *
 * Both stores read `$2`.  Carrying the 512 forward to the second store is the
 * obvious misreading and gives a descriptor with a constant where a handle
 * belongs.
 * ---------------------------------------------------------------------------
 * AN UNCONDITIONAL STORE THAT LOOKS CONDITIONAL.
 *
 *     4aeec4:  bc1f  0x4aeed0
 *     4aeec8:  swc1  $f1,-17196($28)   ; DELAY SLOT of an ORDINARY branch
 *     4aeecc:  swc1  $f2,112($29)      ; the actual conditional store
 *
 * `bc1f` is not `bc1fl`, so its delay slot always executes: the write of 0.53f
 * to layout[4] happens on both paths, and only the clamp to 1.0f is guarded.
 * ---------------------------------------------------------------------------
 * A `beqzl` WHOSE TARGET IS ITS OWN FALL-THROUGH.
 *
 *     4af220:  beqzl $2,0x4af228
 *     4af224:  add.s $f20,$f20,$f20
 *     4af228:  ...
 *
 * The standing finding, met again: this is a conditional execute, not a
 * branch.  It exists solely to gate its delay slot.  Note the test re-loads
 * the count through `g_activeCameraCount`, and this code is reachable only
 * when the earlier test already found the count >= 2 -- so it can only come
 * out false if one of the many intervening calls changed the count.  The
 * compiler could not prove otherwise, which is why the test is here.
 * Transcribed as the real `if` it is.
 * ---------------------------------------------------------------------------
 *
 * The viewport constants are chosen from the camera count and the group:
 *
 *     count 1      f21 = 0.5f,  f22 = 0.7276f, f23 = 0.5f
 *     count 2      f21 = 0.0f,  f22 = 10.0f,   f23 = 1.0f for group 1 else 0.5f
 *     count >= 3   f21 = 0.0f,  f22 = 10.0f,   f23 = 1.5f for groups 1 and 3,
 *                                              0.5f for groups 0 and 2
 *
 * 0.7276f is bit-for-bit the `h` field of spec 2 in the spec list at 0x3b7bd8.
 *
 * The group-to-slot map at the top uses a `beql` for its case 3 -- the same
 * five-way shape the other menus in this file spell with ordinary branches.
 * Same source, different schedule; do not normalise them to each other.
 *
 * This function WRITES `g_uiPauseControlsLayout_Metropolis[0]`, `[1]` and
 * `[4]`.  Its caller `uiEnterPlayerPauseControlsMenu` reads all six afterwards
 * to place the chrome widgets, so the call order there is load-bearing.
 *
 * Four registers hold 0x240000 at once ($17/$18 advanced to the two format
 * strings, $19/$22/$23/$30 keeping the raw base to re-derive them after calls
 * clobber the working copies).  Page 2's `"  "` fill reaches the same address
 * through $30 where page 1 used $19.
 */
void uiRenderPauseControlsBindingRows_Metropolis(void)
{
    UiPreloadedImageMenuDesc_Metropolis desc;
    float fit[2];
    float rowScale;
    float viewA, viewB, viewC, scaleY;
    void *src;
    char *cell;
    int   group, slot, count, i, maxWidth, w;

    slot  = 0;
    group = uiGetActiveGroupIndex_Metropolis();
    if      (group == 1) slot = 1;
    else if (group <  2) { /* slot stays 0 */ }
    else if (group == 2) slot = 2;
    else if (group == 3) slot = 3;

    group = uiGetActiveGroupIndex_Metropolis();
    count = *g_activeCameraCount;

    viewA = 0.5f;
    viewB = 0.7276f;   /* 0x3f3a469d */
    viewC = 0.5f;
    if (count >= 3) {
        viewA = 0.0f;
        viewB = 10.0f;
        if      (group == 1) viewC = 1.5f;
        else if (group == 0) viewC = 0.5f;
        else if (group == 2) viewC = 0.5f;
        else if (group == 3) viewC = 1.5f;
    } else if (count >= 2) {
        viewA = 0.0f;
        viewB = 10.0f;
        if (group == 1) viewC = 1.0f;
    }

    g_uiPauseControlsLayout_Metropolis[1] = 0.1394f;   /* 0x3e0ed784 */
    g_uiPauseControlsLayout_Metropolis[0] = 0.2209f;   /* 0x3e6250f8 */

    desc.flags   = 512;
    desc.scratch = uiGetPlayerPauseMenuScratch_Metropolis();   /* NOT 512 */
    desc.c       = 20;
    desc.d       = 5;
    desc.rows    = 5;
    desc.cols    = 2;
    desc.scale   = 1.0f;
    desc.x0      = g_uiPauseControlsLayout_Metropolis[0];
    desc.y0      = g_uiPauseControlsLayout_Metropolis[1];
    desc.x1      = g_uiPauseControlsLayout_Metropolis[2];
    desc.y1      = g_uiPauseControlsLayout_Metropolis[3];
    desc.sx      = 1.0f;
    desc.sy      = 1.0f;
    desc.w       = g_uiPauseControlsLayout_Metropolis[4];
    desc.h       = (g_uiPauseControlsLayout_Metropolis[3]
                    - g_uiPauseControlsLayout_Metropolis[2])
                   - g_uiPauseControlsLayout_Metropolis[4];
    desc.pad[0] = 0; desc.pad[1] = 0; desc.pad[2] = 0;
    desc.pad[3] = 0; desc.pad[4] = 0; desc.pad[5] = 0;

    /* ---- page 1 ---------------------------------------------------- */
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiConfigurePreloadedImageMenuSource_Metropolis(src, &desc);

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuHighlightLayout_Metropolis(src, 0,
        viewC,      /* page 2 uses a literal 0.5f here */
        0.81550f,   /* 0x3f50c500 */
        0.045f,     /* 0x3d3851ec -- page 2 uses 0.09f */
        0.0425f,    /* 0x3d2e147b */
        0.35f);     /* 0x3eb33333 */

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuScrollTickLayout_Metropolis(src, 1,
        0.023f, 0.00666f, 0.03f);

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuRootLayout_Metropolis(src, viewC, viewA, 0.81550f, viewB);

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiAlignPreloadedImageMenuColumns_Metropolis(src, 0, 1, 3);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiAlignPreloadedImageMenuColumns_Metropolis(src, 1, 2, 3);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuColumnVisible_Metropolis(src, 0, 1);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuColumnVisible_Metropolis(src, 1, 1);

    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, 0);
    sprintfLike(cell, "%s", vaUiMsgStringFunc_Metropolis(5603));
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, 1);
    sprintfLike(cell, "%s:", vaUiMsgStringFunc_Metropolis(401));
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, 2);
    sprintfLike(cell, "%s:", vaUiMsgStringFunc_Metropolis(400));
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, 3);
    sprintfLike(cell, "%s:", vaUiMsgStringFunc_Metropolis(572));
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, 4);
    sprintfLike(cell, "%s:", vaUiMsgStringFunc_Metropolis(399));

    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, 0);
    sprintfLike(cell, "%s", vaUiMsgStringFunc_Metropolis(4953));
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, 1);
    sprintfLike(cell, "%s", vaUiMsgStringFunc_Metropolis(402));
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, 2);
    sprintfLike(cell, "%s", vaUiMsgStringFunc_Metropolis(402));
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, 3);
    sprintfLike(cell, "  ");   /* TWO arguments -- 0x243ec0 is two spaces */
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, 4);
    sprintfLike(cell, "%s", vaUiMsgStringFunc_Metropolis(374));

    if (*g_activeCameraCount < 2)
        return;

    /* ---- page 2 ---------------------------------------------------- */
    rowScale = 1.0f;   /* stored from $f20, the same register that seeded desc.scale */
    memsetLike(fit, 0, 8);
    vaFontSet_Metropolis(1);

    maxWidth = 0;
    for (i = 0; i < 3; i++) {
        w = vaGetTextWidthFunc_Metropolis(
                g_uiPauseControlsOptionText_Metropolis[0][i], -1, 1.0f);
        if (maxWidth < w) {
            maxWidth = w;
            src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
            cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, 0);
            sprintfLike(cell, "%s", g_uiPauseControlsOptionText_Metropolis[0][i]);
        }
    }

    uiFitPreloadedImageMenuColumns_Metropolis(desc.rows, desc.cols,
        &rowScale, fit,
        g_uiPauseControlsLayout_Metropolis[3] - g_uiPauseControlsLayout_Metropolis[2]);

    /* Unconditional: it rides the delay slot of an ordinary bc1f. */
    g_uiPauseControlsLayout_Metropolis[4] = 0.53f;   /* 0x3f07ae14 */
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
        0.5f,       /* LITERAL here; page 1 passes viewC */
        0.81550f,
        0.09f,      /* 0x3db851ec; page 1 passes 0.045f */
        0.0425f,
        0.35f);

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuScrollTickLayout_Metropolis(src, 1,
        0.023f, 0.00666f, 0.03f);

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuRootLayout_Metropolis(src, viewC, viewA, 0.81550f, viewB);

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiAlignPreloadedImageMenuColumns_Metropolis(src, 0, 1, 3);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiAlignPreloadedImageMenuColumns_Metropolis(src, 1, 2, 3);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuColumnVisible_Metropolis(src, 0, 1);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuColumnVisible_Metropolis(src, 1, 1);

    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, 0);
    sprintfLike(cell, "%s", vaUiMsgStringFunc_Metropolis(5603));
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, 1);
    sprintfLike(cell, "%s:", vaUiMsgStringFunc_Metropolis(401));
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, 2);
    sprintfLike(cell, "%s:", vaUiMsgStringFunc_Metropolis(400));
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, 3);
    sprintfLike(cell, "%s:", vaUiMsgStringFunc_Metropolis(572));
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 0, 4);
    sprintfLike(cell, "%s:", vaUiMsgStringFunc_Metropolis(399));

    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, 0);
    sprintfLike(cell, "%s", vaUiMsgStringFunc_Metropolis(4953));
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, 1);
    sprintfLike(cell, "%s", vaUiMsgStringFunc_Metropolis(402));
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, 2);
    sprintfLike(cell, "%s", vaUiMsgStringFunc_Metropolis(402));
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, 3);
    sprintfLike(cell, "  ");
    src  = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    cell = uiGetPreloadedImageMenuCellString_Metropolis(src, 1, 4);
    sprintfLike(cell, "%s", vaUiMsgStringFunc_Metropolis(374));

    /* beqzl onto its own fall-through -- a conditional execute. */
    if (*g_activeCameraCount >= 2)
        scaleY = scaleY + scaleY;

    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuCellScale_Metropolis(src, 0, 1, rowScale, scaleY);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuCellScale_Metropolis(src, 0, 2, rowScale, scaleY);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuCellScale_Metropolis(src, 0, 3, rowScale, scaleY);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuCellScale_Metropolis(src, 0, 4, rowScale, scaleY);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuCellScale_Metropolis(src, 0, 5, rowScale, scaleY);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuCellScale_Metropolis(src, 1, 1, rowScale, scaleY);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuCellScale_Metropolis(src, 1, 2, rowScale, scaleY);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuCellScale_Metropolis(src, 1, 3, rowScale, scaleY);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuCellScale_Metropolis(src, 1, 4, rowScale, scaleY);
    src = vaGetPreLoadedImageBufferSource_Metropolis(slot);
    uiSetPreloadedImageMenuCellScale_Metropolis(src, 1, 5, rowScale, scaleY);
}
