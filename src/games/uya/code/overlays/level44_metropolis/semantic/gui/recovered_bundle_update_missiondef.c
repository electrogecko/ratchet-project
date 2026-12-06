/* Recovered per-player HUD bundle mission-def update (Task 18, gui/hud/matchHud
 * cluster -- not linked). Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

/* Bundle offsets. Named by offset -- see batch 5. */
#define BU_ROOT        0      /* the bundle behaviour itself */
#define BU_BEH208      208
#define BU_BEH272      272
#define BU_BEH580      580
#define BU_BEH640      640
#define BU_ROW0        700    /* eight rows, stride 60 */
#define BU_ROW_STRIDE  60
#define BU_FLAG1480    1480
#define BU_FLAG1528    1528
#define BU_BEH1576     1576
#define BU_ICON0       1636   /* eight icons, stride 48 */
#define BU_ICON_STRIDE 48
#define BU_TRACK0      2024   /* six tween tracks, stride 136 */
#define BU_TRACK_STRIDE 136
#define BU_RESETCOUNT  2872
#define BU_RESETDONE   2876
#define BU_OVERRIDE    2880   /* byte */
#define BU_OVERRIDEVAL 2884

/* The 28-byte quick-select item record, as batch 42 reads it. */
#define IT_ENABLED  0
#define IT_ACTION   24

extern void *g_hudNotifyPromptTable[];   /* 0x2483c8 -- one word/player (batch 39) */
extern void *g_guiMissionDefBlock;       /* 0x242bd0 (batch 27's name) */
extern unsigned char g_weaponClasses[];  /* 0x3ba090, 128-byte entries */
extern unsigned char g_obfStoreB[];      /* 0x3a1200 -- stride 209, mod 418 */
extern unsigned char g_obfStoreE[];      /* 0x3b9b40 -- stride 129, mod 258 */
extern unsigned char g_padAltControls[]; /* 0x1a5990 + player, read at +164 */

extern void *vaGetMissionDef_Metropolis(int player);                     /* 0x4dfbe8 */
extern unsigned int *guiBehaviorGetColorPtr_Metropolis(void *o);         /* 0x4c55a8 */
extern void guiBehaviorSetVisibleFloat_Metropolis(void *o, int v);       /* 0x4c55f0 */
extern void guiProgressBarBehaviorSetStartVector_Metropolis(void *o, int x, int y);
                                                                         /* 0x4c5c68 */
extern void guiProgressBarBehaviorSetMaxValue_Metropolis(void *o, int v); /* 0x4c6380 */
extern void guiProgressBarBehaviorSetCurrentValue_Metropolis(void *o, int v);
                                                                         /* 0x4c6388 */
extern void guiIconSetVectorFromInts_0x4c6128(void *o, int x, int y);
extern void guiPromptRowLayout_0x4c6720(int player, int weapon, int *a, int *b, int *c);
extern void *guiMemoryMapPlayerSlice_0x4cba30(void *base, int player);
extern void guiTweenTrackUpdate_Metropolis(void *track, int v);          /* 0x4c85e0 */
extern void guiTweenTrackSetDirection_Metropolis(void *track, int dir);  /* 0x4c8590 */
extern void guiTweenTrackRewind_0x4c84e8(void *track);
extern int playerHasWeaponUpgradeBit_Metropolis(void *rec, int weapon);  /* 0x50c898 */

/* guiPlayerHudBundleUpdateMissionDef_Metropolis  0x4ca4a0  2472 bytes / 618 instructions
 * name     : TSV name retained.
 * contract : (void *bundle, int player) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x4c6720` is 324 bytes and its three out-parameters are named
 *            positionally, as batch 39 named them.  `g_weaponClasses` fields `+8`,
 *            `+30` and `+33` are transcribed by offset.  The two obfuscated decodes
 *            are written as the retail loop shape, not as a helper, because their
 *            *forms* differ (see below).
 *
 * ## THE SAME TABLE AS THE QUICK-SELECT WHEEL, DEREFERENCED ONE LEVEL LESS
 *
 *     hudNotifyProcessSlotCallback:  ((void **)table[player])[selector]
 *     this function:                 ((void **)table[player])[0]
 *
 * Batch 42 reads `g_hudNotifyPromptTable[player]` as an array of item arrays and picks
 * one with `g_quickSelectItemSelector[player]`; this function loads `lw $2,0($3)` and
 * stops -- it always takes list zero and never reads the selector at all.  Two
 * consumers of one table, two different depths.  Neither is a mistake in the other:
 * the wheel changes lists, the bundle renders the first.
 *
 * `0x2483c8` is formed **four times** in this function (0x4ca4e8, 0x4ca568, 0x4ca624,
 * 0x4ca9dc), each `lui`/`addiu`, never hoisted.
 *
 * ## THE CONTROL-SCHEME BYTE IS READ INLINE, NOT THROUGH `padMapMaskForControlScheme`
 *
 *     lui  $2,0x1a / addiu $2,$2,22928 / addu $2,$2,$4 / lbu $3,164($2)
 *
 * That is byte-for-byte the first four instructions of `0x488d80`, with `$4` =
 * `missionDef->+9540`.  It is the second independent proof that `+9540` is an `int`
 * index and not a pointer -- batch 42 corrected batch 20's signature on the strength of
 * two integer index uses, and this is a third.
 *
 * The two arms set `+1480` and `+1528` to opposite visibilities and are otherwise
 * identical; both are written out.
 *
 * ## EIGHT ICONS, THEN EIGHT ROWS, AND THE SECOND LOOP WALKS THE *PREVIOUS* INDEX
 *
 *     addiu $17,$22,-1
 *     addiu $2,$0,-1 / addiu $3,$0,7
 *     slt   $2,$2,$17            ; -1 < i-1, i.e. i >= 1
 *     movz  $17,$3,$2            ; writes 7 when that is FALSE
 *
 * `movz` writes when the condition register is **zero**, so row index `i` colours row
 * `i - 1`, and row 0 colours row 7.  Reading `movz` as `movn` gives the exactly wrong
 * wrap.  Every colour write in the second loop lands on `$17`, never on `$22`.
 *
 * ## THE ALPHA CHANNEL IS PLUMBED THROUGH SEVEN SEPARATE READ-MODIFY-WRITES
 *
 * Icon 0's colour byte 3 is read once (`lbu $3,3($2)` at 0x4ca94c) and then stamped
 * into: icons 1..7 in a seven-iteration loop, `+1480`, `+1528`, every row the second
 * loop touches, `+580`, and `+1576`.  Each is `and 0x00ffffff` / `or alpha<<24` / store.
 * The loop bound is worth stating exactly: `$17` starts at **6** and the decrement is in
 * the `jal` delay slot, so `bgez` runs the body **seven** times, for icons at
 * `+1684 .. +1972`.  Icon 0 at `+1636` supplies the alpha and is not written.
 *
 * ## ONE COLOUR WRITE IS NOT MASKED, AND IT IS THE ONE THAT LOOKS LIKE THE OTHERS
 *
 *     lw $3,36($29) / sw $3,0($2)            ; +272, whole word
 *     lw $3,0($2) / and / or / sw $3,0($2)   ; everywhere else
 *
 * `guiPromptRowLayout`'s third out-parameter is written into `+272`'s colour cell
 * **entire**, alpha included, at 0x4ca8e8 -- while the icon loop forty instructions
 * earlier takes the same out-parameter and masks it to `0x00ffffff` before merging.
 * The alpha `+272` gets here is overwritten again at the very bottom of the function by
 * the `movn` clamp, so the difference is invisible unless the clamp is skipped.
 *
 * ## TWO ALPHA CLAMPS THAT ARE `movn`, NOT `movz`
 *
 *     sltu $2,$16,$17 / movn $17,$16,$2        ; $17 = min($16, $17)
 *     sltu $4,$16,$18 / movn $18,$16,$4        ; $18 = min($16, $18)
 *
 * `$16` is the bundle's *own* alpha (`guiBehaviorGetColorPtr(bundle)`), so `+208` and
 * `+272` are clamped down to it but never raised.  Both comparisons are **unsigned** on
 * a value already masked to `0xff000000`, which is why they work at all.
 *
 * ## SIX TWEEN TRACKS, UPDATED FIVE-PLUS-ONE
 *
 * `+2024`, `+2160`, `+2296`, `+2432` and `+2568` are updated in one run at 0x4ca8ec ..
 * 0x4ca934; the sixth, `+2704`, is updated forty instructions later at 0x4caa10, its
 * pointer having been parked in a stack slot in the meantime.  The reset tail then
 * walks all six twice -- `guiTweenTrackSetDirection(track, -1)` six times, then
 * `0x4c84e8` six times.  A reader who counts the first run and stops finds five.
 *
 * `0x4c84e8` is itself worth a line: it loads `lwc1 $f0,24($4)` and never uses the
 * result before `sw $0,24($4)` clears the same word.  A dead load in a five-instruction
 * function.
 *
 * ## THE RESET COUNTDOWN STORES FROM A DELAY SLOT AND SKIPS THE STORE AT ZERO
 *
 *     beqz $2,exit / addiu $2,$2,-1        ; delay runs, result discarded
 *     bnez $2,exit / sw $2,2872($21)       ; delay runs, so this store is the only one
 *
 * At zero the decrement still executes and is then thrown away -- `+2872` is never
 * written with `-1`.  The reset also latches: `+2876` is compared with 1 and set to 1,
 * so the whole tail runs exactly once per bundle.
 *
 * ## THREE DIFFERENT OBFUSCATION STORES APPEAR IN ONE FUNCTION
 *
 *   | site | body | stride | step | modulus layer |
 *   |---|---|---|---|---|
 *   | icon ammo, `missionDef + weapon + 6754` | `0x3b9b40` | 129 (`sll 7` + `addu`) | 3 | yes |
 *   | row gate, `missionDef + weapon + 6738`  | `0x3a1200` | 209 (`mult`)           | 3 | yes |
 *   | probe, `missionDef + 6721`              | `0x3a1200` | 209                    | 3 | yes |
 *
 * Store E and Store B, in the same 618 instructions, distinguished only by the base
 * address and by whether the stride is a shift-add or a multiply.  Batch 42's decode in
 * `hudNotifyProcessSlotCallback` is Store A -- stride 255, step 5, **no** modulus layer.
 * Three of the hand-off's stores, three shapes, and the only thing that tells them apart
 * is the constant.
 *
 * The modulus is built the same way in all three of the ones here:
 *
 *     srl $4,$2,0x10 / xor $2,$2,$4 / sll $2,$2,0x10 / addiu $2,$2,1 / divu $0,$4,$2
 *
 * and the quotient is stored as a **word** then read back as a **halfword**
 * (`sw $4,4($29)` / `lhu $2,4($29)`), a round trip through the frame rather than an
 * `andi`.  The icon site then sign-extends it with `sll 16` / `sra 16`, so the ammo
 * count is a signed short.
 *
 * ## THE THIRD DECODE'S RESULT IS DISCARDED
 *
 *     divu $0,$4,$2 / mflo $4
 *     beqz $0,0x4cac7c
 *     sw   $4,4($29)             ; delay slot -- the only use of the quotient
 *
 * `$29+4` is overwritten by the next iteration's gather before anything reads it.  The
 * decode at `missionDef + 6721` therefore has no effect at all beyond touching the
 * store.  Twenty-three instructions that compute nothing.  Recorded rather than
 * removed: it is exactly the kind of block a later reader deletes as dead and then
 * cannot match.
 *
 * ## THE AMMO BAR IS CLAMPED TO 3 WHILE ITS MAXIMUM IS SET TO 5
 *
 *     jal 0x4c6380 / addiu $5,$0,5           ; SetMaxValue(5)
 *     ...
 *     slti $2,$5,4 / movz $5,$3,$2           ; $3 = 3
 *     jal 0x4c6388                           ; SetCurrentValue(...)
 *
 * `movz` again: 3 is written when `ammo < 4` is **false**.  So the bar's range is 0..5
 * and the value it is ever given is 0..3.  Both constants are transcribed.
 *
 * ## THE WEAPON CLASS LOOKUP HAS AN UPGRADE INDIRECTION
 *
 *     jal 0x50c898                            ; playerHasWeaponUpgradeBit(rec, weapon)
 *     lb  $4,33($3)                           ; g_weaponClasses[weapon].+33, SIGNED
 *     sll $4,$4,0x7                            ; use it as a class index instead
 *
 * With the upgrade bit the class record is re-selected through its own `+33` byte,
 * which is loaded `lb` and can therefore be negative.  Then `+30` is read as a signed
 * halfword and `movz $16,$0,$2` zeroes the weapon when it is 0.  Finally
 * `bundle->+2880` (a byte) can override the whole result with `bundle->+2884`.
 * Three chances to change the answer, and the last one ignores the first two.
 *
 * ## TWENTY-FOUR STACK SLOTS
 *
 * `$29+16..24` and `$29+28..36` are two separate three-word out-parameter groups for
 * two `0x4c6720` calls, and `$29+84/88/96` hold *pointers to* the second group -- set
 * once before the early-out branch and set again identically after it.  `$29+40`
 * through `$29+116` are spilled behaviour pointers.  208 bytes of frame for a function
 * whose only locals are an eight-byte decode buffer.
 */
void guiPlayerHudBundleUpdateMissionDef_Metropolis(void *bundle, int player)
{
    char *b = (char *)bundle;
    char *rec;
    char **list;
    char *items;
    int i;
    unsigned char buf[8];
    int outA, outB, outC;
    unsigned int alpha;
    unsigned int a208, a272, aSelf;
    int weapon;

    rec = (char *)vaGetMissionDef_Metropolis(player);
    list = (char **)&g_hudNotifyPromptTable[player];

    if (*list != 0 && rec != 0) {
        if (g_padAltControls[*(int *)(rec + 9540) + 164] == 0) {
            guiBehaviorSetVisibleFloat_Metropolis(b + BU_FLAG1480, 1);
            guiBehaviorSetVisibleFloat_Metropolis(b + BU_FLAG1528, 0);
        } else {
            guiBehaviorSetVisibleFloat_Metropolis(b + BU_FLAG1480, 0);
            guiBehaviorSetVisibleFloat_Metropolis(b + BU_FLAG1528, 1);
        }

        for (i = 0; i < 8; i++) {
            char *icon = b + BU_ICON0 + i * BU_ICON_STRIDE;
            char *bar;

            items = *(char **)(*list);
            if (*(int *)(items + i * 28 + IT_ENABLED) == 0) {
                guiBehaviorSetVisibleFloat_Metropolis(icon, 0);
            } else {
                guiBehaviorSetVisibleFloat_Metropolis(icon, 1);
                items = *(char **)(*list);
                guiIconSetVectorFromInts_0x4c6128(
                    icon, *(int *)(items + i * 28 + IT_ENABLED), 0);
            }

            bar = (char *)guiMemoryMapPlayerSlice_0x4cba30(
                      (char *)g_guiMissionDefBlock + 0x1fca8, player)
                  + i * 60;
            guiBehaviorSetVisibleFloat_Metropolis(bar, 0);

            items = *(char **)(*list);
            weapon = *(int *)(items + i * 28 + IT_ACTION);
            if (weapon <= 0)
                continue;

            outA = 0;
            outB = 0;
            outC = 0;
            items = *(char **)(*list);
            guiPromptRowLayout_0x4c6720(player,
                                        *(int *)(items + i * 28 + IT_ACTION),
                                        &outA, &outB, &outC);

            {
                unsigned int *c = guiBehaviorGetColorPtr_Metropolis(
                                      b + BU_ICON0 + i * BU_ICON_STRIDE);
                *c = (*c & 0xff000000u) | ((unsigned int)outC & 0x00ffffffu);
            }

            bar = (char *)guiMemoryMapPlayerSlice_0x4cba30(
                      (char *)g_guiMissionDefBlock + 0x1fca8, player)
                  + i * 60;
            guiBehaviorSetVisibleFloat_Metropolis(bar, 1);
            guiProgressBarBehaviorSetStartVector_Metropolis(bar, outA, outB);
            guiProgressBarBehaviorSetMaxValue_Metropolis(bar, 100);
            guiProgressBarBehaviorSetCurrentValue_Metropolis(bar, 100);

            items = *(char **)(*list);
            weapon = *(int *)(items + i * 28 + IT_ACTION);
            if (g_weaponClasses[weapon * 128 + 8] == 0)
                continue;

            guiProgressBarBehaviorSetMaxValue_Metropolis(bar, 5);

            items = *(char **)(*list);
            weapon = *(int *)(items + i * 28 + IT_ACTION);
            {
                unsigned char *marker = (unsigned char *)(rec + weapon + 6754);
                int ammo = 0;

                if (*marker != 0) {
                    int row = ((int)(unsigned int)marker - *marker) & 7;
                    int body = *marker + 1;
                    int k, key, value, hi, mod;

                    for (k = 0; k < 24; k += 3)
                        buf[k / 3] = g_obfStoreE[body + (((row + k) & 7) * 129)];
                    key = *(int *)&buf[0] ^ (int)(unsigned int)marker;
                    value = *(int *)&buf[4] ^ key;
                    *(int *)&buf[0] = key;
                    hi = (int)((unsigned int)value >> 16);
                    mod = (int)(((unsigned int)(value ^ hi)) << 16) + 1;
                    *(int *)&buf[4] = (int)((unsigned int)hi / (unsigned int)mod);
                    ammo = *(unsigned short *)&buf[4];
                }
                ammo = (int)(short)ammo;
                guiProgressBarBehaviorSetCurrentValue_Metropolis(
                    bar, ammo < 4 ? ammo : 3);
            }
        }
    }

    /* -------- second phase: the bundle's own weapon and the eight rows -------- */

    weapon = *(int *)(rec + 1144);   /* the mission-def's field, not the bundle's */
    if (playerHasWeaponUpgradeBit_Metropolis(rec, weapon) != 0) {
        int cls = *(signed char *)&g_weaponClasses[weapon * 128 + 33];
        if (*(short *)&g_weaponClasses[cls * 128 + 30] == 0)
            weapon = 0;
    } else {
        if (*(short *)&g_weaponClasses[weapon * 128 + 30] == 0)
            weapon = 0;
    }
    if (*(unsigned char *)(b + BU_OVERRIDE) != 0)
        weapon = *(int *)(b + BU_OVERRIDEVAL);

    outA = 0;
    outB = 0;
    outC = 0;
    guiPromptRowLayout_0x4c6720(player, weapon, &outA, &outB, &outC);
    *guiBehaviorGetColorPtr_Metropolis(b + BU_BEH272) = (unsigned int)outC;

    guiTweenTrackUpdate_Metropolis(b + BU_TRACK0 + 0 * BU_TRACK_STRIDE, 1);
    guiTweenTrackUpdate_Metropolis(b + BU_TRACK0 + 1 * BU_TRACK_STRIDE, 1);
    guiTweenTrackUpdate_Metropolis(b + BU_TRACK0 + 2 * BU_TRACK_STRIDE, 1);
    guiTweenTrackUpdate_Metropolis(b + BU_TRACK0 + 3 * BU_TRACK_STRIDE, 1);
    guiTweenTrackUpdate_Metropolis(b + BU_TRACK0 + 4 * BU_TRACK_STRIDE, 1);

    alpha = (unsigned int)
            (((unsigned char *)guiBehaviorGetColorPtr_Metropolis(b + BU_ICON0))[3])
            << 24;

    /* Seven iterations, icons 1..7; icon 0 supplied the alpha. */
    {
        char *icon = b + BU_ICON0 + BU_ICON_STRIDE;
        int n = 6;

        do {
            unsigned int *c = guiBehaviorGetColorPtr_Metropolis(icon);
            n = n - 1;
            icon = icon + BU_ICON_STRIDE;
            *c = (*c & 0x00ffffffu) | alpha;
        } while (n >= 0);
    }
    {
        unsigned int *c = guiBehaviorGetColorPtr_Metropolis(b + BU_FLAG1480);
        *c = (*c & 0x00ffffffu) | alpha;
    }
    {
        unsigned int *c = guiBehaviorGetColorPtr_Metropolis(b + BU_FLAG1528);
        *c = (*c & 0x00ffffffu) | alpha;
    }

    /* The sixth track, updated well after the other five. */
    guiTweenTrackUpdate_Metropolis(b + BU_TRACK0 + 5 * BU_TRACK_STRIDE, 1);

    {
        unsigned int rowAlpha =
            *guiBehaviorGetColorPtr_Metropolis(b + BU_ROW0) & 0xff000000u;

        for (i = 0; i < 8; i++) {
            int prev = (i >= 1) ? i - 1 : 7;
            unsigned int *c;

            if (*list == 0)
                goto stamp;              /* not `break` -- 0x4caa54 lands in the stamp */
            items = *(char **)(*list);
            if (*(int *)(items + i * 28 + IT_ENABLED) == 0)
                goto stamp;

            rec = (char *)vaGetMissionDef_Metropolis(player);
            items = *(char **)(*list);
            weapon = *(int *)(items + i * 28 + IT_ACTION);
            if (!(weapon > 0 && g_weaponClasses[weapon * 128 + 8] != 0)) {
                *guiBehaviorGetColorPtr_Metropolis(
                    b + BU_ROW0 + prev * BU_ROW_STRIDE) = 0x331465b7u;
                goto stamp;
            }

            {
                unsigned char *marker = (unsigned char *)(rec + weapon + 6738);
                int gate = 0;

                if (*marker != 0) {
                    int row = ((int)(unsigned int)marker - *marker) & 7;
                    int body = *marker + 1;
                    int k, key, value, hi, mod;

                    for (k = 0; k < 24; k += 3)
                        buf[k / 3] = g_obfStoreB[body + (((row + k) & 7) * 209)];
                    key = *(int *)&buf[0] ^ (int)(unsigned int)marker;
                    value = *(int *)&buf[4] ^ key;
                    *(int *)&buf[0] = key;
                    hi = (int)((unsigned int)value >> 16);
                    mod = (int)(((unsigned int)(value ^ hi)) << 16) + 1;
                    *(int *)&buf[4] = (int)((unsigned int)hi / (unsigned int)mod);
                    gate = *(unsigned short *)&buf[4];
                }

                if (gate == 0) {
                    items = *(char **)(*list);
                    weapon = *(int *)(items + i * 28 + IT_ACTION);
                    if (*(short *)&g_weaponClasses[weapon * 128 + 30] != 0) {
                        *guiBehaviorGetColorPtr_Metropolis(
                            b + BU_ROW0 + prev * BU_ROW_STRIDE) = 0x70202080u;
                    } else {
                        *guiBehaviorGetColorPtr_Metropolis(
                            b + BU_ROW0 + prev * BU_ROW_STRIDE) = 0x331465b7u;
                    }
                } else {
                    *guiBehaviorGetColorPtr_Metropolis(
                        b + BU_ROW0 + prev * BU_ROW_STRIDE) = 0x331465b7u;
                }
            }

            /* The probe.  Its quotient is stored to the frame and never read. */
            {
                unsigned char *marker = (unsigned char *)(rec + 6721);

                if (*marker != 0) {
                    int row = ((int)(unsigned int)marker - *marker) & 7;
                    int body = *marker + 1;
                    int k, key, value, hi, mod;

                    for (k = 0; k < 24; k += 3)
                        buf[k / 3] = g_obfStoreB[body + (((row + k) & 7) * 209)];
                    key = *(int *)&buf[0] ^ (int)(unsigned int)marker;
                    value = *(int *)&buf[4] ^ key;
                    *(int *)&buf[0] = key;
                    hi = (int)((unsigned int)value >> 16);
                    mod = (int)(((unsigned int)(value ^ hi)) << 16) + 1;
                    *(int *)&buf[4] = (int)((unsigned int)hi / (unsigned int)mod);
                }
            }

        stamp:
            c = guiBehaviorGetColorPtr_Metropolis(b + BU_ROW0 + prev * BU_ROW_STRIDE);
            *c = (*c & 0x00ffffffu) | (rowAlpha & 0xff000000u);
        }
        alpha = rowAlpha & 0xff000000u;
    }

    {
        unsigned int *c = guiBehaviorGetColorPtr_Metropolis(b + BU_BEH580);
        *c = (*c & 0x00ffffffu) | alpha;
    }
    {
        unsigned int a640 =
            *guiBehaviorGetColorPtr_Metropolis(b + BU_BEH640) & 0xff000000u;
        unsigned int *c = guiBehaviorGetColorPtr_Metropolis(b + BU_BEH1576);
        *c = (*c & 0x00ffffffu) | a640;
    }
    a208 = *guiBehaviorGetColorPtr_Metropolis(b + BU_BEH208) & 0xff000000u;
    a272 = *guiBehaviorGetColorPtr_Metropolis(b + BU_BEH272) & 0xff000000u;
    aSelf = *guiBehaviorGetColorPtr_Metropolis(b + BU_ROOT) & 0xff000000u;

    if (aSelf < a208)
        a208 = aSelf;
    if (aSelf < a272)
        a272 = aSelf;
    {
        unsigned int *c = guiBehaviorGetColorPtr_Metropolis(b + BU_BEH208);
        *c = (*c & 0x00ffffffu) | a208;
    }
    {
        unsigned int *c = guiBehaviorGetColorPtr_Metropolis(b + BU_BEH272);
        *c = (*c & 0x00ffffffu) | a272;
    }

    if (*(int *)(b + BU_RESETCOUNT) == 0)
        return;
    *(int *)(b + BU_RESETCOUNT) = *(int *)(b + BU_RESETCOUNT) - 1;
    if (*(int *)(b + BU_RESETCOUNT) != 0)
        return;
    if (*(int *)(b + BU_RESETDONE) == 1)
        return;
    *(int *)(b + BU_RESETDONE) = 1;

    guiBehaviorSetVisibleFloat_Metropolis(b + BU_BEH1576, 0);

    /* Twelve calls, written out.  Retail sources each pointer from its own stack slot,
     * so these were never an array in the source either. */
    guiTweenTrackSetDirection_Metropolis(b + BU_TRACK0 + 0 * BU_TRACK_STRIDE, -1);
    guiTweenTrackSetDirection_Metropolis(b + BU_TRACK0 + 1 * BU_TRACK_STRIDE, -1);
    guiTweenTrackSetDirection_Metropolis(b + BU_TRACK0 + 2 * BU_TRACK_STRIDE, -1);
    guiTweenTrackSetDirection_Metropolis(b + BU_TRACK0 + 3 * BU_TRACK_STRIDE, -1);
    guiTweenTrackSetDirection_Metropolis(b + BU_TRACK0 + 4 * BU_TRACK_STRIDE, -1);
    guiTweenTrackSetDirection_Metropolis(b + BU_TRACK0 + 5 * BU_TRACK_STRIDE, -1);

    guiTweenTrackRewind_0x4c84e8(b + BU_TRACK0 + 0 * BU_TRACK_STRIDE);
    guiTweenTrackRewind_0x4c84e8(b + BU_TRACK0 + 1 * BU_TRACK_STRIDE);
    guiTweenTrackRewind_0x4c84e8(b + BU_TRACK0 + 2 * BU_TRACK_STRIDE);
    guiTweenTrackRewind_0x4c84e8(b + BU_TRACK0 + 3 * BU_TRACK_STRIDE);
    guiTweenTrackRewind_0x4c84e8(b + BU_TRACK0 + 4 * BU_TRACK_STRIDE);
    guiTweenTrackRewind_0x4c84e8(b + BU_TRACK0 + 5 * BU_TRACK_STRIDE);
}
