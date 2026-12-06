/* Popup message pipeline: begin-popup setup
 * (Task 17, semantic reconstruction -- not linked).
 *
 * ---------------------------------------------------------------------------
 * THE SAME CONSTANT, 0x8066ccff, IS BUILT TWO DIFFERENT WAYS IN THIS CLUSTER.
 *
 * Every `vaWidgetSetColor` call in the widget HUDs builds it as
 *
 *     lui $5,0x8066 / ori $5,$5,0xccff
 *
 * which sign-extends to 0xFFFFFFFF8066CCFF but is harmless because the callee
 * only consumes the low 32 bits.  Here, feeding `fontPrintWindowScaled`, the
 * very same value is built the long way:
 *
 *     dli  $5,0x8066
 *     dsll $5,$5,0x10
 *     ori  $5,$5,0xccff        ; exactly 0x000000008066CCFF
 *
 * and `0x80000000` in `$10` likewise.  **The addressing tells you the parameter
 * width.**  A 32-bit colour parameter gets `lui`+`ori`; a 64-bit one gets
 * `dli`+`dsll`+`ori`.  Transcribing both as a plain `0x8066ccff` literal is
 * correct for the C, but the two call sites are not interchangeable and a
 * byte-exact pass must not normalise them.
 *
 * ---------------------------------------------------------------------------
 * `state[+20]` IS WRITTEN THREE TIMES AND THE FIRST WRITE IS ALWAYS DEAD.
 *
 *     45bc00:  sw $5,20($16)     ; size-table entry
 *     45bc48:  sw $2,20($16)     ; screenHeight - 60      -- delay slot, ALWAYS
 *     45bc54:  sw $2,20($16)     ; screenHeight - (h+12)  -- conditional
 *
 * The size-table store is unconditionally overwritten twelve instructions later
 * because the second store sits in the delay slot of an ordinary branch.  It is
 * a genuine dead store in retail, not a transcription artefact -- keep it.
 *
 * ---------------------------------------------------------------------------
 * THE WINDOW GEOMETRY HAS THREE SOURCES AND ONE ARGUMENT APPEARS TWICE.
 *
 * `fontSetWindow` takes eight register arguments plus one on the stack (the
 * R5900 ABI passes $4..$11).  The values come from:
 *
 *     playerCount == 2   seven consecutive words from 0x242bf8
 *     playerCount == 4   seven consecutive words from 0x242c14
 *     otherwise          literals 240/480/44/360/16 plus two `$gp` words
 *                        biased by +256 and +468
 *
 * and in all three cases `$5` is finally overwritten with `$9`, so the first
 * and sixth arguments are the same value.  In the default arm that makes
 * `*(0x242bf4)` reachable only through the `+468` bias -- the word itself is
 * never passed.
 * ---------------------------------------------------------------------------
 */
#include "uya_overlay_types.h"

extern void soundPlayGlobalDefinition_Metropolis(int a, int b, int c);     /* 0x4b7a18 */
extern void fontSetWindow_Metropolis(void *win, int a, int b, int c, int d,
                                     int e, int f, int g, int h);          /* 0x456738 */
extern void vaFontSet_Metropolis(int font);                                /* 0x4534e8 */
extern void *vaGetEffectTex_Metropolis(int which);                         /* 0x44afb8 */
extern void fontPrintWindowScaled_Metropolis(void *win, unsigned long color,
                                             const char *text, int a, void *tex,
                                             void *ctx, unsigned long flags,
                                             float scale);                 /* 0x456840 */
extern int  strlenLike(const char *s);                                     /* 0x120884 */

extern int  *g_uiPlayerCountPtr_Metropolis;              /* 0x2412a0 -- a POINTER to the count */
extern int   g_screenHeight_Metropolis;                  /* 0x240484 */

/* 0x1a5990 is a settings block; other clusters reach it at +164 and +173. */
extern unsigned char g_renderSettings_Metropolis[];      /* 0x1a5990 */

extern void         *g_uiMsgTable_Metropolis;            /* 0x248340 -- 16-byte entries */
extern void         *g_uiPopupFontContext_Metropolis;    /* 0x2415cc */
extern unsigned char g_uiPopupState_Metropolis[];        /* 0x3b61e0 */

extern int g_uiPopupWinOriginA_Metropolis;               /* 0x242bf0, gp-21840 */
extern int g_uiPopupWinOriginB_Metropolis;               /* 0x242bf4, gp-21836 */
extern int g_uiPopupWinTwoPlayer_Metropolis[7];          /* 0x242bf8 */
extern int g_uiPopupWinFourPlayer_Metropolis[7];         /* 0x242c14 */
extern int g_uiPopupSizeTable_Metropolis[];              /* 0x242c30, gp-21776 */

#define POPUP_ACTIVE   (*(int *)(g_uiPopupState_Metropolis +  0))
#define POPUP_PHASE    (*(int *)(g_uiPopupState_Metropolis +  4))
#define POPUP_HALFW    (*(int *)(g_uiPopupState_Metropolis +  8))
#define POPUP_HALFH    (*(int *)(g_uiPopupState_Metropolis + 12))
#define POPUP_ORIGIN   (*(int *)(g_uiPopupState_Metropolis + 16))
#define POPUP_TOP      (*(int *)(g_uiPopupState_Metropolis + 20))
#define POPUP_PAD_A    (*(int *)(g_uiPopupState_Metropolis + 24))
#define POPUP_PAD_B    (*(int *)(g_uiPopupState_Metropolis + 28))
#define POPUP_MSGINDEX (*(int *)(g_uiPopupState_Metropolis + 32))
#define POPUP_PENDING  (*(int *)(g_uiPopupState_Metropolis + 36))
#define POPUP_SLOT     (*(int *)(g_uiPopupState_Metropolis + 40))
#define POPUP_ARMED    (*(int *)(g_uiPopupState_Metropolis + 48))
#define POPUP_ARMTIMER (*(int *)(g_uiPopupState_Metropolis + 52))
#define POPUP_QUEUED   (*(short *)(g_uiPopupState_Metropolis + 56))
#define POPUP_REPEATS  (*(short *)(g_uiPopupState_Metropolis + 58))
#define POPUP_DELAY    ((int *)(g_uiPopupState_Metropolis + 60))
#define POPUP_TEXTW    (*(int *)(g_uiPopupState_Metropolis + 72))

/* --- additionally used by uiMsgUpdatePopupState ------------------------- */
extern int  vaFastDecTimeInt_Metropolis(int *timer);                       /* 0x451b78 */
extern int  uiMsgFindEntryIndex_Metropolis(int id);                        /* 0x45b918 */
extern void uiMsgRememberRecentId_Metropolis(int id);                      /* 0x45cc00 */
extern void uiMsgStorePopupSlotRecord_Metropolis(int a, int b, int c, int d,
                                                 int e, int f, int g);     /* 0x47fdc0 */

/* `g_currentGlobalMode` is the established spelling; see the header for why
 * this site reads as a local player index instead.  Recorded, not renamed. */
extern int            g_currentGlobalMode_Metropolis;    /* 0x24145c */
extern int            g_cameraGlobalDisable_Metropolis;  /* 0x2412a8 */
extern unsigned char *g_cameraInputState_Metropolis;     /* 0x2412e4 -- pointer */
extern unsigned int   g_uiMsgClock_Metropolis;           /* 0x240508 */
extern unsigned char  g_uiMsgSlotRecords_Metropolis[];   /* 0x200628, 12 bytes per slot */
extern int            g_uiMsgIdAllowTable_Metropolis[];  /* 0x1f31c8 */

/* 0x2257e0 carries two different names in this tree -- see the header. */
extern unsigned char  g_uiMsgTrackRecord_Metropolis[];   /* 0x2257e0 */

#define SLOT_SHOWS(s) (*(unsigned short *)(g_uiMsgSlotRecords_Metropolis + (s) * 12 + 0))
#define SLOT_STAMP(s) (*(unsigned int   *)(g_uiMsgSlotRecords_Metropolis + (s) * 12 + 4))
#define SLOT_SEEN(s)  (*(unsigned int   *)(g_uiMsgSlotRecords_Metropolis + (s) * 12 + 8))

#define POPUP_SLIDE      (*(int *)(g_uiPopupState_Metropolis + 64))
#define POPUP_SLIDETIMER (*(int *)(g_uiPopupState_Metropolis + 68))

/* --- additionally used by uiMsgRenderPopup ------------------------------ */
extern void uiMsgPopupRenderHookNoop_Metropolis(void);                     /* 0x45c3f8, EMPTY SHIM */
extern void renderDrawMessageBoxBorder_Metropolis(int y0, int y1, int x0, int x1,
                                                  int thickness, unsigned int style);
                                                                           /* 0x44dea8 */
extern void uiDrawHudBracketCorners_Metropolis(int kind, unsigned int color,
                                               float a, float b, float c, float d);
                                                                           /* 0x469010 */
extern void renderDrawEffectQuad_Metropolis(int a, int b, int c, int d,
                                            int e, int f, int g, int h);   /* 0x44cf30 */
extern void vaFontPrintWindowFunc_Metropolis(void *win, unsigned long color,
                                             const char *text, int a,
                                             unsigned long flags,
                                             float sx, float sy);          /* 0x454db0 */

extern int g_uiPopupFontStyle_Metropolis;                /* 0x2429d0 */

/* ==========================================================================
 * uiMsgBeginPopup_Metropolis  0x45ba50  552 bytes / 138 words
 * proposed: name retained == TSV_symbol 0x45ba50
 * contract: () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 138 of 138 words)
 *
 * Arms the popup, measures its text through the font window, and stores the
 * derived geometry back into the state block at 0x3b61e0.
 *
 * The chime is CONDITIONAL but the phase reset is not: `sw $0,4($16)` sits in
 * the delay slot of the ordinary branch that skips the sound, so the phase is
 * cleared on both paths.  Writing the reset inside the `if` inverts one of the
 * two behaviours.
 *
 * Half-extents are `(short)win.w >> 1` plus 10 and `(short)win.h >> 1` plus 5 --
 * the `sll 16` / `sra 17` pair is a sign-extending halve, not a shift by 17.
 *
 * The text width is `strlen(msg) * 7`, built as `(n << 3) - n`.  A NULL message
 * leaves it at the zero stored in the preceding delay slot.
 */
void uiMsgBeginPopup_Metropolis(void)
{
    char win[48];
    const char *msg;
    int  playerCount, a, b, c, d, e, f, g;
    int  halfW, halfH, top;

    POPUP_ACTIVE = 1;
    POPUP_PHASE  = 0;                       /* delay slot -- runs on both paths */
    if (g_renderSettings_Metropolis[5] != 0)
        soundPlayGlobalDefinition_Metropolis(0, 1, 0);

    msg = *(const char **)((char *)g_uiMsgTable_Metropolis + POPUP_MSGINDEX * 16);
    playerCount = *g_uiPlayerCountPtr_Metropolis;

    if (playerCount == 2) {
        a = g_uiPopupWinTwoPlayer_Metropolis[0];
        b = g_uiPopupWinTwoPlayer_Metropolis[1];
        c = g_uiPopupWinTwoPlayer_Metropolis[2];
        d = g_uiPopupWinTwoPlayer_Metropolis[3];
        e = g_uiPopupWinTwoPlayer_Metropolis[4];
        f = g_uiPopupWinTwoPlayer_Metropolis[5];
        g = g_uiPopupWinTwoPlayer_Metropolis[6];
    } else if (playerCount == 4) {
        a = g_uiPopupWinFourPlayer_Metropolis[0];
        b = g_uiPopupWinFourPlayer_Metropolis[1];
        c = g_uiPopupWinFourPlayer_Metropolis[2];
        d = g_uiPopupWinFourPlayer_Metropolis[3];
        e = g_uiPopupWinFourPlayer_Metropolis[4];
        f = g_uiPopupWinFourPlayer_Metropolis[5];
        g = g_uiPopupWinFourPlayer_Metropolis[6];
    } else {
        a = 240;
        b = 480;
        c = 44;
        d = g_uiPopupWinOriginB_Metropolis + 468;
        e = g_uiPopupWinOriginA_Metropolis + 256;
        f = 360;
        g = 16;
    }

    /* `$5` and `$9` carry the same value at the call; see the header. */
    fontSetWindow_Metropolis(win, a, b, c, d, e, f, g, 7);

    *(short *)(win + 24) = 2;
    *(short *)(win + 26) = 2;
    *(unsigned short *)(win + 18) |= 0x20;
    vaFontSet_Metropolis(1);

    /* 0x8066ccff and 0x80000000 are built the LONG way here -- see the header. */
    fontPrintWindowScaled_Metropolis(win, 0x8066ccffuL, msg, -1,
                                     vaGetEffectTex_Metropolis(1),
                                     g_uiPopupFontContext_Metropolis,
                                     0x80000000uL, 1.0f);

    halfW = (int)*(short *)(win + 12) / 2 + 10;
    halfH = (int)*(short *)(win + 14) / 2 + 5;

    POPUP_HALFW  = halfW;
    POPUP_HALFH  = halfH;
    POPUP_ORIGIN = e;
    POPUP_TOP    = g_uiPopupSizeTable_Metropolis[
                       *(int *)g_renderSettings_Metropolis];   /* DEAD, see header */
    POPUP_PAD_B  = 8;
    POPUP_PAD_A  = 8;
    POPUP_TEXTW  = 0;                       /* delay slot */

    if (msg != 0)
        POPUP_TEXTW = strlenLike(msg) * 7;  /* built as (n << 3) - n */

    top = g_screenHeight_Metropolis - 60;
    POPUP_TOP = top;                        /* delay slot -- ALWAYS */
    if (g_screenHeight_Metropolis - 12 < top + POPUP_HALFH)
        POPUP_TOP = g_screenHeight_Metropolis - (POPUP_HALFH + 12);
}

/* ==========================================================================
 * uiMsgUpdatePopupState_Metropolis  0x45bc78  1920 bytes / 480 words
 * proposed: name retained == TSV_symbol 0x45bc78
 * contract: () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 480 of 480 words)
 *
 * ## THE JUMP TABLE CASE ORDER IS NOT THE CODE ORDER, AND TWO CASES SHARE
 *
 * Read out of the ELF at 0x39cdf0, nine entries:
 *
 *     case 0 -> 0x45be78    case 3 -> 0x45c020    case 6 -> 0x45c2cc
 *     case 1 -> 0x45bf08    case 4 -> 0x45c0dc    case 7 -> 0x45c310
 *     case 2 -> 0x45bf08    case 5 -> 0x45c1e4    case 8 -> 0x45bd7c
 *
 * **The body for case 8 is the FIRST block in code order** and case 0 is the
 * second, so walking the disassembly top to bottom and numbering blocks gets
 * every case wrong.  **Cases 1 and 2 share one body** -- eight bodies for nine
 * cases.  Neither fact is visible in the code listing; both come from reading
 * the table out of the image.
 *
 * ## 0x2412e4 IS REACHED BOTH WAYS IN THIS FUNCTION
 *
 *     45bf08:  lui $3,0x24 / lw $3,4836($3)      ; lui + offset
 *     45c218:  lw  $3,-28252($28)                ; gp-relative
 *     45c2e8:  lw  $3,-28252($28)                ; gp-relative
 *
 * gp is 0x248140, so -28252 is exactly 0x2412e4.  Second split-addressing
 * sighting this session after 0x2412a0 in batch 41.
 *
 * ## `1 << g_currentGlobalMode` IS A PER-PLAYER BIT, NOT A MODE
 *
 * 0x24145c carries the established name `g_currentGlobalMode`, but this
 * function uses it two ways a mode does not fit: as a `bltz` guard at 0x45bca4,
 * and as the SHIFT COUNT building a per-player "has seen" bit in SLOT_SEEN at
 * four sites.  A local player index explains both.  **Recorded, not renamed**
 * -- the symbol is shared with other clusters.
 *
 * 0x2257e0 likewise carries two spellings in this tree,
 * `g_assetTransferStateBlock` and `g_trackGlobalRecord`.  This site reads
 * shorts at +112, +118, +152 and +158 and compares them against ids biased by
 * -7000.  Recorded, not renamed.
 *
 * ## THE SLOT RECORD IS 12 BYTES AND ITS COUNTER SATURATES
 *
 *     +0  unsigned short  times shown; incremented only while <= 0xfffe, so it
 *                         STICKS at 0xffff rather than wrapping
 *     +4  unsigned int    last-shown stamp, raised to `g_uiMsgClock` -- a max,
 *                         not an assignment; the store is skipped when the
 *                         stored value is already the larger
 *     +8  unsigned int    per-player seen bits, always OR-ed with 0x80000000
 *
 * The counter/stamp bump appears inline FIVE TIMES (cases 8, 1|2, 3, 4, 5) and
 * the bit-set is shared by three of them and inline in the other two.  Five
 * near-identical blocks; none folded.
 *
 * ## CASE 4 REWINDS THE TIMER TO A NEGATIVE VALUE
 *
 * `POPUP_PHASE = 4 - POPUP_PHASE` at 0x45c1a0.  With the phase already past 4
 * this stores a negative number, and the phase is incremented every call before
 * the dispatch, so the effect is a delay proportional to how late the button
 * arrived.  Reading the `subu` operands the other way round yields a positive
 * value and silently removes the delay.
 */
void uiMsgUpdatePopupState_Metropolis(void)
{
    int slot, idx, entryId, v;

    /* ---- arming --------------------------------------------------------
     * POPUP_ARMTIMER counts to 120 and then latches POPUP_ARMED.  A
     * non-negative global mode arms immediately with the timer preloaded. */
    if (POPUP_ARMED == 0) {
        if (g_currentGlobalMode_Metropolis >= 0) {
            POPUP_ARMTIMER = 120;
            POPUP_ARMED    = 1;
        } else {
            if (POPUP_ARMTIMER == 0) {
                if ((*(int *)(g_cameraInputState_Metropolis + 416) & 0xf000) != 0)
                    POPUP_ARMTIMER = 1;
            }
            if (POPUP_ARMTIMER != 0) {
                POPUP_ARMTIMER = POPUP_ARMTIMER + 1;
                if (POPUP_ARMTIMER >= 120)
                    POPUP_ARMED = 1;
            }
        }
    }

    /* ---- gate ----------------------------------------------------------- */
    if ((g_cameraGlobalDisable_Metropolis != 0
         && g_cameraGlobalDisable_Metropolis != 7)
        || POPUP_ARMED == 0) {
        POPUP_PENDING = -1;
        POPUP_ACTIVE  = 0;
        POPUP_PHASE   = 0;
        return;
    }

    POPUP_PHASE = POPUP_PHASE + 1;
    if ((unsigned int)POPUP_ACTIVE >= 9u)
        return;

    switch (POPUP_ACTIVE) {

    case 0:
        if (POPUP_PENDING < 0)
            return;
        POPUP_MSGINDEX = uiMsgFindEntryIndex_Metropolis(POPUP_PENDING);
        entryId = *(short *)((char *)g_uiMsgTable_Metropolis
                             + POPUP_MSGINDEX * 16 + 12);
        if (entryId >= 0 && SLOT_SHOWS(POPUP_SLOT) != 0)
            POPUP_MSGINDEX = uiMsgFindEntryIndex_Metropolis(entryId);
        uiMsgRememberRecentId_Metropolis(POPUP_PENDING);
        idx = POPUP_MSGINDEX;
        POPUP_PENDING = -1;                 /* delay slot -- ALWAYS */
        if (idx < 0)
            return;
        uiMsgBeginPopup_Metropolis();
        return;

    case 1:
    case 2:                                 /* ONE body; see the header */
        if ((*(int *)(g_cameraInputState_Metropolis + 420) & 0x10) != 0) {
            slot = POPUP_SLOT;
            if (SLOT_SHOWS(slot) <= 0xfffe) SLOT_SHOWS(slot)++;
            if (SLOT_STAMP(slot) < g_uiMsgClock_Metropolis)
                SLOT_STAMP(slot) = g_uiMsgClock_Metropolis;
            SLOT_SEEN(POPUP_SLOT) |= (1u << g_currentGlobalMode_Metropolis)
                                   | 0x80000000u;
            POPUP_ACTIVE = 7;
            POPUP_PHASE  = 0;
            return;
        }
        if (POPUP_PHASE <= 0)
            return;
        idx = POPUP_MSGINDEX;
        if (*(short *)(g_uiMsgTrackRecord_Metropolis + 158) == 3) {
            if (*(short *)(g_uiMsgTrackRecord_Metropolis + 152) >= 7000) {
                POPUP_ACTIVE = 3;
                POPUP_PHASE  = 0;
                return;
            }
            idx = POPUP_MSGINDEX;
        }
        entryId = *(int *)((char *)g_uiMsgTable_Metropolis + idx * 16 + 8);
        if (entryId != -1) {
            if (g_uiMsgIdAllowTable_Metropolis[entryId] == 0) {
                POPUP_ACTIVE = 3;
                POPUP_PHASE  = 0;
                return;
            }
            if (entryId == *(short *)(g_uiMsgTrackRecord_Metropolis + 152) - 7000)
                return;
            if (entryId == *(short *)(g_uiMsgTrackRecord_Metropolis + 112) - 7000)
                return;
        }
        POPUP_ACTIVE = 3;
        POPUP_PHASE  = 0;
        return;

    case 3:
        uiMsgStorePopupSlotRecord_Metropolis(0, 16, 0, 1, 0, 0, 0);
        if ((*(int *)(g_cameraInputState_Metropolis + 420) & 0x10) != 0) {
            slot = POPUP_SLOT;
            if (SLOT_SHOWS(slot) <= 0xfffe) SLOT_SHOWS(slot)++;
            if (SLOT_STAMP(slot) < g_uiMsgClock_Metropolis)
                SLOT_STAMP(slot) = g_uiMsgClock_Metropolis;
            SLOT_SEEN(POPUP_SLOT) |= (1u << g_currentGlobalMode_Metropolis)
                                   | 0x80000000u;
            POPUP_ACTIVE = 7;
            POPUP_PHASE  = 0;
            return;
        }
        if (POPUP_PHASE < 8)
            return;
        POPUP_PHASE  = 0;
        POPUP_ACTIVE = 4;
        return;

    case 4:
        uiMsgStorePopupSlotRecord_Metropolis(0, 16, 0, 1, 0, 0, 0);
        if ((*(int *)(g_cameraInputState_Metropolis + 420) & 0x10) != 0) {
            slot = POPUP_SLOT;
            if (SLOT_SHOWS(slot) <= 0xfffe) SLOT_SHOWS(slot)++;
            if (SLOT_STAMP(slot) < g_uiMsgClock_Metropolis)
                SLOT_STAMP(slot) = g_uiMsgClock_Metropolis;
            POPUP_ACTIVE = 6;
            POPUP_PHASE  = 4 - POPUP_PHASE;      /* goes NEGATIVE; see header */
            SLOT_SEEN(POPUP_SLOT) |= (1u << g_currentGlobalMode_Metropolis)
                                   | 0x80000000u;
            return;
        }
        if (POPUP_PHASE < 4)
            return;
        POPUP_PHASE  = 0;
        POPUP_ACTIVE = 5;
        return;

    case 5:
        uiMsgStorePopupSlotRecord_Metropolis(0, 16, 0, 1, 0, 0, 0);
        if (POPUP_PHASE < POPUP_TEXTW
            && (*(int *)(g_cameraInputState_Metropolis + 420) & 0x10) == 0)
            return;
        slot = POPUP_SLOT;
        if (SLOT_SHOWS(slot) <= 0xfffe) SLOT_SHOWS(slot)++;
        if (SLOT_STAMP(slot) < g_uiMsgClock_Metropolis)
            SLOT_STAMP(slot) = g_uiMsgClock_Metropolis;
        SLOT_SEEN(POPUP_SLOT) |= (1u << g_currentGlobalMode_Metropolis)
                               | 0x80000000u;
        POPUP_ACTIVE = 6;
        POPUP_PHASE  = 0;
        return;

    case 6:
        if (g_renderSettings_Metropolis[5] != 0
            && POPUP_PHASE < 4
            && (*(int *)(g_cameraInputState_Metropolis + 420) & 0x10) == 0)
            return;
        POPUP_ACTIVE = 7;
        POPUP_PHASE  = 0;
        return;

    case 7:
        uiMsgStorePopupSlotRecord_Metropolis(0, 16, 0, 1, 0, 0, 0);
        entryId = *(int *)((char *)g_uiMsgTable_Metropolis
                           + POPUP_MSGINDEX * 16 + 8);
        if (entryId == *(short *)(g_uiMsgTrackRecord_Metropolis + 152) - 7000
            || entryId == *(short *)(g_uiMsgTrackRecord_Metropolis + 112) - 7000) {
            /* Force each field to 5 unless it is already 6 or 7.  The test is
             * `(unsigned)(v - 6) < 2`, not a pair of compares. */
            v = *(unsigned short *)(g_uiMsgTrackRecord_Metropolis + 118);
            if ((unsigned int)(v - 6) >= 2u)
                *(short *)(g_uiMsgTrackRecord_Metropolis + 118) = 5;
            v = *(unsigned short *)(g_uiMsgTrackRecord_Metropolis + 158);
            if ((unsigned int)(v - 6) >= 2u)
                *(short *)(g_uiMsgTrackRecord_Metropolis + 158) = 5;
        }
        if (POPUP_PHASE < 8)
            return;
        if (POPUP_QUEUED != 0) {
            POPUP_ACTIVE = 8;
        } else {
            POPUP_ACTIVE   = 0;
            POPUP_MSGINDEX = -1;
        }
        POPUP_PHASE = 0;
        return;

    case 8:                                 /* FIRST body in code order */
        if (POPUP_QUEUED != 0)
            return;
        if (POPUP_MSGINDEX >= 0) {
            if (POPUP_REPEATS == 0) {
                if (vaFastDecTimeInt_Metropolis(POPUP_DELAY) == 0)
                    return;
                uiMsgBeginPopup_Metropolis();
                POPUP_REPEATS = POPUP_REPEATS + 1;
                return;
            }
            slot = POPUP_SLOT;
            if (SLOT_SHOWS(slot) <= 0xfffe) SLOT_SHOWS(slot)++;
        }
        slot = POPUP_SLOT;
        if (SLOT_STAMP(slot) < g_uiMsgClock_Metropolis)
            SLOT_STAMP(slot) = g_uiMsgClock_Metropolis;
        POPUP_MSGINDEX = -1;
        POPUP_ACTIVE   = 0;
        POPUP_REPEATS  = 0;
        SLOT_SEEN(POPUP_SLOT) |= (1u << g_currentGlobalMode_Metropolis)
                               | 0x80000000u;
        return;
    }
}

/* ==========================================================================
 * uiMsgRenderPopup_Metropolis  0x45c400  2036 bytes / 509 words
 * proposed: name retained == TSV_symbol 0x45c400
 * contract: () -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * elisions: none (listed 509 of 509 words)
 *
 * ## A SECOND JUMP TABLE: SEVEN CASES, FIVE BODIES
 *
 * Read out of the ELF at 0x39ce20 (note `lui 0x3a` + `addiu -12768` is
 * 0x39CE20, not 0x3ACE20), indexed by `POPUP_ACTIVE - 1`:
 *
 *     case 1 -> 0x45c4b8     case 5 -> 0x45c670   <-- same as 4
 *     case 2 -> 0x45ca90     case 6 -> 0x45c670   <-- same as 4
 *     case 3 -> 0x45c568     case 7 -> 0x45caa0
 *     case 4 -> 0x45c670
 *
 * **Cases 4, 5 and 6 share one body**, and **case 2's target is the shared
 * bail-out label** that three other guards branch to -- it is not a body of its
 * own. Five distinct bodies for seven cases, in code order 1, 3, 4|5|6, 2, 7.
 *
 * ## CORRECTION TO batch 44's RULE ABOUT `lui`+`ori` VERSUS `dli`+`dsll`+`ori`
 *
 * Batch 44 recorded that the addressing form identifies the parameter width.
 * **That is too strong, and this function is the counterexample.** At 0x45c9a8
 * a top-bit-set constant destined for a SIXTY-FOUR-BIT stack slot is built the
 * short way:
 *
 *     lui $3,0x8080 / ori $3,$3,0x8080 / sd $3,0($29)
 *
 * so the value that actually reaches the callee is `0xFFFFFFFF80808080`, not
 * `0x0000000080808080`.  Thirty instructions later the same function builds
 * `0x8066ccff` and `0x80000000` the long way for `vaFontPrintWindowFunc`.
 * **Both forms feed 64-bit consumers in one function and produce different
 * values.**  The correct rule is narrower: the long form yields a
 * ZERO-extended 64-bit value and `lui`+`ori` yields a SIGN-extended one; which
 * appears tells you which the author wanted, and it is not safe to infer the
 * prototype from the form alone.
 *
 * ## RENDERING IS SINGLE-PLAYER ONLY
 *
 * The prologue returns unless `*g_uiPlayerCountPtr < 2`.  Everything below is
 * unreachable in split screen.
 *
 * ## THE PHASE CLAMP IS A `movz` AND CLAMPS DOWN, NOT UP
 *
 *     slti $4,$2,9          ; $4 = (phase < 9)
 *     movz $2,$6,$4         ; writes 8 when $4 == 0, i.e. when phase >= 9
 *
 * so `n = (phase < 9) ? phase : 8`.  **`movz` writes when the condition
 * register is ZERO**, so the arm that gets the constant is the one where the
 * comparison FAILED.  Reading it the other way inverts the animation.
 *
 * A second `movz $2,$0,$3` against `-1 < n` then floors `n` at zero.
 *
 * ## THE `>> 3` IS A SIGNED DIVIDE, ROUNDED WITH `movn`
 *
 *     slt  $5,$7,$3 / addiu $2,$3,7 / movn $2,$3,$5 / sra $2,$2,3
 *
 * `(x >= 0) ? x : x + 7` then an arithmetic shift -- the standard signed
 * divide-by-eight rounding toward zero.  Transcribing it as `x >> 3` alone is
 * wrong for negative extents, which do occur (case 4 of the state machine
 * drives the phase negative).
 *
 * ## CASE 7 SHRINKS WHERE CASES 1 AND 3 HOLD
 *
 * Cases 1 and 3 pass the constant 96 as the border thickness and 51 as the
 * bracket kind.  Case 7 passes `(8 - n) * 12` for BOTH.  The three blocks look
 * interchangeable and are not.
 */
void uiMsgRenderPopup_Metropolis(void)
{
    char win[48];
    const char *text;
    int  n, dh, dw, ix, iy, indent, thick, id, tex;
    int  a, b, c, d, e, f, g;

    POPUP_SLIDETIMER = POPUP_SLIDETIMER - 1;      /* stored unconditionally */
    if (POPUP_SLIDETIMER < 0)
        POPUP_SLIDETIMER = 0;
    if (POPUP_SLIDETIMER == 0)
        POPUP_SLIDE = 0;                          /* beqzl -- delay slot */

    if (POPUP_ACTIVE == 0)                        return;
    if (POPUP_ARMED  == 0)                        return;
    if (g_renderSettings_Metropolis[5] == 0)      return;
    if (*g_uiPlayerCountPtr_Metropolis >= 2)      return;   /* 1-player only */
    if ((unsigned int)(POPUP_ACTIVE - 1) >= 7u)   return;

    switch (POPUP_ACTIVE) {

    case 1:
        if (g_renderSettings_Metropolis[5] == 0) {
            uiMsgPopupRenderHookNoop_Metropolis();
            return;
        }
        POPUP_PAD_B = 8;
        POPUP_PAD_A = 8;
        renderDrawMessageBoxBorder_Metropolis(
            POPUP_TOP - 8 + POPUP_SLIDE, POPUP_TOP + 8 + POPUP_SLIDE,
            POPUP_ORIGIN - 8,            POPUP_ORIGIN + 8,
            96, 0x600e5092u);
        dh = POPUP_PAD_B;
        dw = POPUP_PAD_A;
        uiDrawHudBracketCorners_Metropolis(51, 0x332299de,
            (float)(POPUP_TOP - dh + POPUP_SLIDE),
            (float)(POPUP_TOP + dh + POPUP_SLIDE),
            (float)(POPUP_ORIGIN - dw),
            (float)(POPUP_ORIGIN + dw));
        return;

    case 3:
        if (g_renderSettings_Metropolis[5] == 0) {
            uiMsgPopupRenderHookNoop_Metropolis();
            return;
        }
        n = (POPUP_PHASE < 9) ? POPUP_PHASE : 8;  /* movz -- clamps DOWN */
        if (n < 0)
            n = 0;
        dh = (POPUP_HALFH - 32) * n;
        dw = (POPUP_HALFW - 32) * n;
        dh = ((dh >= 0) ? dh : dh + 7) >> 3;      /* signed /8 */
        dw = ((dw >= 0) ? dw : dw + 7) >> 3;
        dh += 32;
        dw += 32;
        POPUP_PAD_A = dw;
        POPUP_PAD_B = dh;
        renderDrawMessageBoxBorder_Metropolis(
            POPUP_TOP - dh + POPUP_SLIDE, POPUP_TOP + dh + POPUP_SLIDE,
            POPUP_ORIGIN - dw,            POPUP_ORIGIN + dw,
            96, 0x600e5092u);
        dh = POPUP_PAD_B;
        dw = POPUP_PAD_A;
        uiDrawHudBracketCorners_Metropolis(51, 0x332299de,
            (float)(POPUP_TOP - dh + POPUP_SLIDE),
            (float)(POPUP_TOP + dh + POPUP_SLIDE),
            (float)(POPUP_ORIGIN - dw),
            (float)(POPUP_ORIGIN + dw));
        return;

    case 4:
    case 5:
    case 6:                                       /* ONE body for three cases */
        if (g_renderSettings_Metropolis[5] == 0) {
            uiMsgPopupRenderHookNoop_Metropolis();
            return;
        }
        indent = 0;
        id = *(short *)((char *)g_uiMsgTable_Metropolis
                        + POPUP_MSGINDEX * 16 + 14);
        /* Hand-written binary search over five ids; `slti 5391` splits it. */
        if (id == 5390 || (id < 5391 && (id == 476 || id == 2830))
                       || (id >= 5391 && (id == 5738 || id == 5942))) {
            indent = 10;                          /* delay slot -- always */
            if (POPUP_HALFH + 10 < 34)
                indent = 2 - (POPUP_HALFH - 32);
            POPUP_HALFW = 212;
        }

        POPUP_PAD_A = POPUP_HALFW;
        POPUP_PAD_B = POPUP_HALFH;
        renderDrawMessageBoxBorder_Metropolis(
            POPUP_TOP - POPUP_HALFH + POPUP_SLIDE - indent,
            POPUP_TOP + POPUP_HALFH + POPUP_SLIDE + indent,
            POPUP_ORIGIN - POPUP_HALFW,
            POPUP_ORIGIN + POPUP_HALFW,
            96, 0x600e5092u);

        dh = POPUP_PAD_B;
        dw = POPUP_PAD_A;
        uiDrawHudBracketCorners_Metropolis(51, 0x332299de,
            (float)(POPUP_TOP - dh + POPUP_SLIDE - indent),
            (float)(POPUP_TOP + dh + POPUP_SLIDE + indent),
            (float)(POPUP_ORIGIN - dw),
            (float)(POPUP_ORIGIN + dw));

        /* Window geometry: the same three-way selection BeginPopup uses. */
        text = *(const char **)((char *)g_uiMsgTable_Metropolis
                                + POPUP_MSGINDEX * 16);
        a = 240; b = 480; c = 44;
        d = g_uiPopupWinOriginB_Metropolis + 468;
        e = g_uiPopupWinOriginA_Metropolis + 256;
        f = 360; g = 16;
        if (*g_uiPlayerCountPtr_Metropolis == 2) {
            a = g_uiPopupWinTwoPlayer_Metropolis[0];
            b = g_uiPopupWinTwoPlayer_Metropolis[1];
            c = g_uiPopupWinTwoPlayer_Metropolis[2];
            d = g_uiPopupWinTwoPlayer_Metropolis[3];
            e = g_uiPopupWinTwoPlayer_Metropolis[4];
            g = g_uiPopupWinTwoPlayer_Metropolis[6];
        } else if (*g_uiPlayerCountPtr_Metropolis == 4) {
            a = g_uiPopupWinFourPlayer_Metropolis[0];
            b = g_uiPopupWinFourPlayer_Metropolis[1];
            c = g_uiPopupWinFourPlayer_Metropolis[2];
            d = g_uiPopupWinFourPlayer_Metropolis[3];
            e = g_uiPopupWinFourPlayer_Metropolis[4];
            g = g_uiPopupWinFourPlayer_Metropolis[6];
        }

        /* Two near-identical calls; only the 4th/6th arguments and the stack
         * argument differ.  Not folded. */
        id = *(short *)((char *)g_uiMsgTable_Metropolis
                        + POPUP_MSGINDEX * 16 + 14);
        if (id > 0)
            fontSetWindow_Metropolis(win, a + POPUP_SLIDE, b + POPUP_SLIDE,
                                     c + 68, d, c + 68,
                                     POPUP_TOP + POPUP_SLIDE, g, 2);
        else
            fontSetWindow_Metropolis(win, a + POPUP_SLIDE, b + POPUP_SLIDE,
                                     c, d, e,
                                     POPUP_TOP + POPUP_SLIDE, g, 3);

        *(short *)(win + 26) = 2;
        *(unsigned short *)(win + 18) |= 0x20;
        *(short *)(win + 24) = 2;

        id = *(short *)((char *)g_uiMsgTable_Metropolis
                        + POPUP_MSGINDEX * 16 + 14);
        if (id > 0) {
            /* Five ids map to five effect textures. */
            if      (id == 5390) tex = 93;
            else if (id <  5391) { if (id == 476)  tex = 92;
                                   else if (id == 2830) tex = 97;
                                   else goto reflow; }
            else                 { if (id == 5738) tex = 98;
                                   else if (id == 5942) tex = 94;
                                   else goto reflow; }
            /* 0x80808080 is built with lui+ori and stored with `sd`, so the
             * callee receives 0xFFFFFFFF80808080.  See the header. */
            renderDrawEffectQuad_Metropolis(
                c + 6, POPUP_TOP - 30 + POPUP_SLIDE, 56, 61,
                0, 0, 64, 64);
            (void)vaGetEffectTex_Metropolis(tex);
        } else {
        reflow:
            fontSetWindow_Metropolis(win, a + POPUP_SLIDE, b + POPUP_SLIDE,
                                     c, d, e,
                                     POPUP_TOP + POPUP_SLIDE, g, POPUP_ACTIVE);
            *(short *)(win + 26) = 2;
            *(unsigned short *)(win + 18) |= 0x20;
            *(short *)(win + 24) = 2;
        }

        g_uiPopupFontStyle_Metropolis = (POPUP_ACTIVE == 4) ? 1 : 2;
        vaFontSet_Metropolis(1);
        vaFontPrintWindowFunc_Metropolis(win, 0x8066ccffuL, text, -1,
                                         0x80000000uL, 1.0f, 1.0f);
        return;

    case 2:                                       /* the shared bail-out */
        uiMsgPopupRenderHookNoop_Metropolis();
        return;

    case 7:
        if (g_renderSettings_Metropolis[5] == 0) {
            uiMsgPopupRenderHookNoop_Metropolis();
            return;
        }
        n = (POPUP_PHASE < 9) ? POPUP_PHASE : 8;
        if (n < 0)
            n = 0;
        thick = (8 - n) * 12;                     /* NOT the constant 96 */
        dh = (POPUP_PAD_B - 8) * n;
        dw = (POPUP_PAD_A - 8) * n;
        dh = ((dh >= 0) ? dh : dh + 7) >> 3;
        dw = ((dw >= 0) ? dw : dw + 7) >> 3;
        iy = POPUP_PAD_B - dh;
        ix = POPUP_PAD_A - dw;
        renderDrawMessageBoxBorder_Metropolis(
            POPUP_TOP - iy + POPUP_SLIDE, POPUP_TOP + iy + POPUP_SLIDE,
            POPUP_ORIGIN - ix,            POPUP_ORIGIN + ix,
            thick, 0x600e5092u);
        uiDrawHudBracketCorners_Metropolis(thick, 0x332299de,
            (float)(POPUP_TOP - iy + POPUP_SLIDE),
            (float)(POPUP_TOP + iy + POPUP_SLIDE),
            (float)(POPUP_ORIGIN - ix),
            (float)(POPUP_ORIGIN + ix));
        return;
    }
}
