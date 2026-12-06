/* Recovered HUD notification slot initialiser callback and the timed-text draw
 * callback (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define SLOT_BASE   0x3b6310
#define SLOT_STRIDE 144

extern unsigned char g_hudNotifyPlayerState[]; /* 0x2466b0 -- gp-6800, one byte/player */
extern int g_hudSuppressOneFrame;              /* 0x248398 */
extern int g_matchHudTimedTextCount;           /* 0x249620 */
extern char g_matchHudTimedText[];             /* 0x34f4f8 -- 48 bytes per message */
extern int g_matchHudTimedTextRowBase;         /* 0x34f4c8 -- 0x34f320 + 424 */

extern void *vaGetMissionDef_Metropolis(int index);                     /* 0x4dfbe8 */
extern int padMapMaskForControlScheme_Metropolis(int scheme, int player);/* 0x488d80 */
extern void hudNotifyCoreInit_0x53a2b8(void *player);                 /* 0x53a2b8 */
extern int strlenLike(const char *s);                                   /* 0x120884 */
extern void vaFontPrintFunc_Metropolis(unsigned int color, const char *text, int len,
                                       int a7, int a8, unsigned int a9,
                                       float scale, float y, float f14, float f15,
                                       float f16, float f17);           /* 0x453b80 */

/* hudNotifyInitializeSlotCallback_Metropolis  0x53ab98  212 bytes / 53 instructions
 * name     : TSV name retained.
 * contract : (void *slot) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x53a2b8` is the last unnamed direct-call entry left in this cluster's
 *            neighbourhood and its contract is not read here. The two player-record
 *            offsets (9524, 9540) and the `+448`/`+452` fields are transcribed.
 *
 * ## THE SLOT INDEX IS RECOVERED BY MULTIPLYING BY A MODULAR INVERSE
 *
 *     subu $2,$16,$2           ; slot - 0x3b6310, always a multiple of 144
 *     mult $2,$2,$3            ; $3 = 0x38e38e39
 *     sra  $2,$2,0x4
 *
 * There is **no `mfhi`**, so this is not magic-number division: `mult rd,rs,rt` on the
 * R5900 writes the low 32 bits to `rd`. `0x38e38e39 * 9 == 0x200000001`, i.e. it is the
 * modular inverse of 9 mod 2^32. Since `144 == 16 * 9`, multiplying `k * 144` by it
 * gives `k * 16` exactly, and the `sra 4` recovers `k`.
 *
 * GCC emits this form only when it knows the dividend is an exact multiple. Reading
 * the constant as a magic number and adding an `mfhi` gives a completely different
 * result -- I checked the encoding (`0x00431018`, rd = 2) rather than trusting the
 * mnemonic's shape.
 *
 * ## THE PLAYER INDEX IS THE SLOT INDEX MINUS EIGHT, AND IT GOES NEGATIVE
 *
 *     addiu $17,$2,-8
 *     jal   0x4dfbe8           ; vaGetMissionDef($17)
 *
 * Slots 0..7 produce -8..-1. `vaGetMissionDef` is the function the hand-off records as
 * mislabelled -- it returns a player at `0x2f77c0 + i * 17664` -- so a negative index
 * addresses below the player array. `$17` is then also used as a byte index into
 * `0x2466b0`. Both uses are unguarded. Transcribed, not explained.
 *
 * ## THE PAD MASK IS ORed WITH 2 BEFORE BEING USED AS A TEST MASK
 *
 *     jal  0x488d80            ; padMapMaskForControlScheme(8, player->+9540)
 *     ...
 *     ori  $2,$2,0x2
 *     lw   $3,448($5)          ; $5 = player->+9524
 *     and  $3,$3,$2
 *
 * Two different fields of the player record: `+9540` supplies the second argument and
 * `+9524` the object whose `+448` is masked. The `ori 2` makes bit 1 always part of the
 * mask regardless of the control scheme.
 *
 * **Corrected in batch 42.** This file first declared the second parameter `void *pad`.
 * `hudNotifyProcessSlotCallback` uses the same `+9540` field two more ways -- `* 28` as
 * an index into `0x3a18a0` and `<< 2` as an index into `0x241278` -- so it is an `int`.
 * `0x488d80` only ever does `0x1a5990 + $5 + 164` and loads one byte, so its own body
 * could never have settled it; a second call site was the only evidence available.
 *
 * ## THE TWO ARMS WRITE DIFFERENT VALUES TO THE SAME BYTE, THROUGH TWO ADDRESS BUILDS
 *
 *     addiu $2,$28,-6800 / addu $2,$17,$2 / sb $3,0($2)    ; 5   (mask hit)
 *     addiu $2,$28,-6800 / addu $2,$17,$2 / sb $0,0($2)    ; 0   (no hit)
 *
 * The address computation is duplicated per arm rather than hoisted, and only the
 * hit arm also clears `+452` of the `+9524` object.
 *
 * ## THE SLOT FIELDS ARE STAMPED LAST, AFTER THE NESTED CALL
 *
 * `+0x58 = 210`, `+0x5c = 200`, `+0x74 = -2`, `+0x78 = 30`, `+0x70 = 0`, and two
 * halfwords at `+0x48`/`+0x4a` cleared. `+0x74 = -2` is worth noting: the update pass
 * treats `+0x6c == -6` as the activation trigger and this is a different field.
 */
void hudNotifyInitializeSlotCallback_Metropolis(void *slot)
{
    char *s = (char *)slot;
    int index = (int)(((char *)slot - SLOT_BASE)) * 0x38e38e39;   /* exact /144 */
    int player;
    void *rec;
    char *state;
    int mask;

    index = index >> 4;
    player = index - 8;
    rec = vaGetMissionDef_Metropolis(player);

    mask = padMapMaskForControlScheme_Metropolis(8, *(int *)((char *)rec + 9540));
    mask |= 2;
    state = (char *)*(void **)((char *)rec + 9524);

    if ((*(int *)(state + 448) & mask) != 0) {
        *(int *)(state + 452) = 0;
        g_hudNotifyPlayerState[player] = 5;
    } else {
        g_hudNotifyPlayerState[player] = 0;
    }

    hudNotifyCoreInit_0x53a2b8(rec);

    *(int *)(s + 0x58) = 210;
    *(int *)(s + 0x5c) = 200;
    *(int *)(s + 0x74) = -2;
    *(int *)(s + 0x78) = 30;
    *(int *)(s + 0x70) = 0;
    *(short *)(s + 0x48) = 0;
    *(short *)(s + 0x4a) = 0;
}

/* matchHudDrawTimedTextMessagesCallback_Metropolis  0x5358c0  272 bytes / 68 instructions
 * name     : TSV name retained.
 * contract : (void) -> int      (always 0)
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `vaFontPrintFunc` is 2192 bytes and outside this batch, so its twelve
 *            argument lanes are named positionally.
 *
 * ## SIX FLOAT LANES, `$f12` THROUGH `$f17`
 *
 *     mov.s $f13,$f20 / $f14,$f22 / $f15,$f22 / $f16,$f21 / $f17,$f21
 *
 * with `$f12` a materialised `15.0f`. Two of them (`$f14`, `$f15`) are `1.0f` from one
 * register and two (`$f16`, `$f17`) are `0.0f` from another, both set up **before** the
 * loop and held across every call. `$f17` is past where the export stops; read the
 * `mov.s` block, not the decompilation.
 *
 * ## TWO CONSTANTS WITH THE TOP BIT SET, BOTH BUILT THE LONG WAY
 *
 *     dli  $4,0xb080 / dsll $4,$4,0x10 / ori $4,$4,0xffff    ; 0xb080ffff
 *     dli  $9,0x8000 / dsll $9,$9,0x10                       ; 0x80000000
 *
 * Neither can be `lui`/`ori` -- bit 31 is set in both. The second needs no `ori` at all
 * because its low half is zero, so it is a two-instruction `dli`/`dsll` with no third
 * step. Writing either constant plainly emits the wrong instructions.
 *
 * ## THE ROW POSITION IS `390 - (base + i) * 15`, WITH THE MULTIPLY AS SHIFT-MINUS-SELF
 *
 *     lw    $3,424($19)        ; 0x34f4c8, reloaded every iteration
 *     addu  $3,$3,$16
 *     sll   $2,$3,0x4
 *     subu  $2,$2,$3           ; * 15
 *     subu  $2,$18,$2          ; 390 - that
 *
 * so rows march **upward** from 390 as the index grows, and the base is a global the
 * loop re-reads every pass -- a callee could move every subsequent row.
 *
 * ## THE COUNT IS RE-READ EVERY ITERATION AND THE POINTER ADVANCES IN A DELAY SLOT
 *
 *     lw   $2,-27104($2)       ; 0x249620
 *     slt  $2,$16,$2
 *     bnez $2,loop
 *     addiu $17,$17,48         ; delay slot: always
 *
 * Because the count is reloaded, a message queued by `vaFontPrintFunc` (or anything it
 * calls) joins the same run -- the same live-count pattern the deferred-render queue
 * in the `func` cluster documents.
 *
 * Note the interaction with `matchHudQueueTimedTextMessage`'s missing bound: once the
 * count exceeds 8 it has already overwritten itself, and this loop then walks whatever
 * that left behind.
 *
 * ## IT SHARES THE ONE-SHOT SUPPRESS FLAG WITH THE REST OF THE HUD
 *
 * The first thing it does is read `0x248398` and return on nonzero -- the same global
 * `hudNotifyRenderSlotsAndFade` clears, and that `renderFrameViewPass`,
 * `uiRunHudUpdateCallbacks` and the other two `matchHudDraw*Callback`s also test. It
 * does **not** clear it.
 */
int matchHudDrawTimedTextMessagesCallback_Metropolis(void)
{
    char *msg = g_matchHudTimedText;
    int i = 0;

    if (g_hudSuppressOneFrame != 0) {
        return 0;
    }
    if (g_matchHudTimedTextCount <= 0) {
        return 0;
    }

    while (i < g_matchHudTimedTextCount) {
        float y = (float)(390 - (g_matchHudTimedTextRowBase + i) * 15);
        int len = strlenLike(msg);

        vaFontPrintFunc_Metropolis(0xb080ffffu, msg, len, 0, 0, 0x80000000u,
                                   15.0f, y, 1.0f, 1.0f, 0.0f, 0.0f);
        i++;
        msg += 48;
    }
    return 0;
}
