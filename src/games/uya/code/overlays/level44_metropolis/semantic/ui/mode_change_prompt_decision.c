/* Mode-change prompt: decision application and prompt text selection
 * (Task 17, semantic reconstruction -- not linked).
 *
 * Two sibling routines driven by the same request id, each through its OWN
 * jump table with its OWN base index:
 *
 *   uiApplyModeChangePromptDecision  32 entries at 0x39d510, index = id - 1
 *   uiDrawModeChangePromptText       30 entries at 0x39d490, index = id - 3
 *
 * So ids 1 and 2 have a decision body but no text body, and every id above 32
 * is inert in both.  Both tables live in a data section objdump's code listing
 * does not carry and were read out of the ELF (tmp/17-ui/rd.py); neither one's
 * case order matches its code order.
 *
 * ---------------------------------------------------------------------------
 * 0x240578 IS NOT BATCH 1's PROMPT SELECTOR.  Batch 1 pinned 0x243b20 as the
 * prompt action selector, consumed as a NINE-way dispatch (ids 1..8 plus a
 * default).  The id these two routines switch on is a different word at
 * 0x240578, and it is THIRTY-TWO-way -- and the decision bodies here write ids
 * 7, 11 and 14 back into it, values batch 1's dispatcher has no case for.
 * They are separate variables with overlapping small values, which is exactly
 * the shape that invites a wrong merge.  Kept distinct.
 *
 * 0x243b24, the shared phase word, IS batch 1's, and both files agree on it.
 * ---------------------------------------------------------------------------
 *
 * FOUR GLOBALS ARE REACHED THROUGH BOTH ADDRESSING MODES in these two
 * functions -- $gp-relative in some paths and `lui`+offset in others, for the
 * same byte or word:
 *
 *   0x24057c  flags   ($gp-31684 and lui+1404)
 *   0x242b2d  byte C  ($gp-22035 and lui+11053)
 *   0x2412e4  pad ptr ($gp-28252 and lui+4836)
 *   0x2484f0  byte B  ($gp+944   and lui-31504)
 *
 * In the case of 0x242b2d the two forms sit on the two arms of a single `if`
 * (0x4a7ea0 and 0x4a7ec8), which is as clear a demonstration as the overlay
 * offers that one symbol can carry two modes.  Do not split them.
 */
#include "uya_overlay_types.h"

extern void  vaModePopStackedChange_Metropolis(int mode, int arg);         /* 0x484530 */
extern void  modeOverlayRequestDirtyPrompt_Metropolis(int a, int b);       /* 0x466208 */
extern void  modeOverlayNoopAcceptHook_Metropolis(void);                   /* 0x466500, EMPTY SHIM */
extern void  modeRequestGameplayReload_Metropolis(void);                   /* 0x4c0280 */
extern const char *vaUiMsgStringFunc_Metropolis(int id);                   /* 0x45b988 */
extern int   sprintfLike(char *dst, const char *format, ...);              /* 0x120048 */
extern void  vaFontPrintFunc_Metropolis(unsigned long color, const char *text,
                                        int count, int flag, int pad,
                                        unsigned long style,
                                        float x, float y, float sx, float sy,
                                        float px, float py);               /* 0x453b80 */

extern int  g_uiModeChangeRequestId_Metropolis;  /* 0x240578 -- NOT 0x243b20 */
extern int  g_uiModeChangeFlags_Metropolis;      /* 0x24057c */
extern int  g_uiPromptPhase_Metropolis;          /* 0x243b24, batch 1's phase word */
extern void *g_uiPadStatePtr_Metropolis;         /* 0x2412e4; button word at +420 */
extern unsigned char g_uiPromptFlagA_Metropolis; /* 0x242b2c */
extern unsigned char g_uiPromptFlagC_Metropolis; /* 0x242b2d */
extern unsigned char g_uiPromptFlagB_Metropolis; /* 0x2484f0 */
extern int  g_uiPromptAnchorX_Metropolis;        /* 0x240488, int through the FPU */
extern int  g_uiPromptAnchorY_Metropolis;        /* 0x24048c */
extern int  g_uiSaveSlotState_Metropolis;        /* 0x1a4568 = 0x1a4560 + 8  */
extern int  g_uiSaveSlotResult_Metropolis;       /* 0x1a4570 = 0x1a4560 + 16 */
extern char g_uiPromptFormatBuffer_Metropolis[]; /* 0x2b2430, sprintf target */
extern char g_uiPromptFormatString_Metropolis[]; /* 0x243b40 */
extern char g_uiPromptFormatArgA_Metropolis[];   /* 0x243b50 */
extern char g_uiPromptFormatArgB_Metropolis[];   /* 0x243b68 */

#define PAD_BUTTONS(p) (*(int *)((char *)(p) + 420))
#define PAD_ACCEPT  0x40
#define PAD_CANCEL  0x20
#define PAD_THIRD   0x10

/* ==========================================================================
 * uiApplyModeChangePromptDecision_Metropolis  0x4a7c78  1016 bytes / 254 words
 * proposed: name retained == TSV_symbol 0x4a7c78
 * contract: () -> void
 * confidence: high on the dispatch and the bit arithmetic; MEDIUM on what the
 *             three gate bytes mean -- their roles here are observational
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Thirty-two ids, TWELVE distinct bodies, and fourteen ids that are pure
 * no-ops (2, 9, 10, 12, 13, 16, 17, 23, 25, 28, 29, 30, 31, 32).  The sharing
 * is heavy and irregular: ids 4, 5 and 7 share one body; 19, 20 and 24 share
 * another; 26 and 27 a third; 1, 11 and 18 a fourth.
 *
 * TWO FINDINGS worth carrying forward:
 *
 * 1. modeOverlayNoopAcceptHook (0x466500) IS AN 8-BYTE EMPTY SHIM -- `jr $31`
 *    plus a nop.  Three separate bodies call it immediately before rewriting
 *    the flags word.  It is a real call that must be emitted and does nothing.
 *
 * 2. THE BODY FOR ID 22 CONTAINS A DEAD LOAD.  At 0x4a7de8 it reads
 *    g_uiPromptFlagA into $3 and then never uses it -- the branch that would
 *    have consumed it is not there, unlike the structurally similar bodies for
 *    ids 8 and 15 where the same load gates an early return.  Preserved.
 *
 * The `beqz $0` unconditional jumps that land on 0x4a805c rather than 0x4a8058
 * are epilogue sharing: the phase word has already been loaded in the branch's
 * delay slot, so the landing pad skips the load. Not a second exit.
 */
void uiApplyModeChangePromptDecision_Metropolis(void)
{
    int id = g_uiModeChangeRequestId_Metropolis;
    int buttons;

    if ((unsigned int)(id - 1) >= 32)
        return;

    switch (id) {
    case 1: case 11: case 18:
        if ((g_uiModeChangeFlags_Metropolis & 6) == 0)
            g_uiPromptPhase_Metropolis++;
        return;

    case 3:
        if (PAD_BUTTONS(g_uiPadStatePtr_Metropolis) & PAD_ACCEPT) {
            g_uiModeChangeFlags_Metropolis &= ~1;
            g_uiPromptPhase_Metropolis++;
        }
        return;

    case 8:
        buttons = PAD_BUTTONS(g_uiPadStatePtr_Metropolis);
        if (buttons & PAD_CANCEL) {
            g_uiModeChangeFlags_Metropolis |= 8;
            return;
        }
        if (!(buttons & PAD_THIRD))
            return;
        if (g_uiPromptFlagC_Metropolis) {
            modeRequestGameplayReload_Metropolis();
            return;
        }
        g_uiModeChangeFlags_Metropolis =
            (g_uiModeChangeFlags_Metropolis | 0x20) & ~6;
        if (g_uiPromptFlagA_Metropolis)
            return;
        vaModePopStackedChange_Metropolis(6, 0);
        return;

    case 15:
        buttons = PAD_BUTTONS(g_uiPadStatePtr_Metropolis);
        if (buttons & PAD_CANCEL) {
            modeOverlayRequestDirtyPrompt_Metropolis(0, 0);
            return;
        }
        if (!(buttons & PAD_THIRD))
            return;
        if (g_uiPromptFlagC_Metropolis) {
            modeRequestGameplayReload_Metropolis();
            return;
        }
        g_uiModeChangeFlags_Metropolis =
            (g_uiModeChangeFlags_Metropolis | 0x20) & ~6;
        if (g_uiPromptFlagA_Metropolis)
            return;
        g_uiPromptPhase_Metropolis++;
        return;

    case 22:
        if (PAD_BUTTONS(g_uiPadStatePtr_Metropolis) & PAD_ACCEPT) {
            (void)g_uiPromptFlagA_Metropolis;   /* dead load, retail */
            g_uiModeChangeFlags_Metropolis &= ~(0x40 | 0x400 | 2 | 4);
            g_uiPromptPhase_Metropolis++;
        }
        return;

    case 19: case 20: case 24:
        if (g_uiSaveSlotState_Metropolis != 2) {
            modeRequestGameplayReload_Metropolis();
            return;
        }
        if (g_uiSaveSlotResult_Metropolis == 0) {
            g_uiModeChangeRequestId_Metropolis = 11;
        } else if (g_uiSaveSlotResult_Metropolis == -1) {
            g_uiSaveSlotResult_Metropolis = 0;
            g_uiModeChangeRequestId_Metropolis = 11;
        } else if (g_uiSaveSlotResult_Metropolis == -2) {
            g_uiModeChangeRequestId_Metropolis = 7;
        } else {
            g_uiModeChangeRequestId_Metropolis = 14;
        }
        g_uiPromptPhase_Metropolis++;
        return;

    case 14:
        if (g_uiPromptFlagB_Metropolis == 0)
            return;
        /* falls into the id 4/5/7 body */
    case 4: case 5: case 7:
        if (PAD_BUTTONS(g_uiPadStatePtr_Metropolis) & PAD_ACCEPT) {
            g_uiModeChangeFlags_Metropolis &= ~6;
            g_uiPromptPhase_Metropolis++;
        }
        return;

    case 21:
        if (g_uiPromptFlagA_Metropolis != 0 && g_uiPromptFlagB_Metropolis == 0) {
            if (PAD_BUTTONS(g_uiPadStatePtr_Metropolis) & PAD_ACCEPT) {
                modeOverlayNoopAcceptHook_Metropolis();          /* empty shim */
                g_uiModeChangeFlags_Metropolis =
                    (g_uiModeChangeFlags_Metropolis & ~6) | 0x20;
                modeRequestGameplayReload_Metropolis();
            }
            return;
        }
        if (g_uiPromptFlagC_Metropolis != 0) {
            if (PAD_BUTTONS(g_uiPadStatePtr_Metropolis) & PAD_ACCEPT)
                modeRequestGameplayReload_Metropolis();
            return;
        }
        if (PAD_BUTTONS(g_uiPadStatePtr_Metropolis) & PAD_ACCEPT) {
            g_uiModeChangeFlags_Metropolis &= ~6;
            g_uiPromptPhase_Metropolis++;
        }
        return;

    case 26: case 27:
        buttons = PAD_BUTTONS(g_uiPadStatePtr_Metropolis);
        if (buttons & PAD_ACCEPT) {
            modeOverlayNoopAcceptHook_Metropolis();              /* empty shim */
            g_uiModeChangeFlags_Metropolis =
                (g_uiModeChangeFlags_Metropolis & ~6) | 0x20;
            modeRequestGameplayReload_Metropolis();
            return;
        }
        if (buttons & PAD_THIRD) {
            g_uiModeChangeFlags_Metropolis |= 0x20;
            g_uiPromptPhase_Metropolis++;
        }
        return;

    case 6:
        if (g_uiPromptFlagA_Metropolis != 0 && g_uiPromptFlagB_Metropolis == 0) {
            if (PAD_BUTTONS(g_uiPadStatePtr_Metropolis) & PAD_ACCEPT) {
                modeOverlayNoopAcceptHook_Metropolis();          /* empty shim */
                g_uiModeChangeFlags_Metropolis &= ~6;
                modeRequestGameplayReload_Metropolis();
            }
            buttons = PAD_BUTTONS(g_uiPadStatePtr_Metropolis) & PAD_THIRD;
        } else if (g_uiPromptFlagA_Metropolis == 0
                   && g_uiPromptFlagC_Metropolis != 0) {
            if (PAD_BUTTONS(g_uiPadStatePtr_Metropolis) & PAD_CANCEL)
                modeRequestGameplayReload_Metropolis();
            return;
        } else {
            buttons = PAD_BUTTONS(g_uiPadStatePtr_Metropolis) & PAD_ACCEPT;
        }
        if (buttons == 0)
            return;
        g_uiModeChangeFlags_Metropolis =
            (g_uiModeChangeFlags_Metropolis | 0x20) & ~6;
        g_uiPromptPhase_Metropolis++;
        return;

    default:
        return;                          /* 14 ids share this empty body */
    }
}

/* ==========================================================================
 * uiDrawModeChangePromptText_Metropolis  0x4a7840  1076 bytes / 269 words
 * proposed: name retained == TSV_symbol 0x4a7840
 * contract: () -> void
 * confidence: high; risks: message ids trusted; no null check on the sprintf
 *             format buffer
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Resolves up to three strings and draws each at a fixed offset from the
 * anchor pair at 0x240488/0x24048c:
 *
 *     body   at (anchorX,       anchorY     )
 *     left   at (anchorX - 100, anchorY + 70)
 *     right  at (anchorX + 100, anchorY + 70)
 *
 * -- the standard body / decline / accept layout.  Each is skipped when its
 * pointer is null, and the whole block is skipped when the id fell outside the
 * table.  The anchors are ints pushed through `mtc1` + `cvt.s.w`, the
 * int-through-FPU idiom, so they are integer pixel coordinates.
 *
 * BOTH COLOUR CONSTANTS ARE BUILT THE LONG WAY, because both have the top bit
 * set: `dli $4,0x8066` + `dsll 16` + `ori 0xccff` gives 0x8066ccff, and
 * `dli $9,0x8000` + `dsll 16` gives 0x80000000.  Writing either as a plain
 * 32-bit literal emits different instructions -- the rule the cluster brief
 * states, showing up in the only place in this batch it can.
 *
 * TWO CASE BODIES ARE TEXTUALLY IDENTICAL AND SEPARATELY EMITTED: 0x4a7934
 * (id 20) and 0x4a79d0 (id 24) are the same three instructions -- resolve
 * message 434 into the body slot, then jump to the shared tail with 2270 for
 * the left slot.  The jump table points at both.  Do not fold them; retail has
 * two copies at two addresses.
 *
 * Ids 11, 18 and 28 clear the draw flag and produce nothing, as does any id
 * outside 3..32.  Ids 1 and 2 reach this function with no table entry at all.
 */
void uiDrawModeChangePromptText_Metropolis(void)
{
    int id = g_uiModeChangeRequestId_Metropolis;
    const char *body = 0, *left = 0, *right = 0;
    int draw = 1;

    if ((unsigned int)(id - 3) >= 30) {
        draw = 0;
    } else {
        switch (id) {
        case 3:
            body = vaUiMsgStringFunc_Metropolis(404);
            break;
        case 8:
            left  = vaUiMsgStringFunc_Metropolis(2275);
            right = vaUiMsgStringFunc_Metropolis(2271);
            body  = vaUiMsgStringFunc_Metropolis(419);
            break;
        case 9: case 10:
            body = vaUiMsgStringFunc_Metropolis(429);
            break;
        case 12: case 13: case 31: case 32:
            body = vaUiMsgStringFunc_Metropolis(431);
            break;
        case 16: case 17:
            body = vaUiMsgStringFunc_Metropolis(430);
            break;
        case 23: case 30:
            body = vaUiMsgStringFunc_Metropolis(428);
            break;
        case 25: case 29:
            body = vaUiMsgStringFunc_Metropolis(427);
            break;
        case 7:
            body = vaUiMsgStringFunc_Metropolis(405);
            left = vaUiMsgStringFunc_Metropolis(4584);
            break;
        case 14:
            if (g_uiPromptFlagB_Metropolis) {
                body = vaUiMsgStringFunc_Metropolis(405);
                left = vaUiMsgStringFunc_Metropolis(4584);
                break;
            }
            /* falls into id 15's body */
        case 15:
            left  = vaUiMsgStringFunc_Metropolis(2275);
            right = vaUiMsgStringFunc_Metropolis(2271);
            body  = vaUiMsgStringFunc_Metropolis(415);
            break;
        case 19:
            body = vaUiMsgStringFunc_Metropolis(432);
            left = vaUiMsgStringFunc_Metropolis(2270);
            break;
        case 20:                        /* identical body to case 24, emitted twice */
            body = vaUiMsgStringFunc_Metropolis(434);
            left = vaUiMsgStringFunc_Metropolis(2270);
            break;
        case 24:                        /* the second copy, at 0x4a79d0 */
            body = vaUiMsgStringFunc_Metropolis(434);
            left = vaUiMsgStringFunc_Metropolis(2270);
            break;
        case 22:
            body = vaUiMsgStringFunc_Metropolis(433);
            left = vaUiMsgStringFunc_Metropolis(2270);
            break;
        case 26:
            left  = vaUiMsgStringFunc_Metropolis(2274);
            right = vaUiMsgStringFunc_Metropolis(2271);
            body  = vaUiMsgStringFunc_Metropolis(421);
            break;
        case 27:
            left  = vaUiMsgStringFunc_Metropolis(2274);
            right = vaUiMsgStringFunc_Metropolis(2271);
            sprintfLike(g_uiPromptFormatBuffer_Metropolis,
                        g_uiPromptFormatString_Metropolis,
                        g_uiPromptFormatArgB_Metropolis, 1, 1,
                        vaUiMsgStringFunc_Metropolis(4584));
            body = g_uiPromptFormatBuffer_Metropolis;
            break;
        case 21:
            if (g_uiPromptFlagB_Metropolis) {
                body = vaUiMsgStringFunc_Metropolis(405);
                left = vaUiMsgStringFunc_Metropolis(4584);
            } else if (g_uiPromptFlagA_Metropolis) {
                sprintfLike(g_uiPromptFormatBuffer_Metropolis,
                            g_uiPromptFormatString_Metropolis,
                            g_uiPromptFormatArgA_Metropolis, 1, 1,
                            vaUiMsgStringFunc_Metropolis(410));
                body  = g_uiPromptFormatBuffer_Metropolis;
                left  = vaUiMsgStringFunc_Metropolis(2274);
                right = vaUiMsgStringFunc_Metropolis(2271);
            } else {
                body = vaUiMsgStringFunc_Metropolis(408);
                left = vaUiMsgStringFunc_Metropolis(4584);
            }
            break;
        case 4: case 5: case 6:
            if (g_uiPromptFlagA_Metropolis != 0 && g_uiPromptFlagB_Metropolis == 0) {
                left  = vaUiMsgStringFunc_Metropolis(2274);
                right = vaUiMsgStringFunc_Metropolis(2271);
                body  = vaUiMsgStringFunc_Metropolis(411);
            } else if (g_uiPromptFlagA_Metropolis != 0
                       || g_uiPromptFlagC_Metropolis != 0) {
                left = vaUiMsgStringFunc_Metropolis(2274);
                body = vaUiMsgStringFunc_Metropolis(411);
            } else if (g_uiPromptFlagB_Metropolis == 0) {
                body = vaUiMsgStringFunc_Metropolis(413);
                left = vaUiMsgStringFunc_Metropolis(4584);
            } else {
                body = vaUiMsgStringFunc_Metropolis(405);
                left = vaUiMsgStringFunc_Metropolis(4584);
            }
            break;
        default:                        /* ids 11, 18, 28 */
            draw = 0;
            break;
        }
    }

    if (!draw)
        return;

    if (body)
        vaFontPrintFunc_Metropolis(0x8066ccffUL, body, -1, 1, 0, 0x80000000UL,
                                   (float)g_uiPromptAnchorX_Metropolis,
                                   (float)g_uiPromptAnchorY_Metropolis,
                                   1.0f, 1.0f, 0.0f, 0.0f);
    if (left)
        vaFontPrintFunc_Metropolis(0x8066ccffUL, left, -1, 1, 0, 0x80000000UL,
                                   (float)(g_uiPromptAnchorX_Metropolis - 100),
                                   (float)(g_uiPromptAnchorY_Metropolis + 70),
                                   1.0f, 1.0f, 0.0f, 0.0f);
    if (right)
        vaFontPrintFunc_Metropolis(0x8066ccffUL, right, -1, 1, 0, 0x80000000UL,
                                   (float)(g_uiPromptAnchorX_Metropolis + 100),
                                   (float)(g_uiPromptAnchorY_Metropolis + 70),
                                   1.0f, 1.0f, 0.0f, 0.0f);
}
