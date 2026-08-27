/* Recovered match-HUD per-player status refresh, team-status panel and match timer
 * (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

extern int *g_playerCountPtr;             /* 0x2412a0 -- a POINTER to the count */
extern void *g_matchStatePtr;             /* 0x2417c0 */
extern unsigned char g_netGameplayBlock[];/* 0x34f2e0 */
extern int g_hudActorTable[];             /* 0x2404f0 -- one word per rec->+9417 */
extern unsigned char g_hudActorPool[];    /* 0x1fc830 -- 496-byte records */
extern unsigned char g_weaponClasses[];   /* 0x3ba090, 128-byte entries */
extern unsigned char g_obfStoreA[];       /* 0x3b6fe0 -- stride 255, step 5, no divide */
extern unsigned char g_obfStoreB[];       /* 0x3a1200 -- stride 209, step 3, divide */
extern int g_teamMeterCur[2];             /* 0x246648 -- gp-6904 */
extern int g_teamMeterTimer[2];           /* 0x246628 -- gp-6936 */
extern int g_teamMeterReload;             /* 0x246668 -- gp-6872 */
extern int g_teamMeterPeriod;             /* 0x24666c -- gp-6868 */

extern void *vaGetMissionDef_Metropolis(int player);                     /* 0x4dfbe8 */
extern int playerGetEquippedWeaponSlot_Metropolis(void *rec);            /* 0x4e4f70 */
extern int playerHasWeaponUpgradeBit_Metropolis(void *rec, int weapon);  /* 0x50c898 */
extern void hudQueuePlayerNotice_0x49bac0(int code, void *rec);
extern void uiSetPlayerStatusSlot_0x49ef38(int id, int flag, int slot, int actor);
extern void uiFormatPlayerStatusAmmoText_Metropolis(int a, int b, int actor);
                                                                         /* 0x49f4a8 */
extern void uiShowPlayerStatusHud_Metropolis(int actor, int mode);       /* 0x49eeb0 */
extern void uiSetPlayerStatusWeaponIcon_Metropolis(int id, int a, int b);/* 0x49f360 */
extern void uiRefreshPlayerStatusWeaponMeter_Metropolis(int weapon, void *rec);
                                                                         /* 0x49f568 */
extern void uiShowTeamStatusHud_Metropolis(int mode, float *a, float *b);/* 0x49d490 */
extern void uiShowRadarInsetTwoPanel_Metropolis(int mode);               /* 0x4a3240 */
extern void uiShowRadarInsetSinglePanel_Metropolis(int mode);            /* 0x4a32d8 */
extern void uiShowMatchTimerHud_Metropolis(int player, int mode);        /* 0x4a6718 */
extern void uiHideMatchTimerHud_Metropolis(void);                        /* 0x4a6680 */
extern int uiGetPlayerRosterSecondaryFlagCompat_Metropolis(int player);  /* 0x53c6b0 */
extern void uiSetPlayerRosterSecondaryFlagCompat_Metropolis(int player, int v);
                                                                         /* 0x53c6f8 */
extern int uiHasPlayerRosterHudRequestCompat_Metropolis(int player);     /* 0x53c748 */
extern void uiUpdatePlayerRosterHudVisibilityCompat_Metropolis(int player, int mode);
                                                                         /* 0x53c790 */
extern void hudTickPlayerPanel_0x4a4ad0(int player, int mode);
extern int vaFastDecTimeByte_Metropolis(void *timer);                    /* 0x451bd8 */
extern int vaFastDecTimeInt_Metropolis(void *timer);                     /* 0x451b78 */

/* matchHudUpdateTeamStatusAndTimer_Metropolis  0x539750  2592 bytes / 648 instructions
 * name     : TSV name retained.
 * contract : (void) -> void
 * confidence: medium
 * matchable: NO -- mechanical retail classes: multiply-accumulate:madd; evidence: `madd` / `madd.s` / `adda.s` — NO
 * hand_reason: yes -- but see the `madd` section; the triage script does not test for it
 * risks    : `0x49ef38` is 1060 bytes and its four arguments are named positionally.
 *            The `+764` / `+720` / `+980` / `+988` chain off `rec->+9512` and the
 *            `+296` / `+264` / `+328` floats off `0x34f2e0 + 524` are transcribed by
 *            offset.  `0x49bac0`'s first argument takes 0, 10 and `rec->+9492` (which
 *            is 360) at four call sites, so it is not a small enum; left unnamed.
 *
 * ## `mtlo` + `madd` IS COMPILER OUTPUT, AND THE TRIAGE SCRIPT CANNOT SEE IT
 *
 *     lui  $3,0x20 / addiu $3,$3,-14288       ; 0x1fc830
 *     mtlo $3
 *     madd $2,$2,$6                           ; $6 = 496
 *     lbu  $3,77($2)
 *
 * `madd rd,rs,rt` on the R5900 does `LO += rs*rt` and copies LO to `rd`, so seeding LO
 * with the base turns `base + i * 496` into two instructions.  It looks hand-written and
 * it is not: `tmp/18-gui-hud/triage.py` inherits `scan_untranslatable`'s `MMI` regex,
 * which covers `plzcw`/`pext*`/`pmin*` and **not** `madd`, `msub`, `mtlo` or `mthi`.
 * I checked rather than assumed -- **40 sites (20 `madd` + 20 `mtlo`, perfectly paired)
 * across the overlay in 12 functions**, every one an ordinary named game function
 * (`cameraResetGlobalState`, `vehicleChildUpdateSeatInteractions`,
 * `shieldEffectUpdate`).  A hand-written leaf would not be spread like that.
 * `matchable: yes` stands, but the tell set has a hole and this is the record of it.
 *
 * The R5900 **second pipeline** (`mult1`, `div1`, `mflo1`) would be a genuine tell --
 * no C spelling reaches it.  It has **0 sites** in this overlay.  Checked, not assumed.
 *
 * **The first version of this note said "49 sites in 17 functions" and was wrong.** The
 * probe regex ended `\b`, and `.` is a non-word character, so `madd\b` also matched
 * `madd.s` -- the *floating-point* accumulate -- 9 times.  Same shape as the two earlier
 * miscounts in this cluster (a tab-vs-space split that silently zeroed `$at`, and a
 * non-greedy optional group that silently skipped every line of an audit): the detector
 * answered a slightly different question than the one asked, and only a second count
 * caught it.  The conclusion did not move; the number did.
 *
 * ## A 64-BIT LOAD OF A FIELD EVERYTHING ELSE READS 32 BITS WIDE
 *
 *     dli   $4,0xa000
 *     dsll  $4,$4,0x1b                        ; 0xa000 << 27 = 0x50000000000
 *     ld    $3,448($2)
 *     and   $3,$3,$4
 *     sltu  $3,$0,$3
 *     dsll32 $7,$3,0x0 / dsra32 $7,$7,0x0     ; sign-extend the 0/1 back to 32 bits
 *
 * `rec->+9524`'s `+448` is the pad-state word batch 20 and batch 42 both read with
 * `lw`.  Here it is loaded **64 bits wide** and masked against bits 42 and 44, so the
 * upper half carries buttons the 32-bit readers cannot see.  This is the only site in
 * the cluster that does it.
 *
 * The `dsll32`/`dsra32` pair is the third sign-extension form the cluster notes
 * describe, used here on a value that is already 0 or 1 -- the compiler widening an
 * `sltu` result to satisfy a 32-bit consumer, not a value that needs it.
 *
 * ## THE BUTTON TEST HAS FOUR ARMS AND THEY DISAGREE ABOUT WHICH BIT
 *
 *   | `pool[+77]` | source | bit |
 *   |---|---|---|
 *   | 0 | `rec->+9524`'s `+452`, `sra 8`  | 8  |
 *   | 1 | `rec->+9524`'s `+452`, `sra 10` | 10 |
 *   | 2 | `rec->+9524`'s `+448`, 64-bit   | 42 and 44 |
 *   | other | nothing -- `$7` stays 0 | -- |
 *
 * Two arms shift the same word by different amounts, the third reads a different field
 * at a different width, and the fall-through leaves the flag clear.  The dispatch is
 * three `beqzl`/`beql` branch-likelies whose delay slots load `rec->+9524` for the arm
 * they jump to, so each arm's first instruction is already done when it starts.
 *
 * ## THREE OBFUSCATED DECODES OF STORE B AND ONE OF STORE A, IN ONE FUNCTION
 *
 *   | site | body | stride | step | modulus |
 *   |---|---|---|---|---|
 *   | `rec + i + 6706`      | `0x3a1200` | 209 | 3 | yes |
 *   | `rec + 6721`          | `0x3a1200` | 209 | 3 | yes |
 *   | `rec + weapon + 6738` | `0x3a1200` | 209 | 3 | yes |
 *   | `rec + 6628`          | `0x3b6fe0` | 255 | 5 | **no** |
 *
 * Batch 43 found the same Store B triple in `guiPlayerHudBundleUpdateMissionDef` with a
 * Store E alongside; here the fourth is Store A -- stride 255 built `sll 8` then `subu`,
 * step 5, bounded at 40, and no divide layer at all, so its value is the raw XOR.  It
 * is tested `xori $2,$3,0x31` -- state **0x31**, where batch 42's Store A decode tested
 * **0x14**.  Same store, same shape, different constant.
 *
 * The first of the four reads its quotient back as **one byte** (`lbu $2,36($29)`) while
 * the other three read a halfword (`lhu`).  Same eight-byte frame slot, same decode,
 * three different widths across this function and batch 43's.  A helper that returned a
 * fixed width would get one of them wrong.
 *
 * ## THE SECOND DECODE'S RESULT IS SHIFTED BY A VALUE THAT CAME OUT OF THE FIRST
 *
 *     srav $5,$5,$17                          ; variable shift
 *     andi $5,$5,0x1
 *
 * `$17` is the weapon id the `+6706` decode produced and `$5` is the `+6721` decode's
 * halfword, so bit `weapon` of one obfuscated word gates the slot.  `srav` on a
 * sign-extended short means bit 31 replicates for shifts past the top -- unguarded.
 *
 * ## THE THREE-SLOT LOOP ONLY DOES ITS SECOND HALF ON SLOT ZERO
 *
 *     bnezl $18,0x539bcc / daddu $18,$23,$0
 *
 * Slots 1 and 2 stop right after `0x49ef38` and jump to the increment; only slot 0 goes
 * on to the ammo text, the weapon meter and the `+8` class check.  A reader who assumes
 * three identical iterations gets three times the work.
 *
 * ## `+980` AND `+988` ARE READ THROUGH TWO DIFFERENT REGISTER CHAINS
 *
 *     lw $3,720($4) / lw $2,104($3) / lw $17,980($2)      ; rec->+9548 in {3,5}
 *     lw $3,104($2) / lw $17,988($3)                      ; otherwise
 *
 * Two fields eight bytes apart, reached by the same two hops, written out separately
 * because the second arm's first load is already in the `bnel` delay slot.  `$19`
 * differs too -- 8 on the first arm, 5 on the second.
 *
 * ## `$18` IS ASSIGNED 0xed36 AND THEN UNCONDITIONALLY OVERWRITTEN
 *
 *     bne  $3,$2,0x539848 / dli $18,0xed36     ; delay slot, always runs
 *     beq  $3,$19,0x539828 / dli $18,0xed37    ; delay slot, always runs
 *
 * On the `+764 == 1` path the first value never survives -- 0xed36 is only ever the
 * live value when `+764` is neither 1 nor 2.  Three message ids, 0xed36 / 0xed37 /
 * 0xed4b, and only the delay-slot ordering says which one wins.
 *
 * ## TWO REGISTERS WALK ONE ARRAY
 *
 *     daddu $19,$20,$0                         ; $19 = $20 on entry
 *     ... addiu $20,$20,4 ... addiu $19,$19,4
 *
 * `$19` carries the load/store of `g_teamMeterCur` and `$20` carries the same address
 * into `vaFastDecTimeInt`.  They are equal on every iteration and both are incremented.
 * The loop runs **two** times: `$20` starts at `gp-6904` and the bound `0x246650` is
 * eight bytes on.  Two teams.
 *
 * ## THE DENOMINATOR IS A `max`, THE RATIOS ARE `min`, AND ALL FOUR ARE BRANCH PAIRS
 *
 *     c.lt.s $f0,$f2 / bc1f  ... / mov.s $f1,$f0   (delay) / mov.s $f1,$f2
 *     c.lt.s $f0,$f2 / bc1tl ... / mov.s $f0,$f2   (delay)
 *
 * The first pair is a **max** -- the delay slot runs on both paths and the fall-through
 * overwrites it -- and the second is the branch-likely form of the same thing.  Reading
 * either as the other inverts the clamp.  `[*0x2417c0 + 408]` is an `lb`, so a positive
 * value replaces the whole computed denominator and a zero or negative one falls into
 * the three-way max against 3.0f.
 *
 * ## THE FRAME MAP, BECAUSE TWO SLOTS ARE PASSED OUT BY ADDRESS
 *
 *   | slot | contents |
 *   |---|---|
 *   | `$29+0`, `+4`   | the two team ratios -- passed to `0x49d490` as `$5` |
 *   | `$29+16`, `+20` | the two team meters -- passed to `0x49d490` as `$6` |
 *   | `$29+32 .. +39` | the obfuscation gather buffer |
 *   | `$29+48`        | "some player had `+9496` set" |
 *   | `$29+52`        | the *next* player index |
 *
 * `$30` holds the current index throughout the body and is reloaded from `$29+52` only
 * at the loop bottom, so every roster call inside takes `$30` and not the incremented
 * value.  Getting that backwards shifts every per-player HUD call by one player.
 *
 * ## THE TAIL TAKES A SHORTCUT THROUGH A TEST IT WOULD HAVE FAILED ANYWAY
 *
 *     bne $3,$4,0x53a0d0        ; count != 2, from the team-status guard
 *
 * That jumps straight into the *single-panel* arm of the radar-inset chain, skipping
 * the `count == 2` test at 0x53a0a8 -- which could not have passed.  The C below writes
 * the chain as an if/else because the shortcut is not observable; the instruction count
 * is not the same.
 *
 * ## THE TWO ELIDED WORDS ARE FPU PADDING
 *
 * One gap of two zero words at 0x53a01c, between `sw $0,20($29)` and `div.s`.  Same
 * cause as batch 42's ten: GCC padding the EE's FP latency, no timing meaning.
 */
void matchHudUpdateTeamStatusAndTimer_Metropolis(void)
{
    float ratio[2];
    float meter[2];
    unsigned char buf[8];
    int anyLocal = 0;
    int player = 0;
    int next = 0;         /* the frame slot at $29+52; $30 keeps the current index */
    int haveState = 1;
    char *rec;
    char *cls;
    int weaponSlot;
    int i;

    while (player < *g_playerCountPtr) {
        int msgId, textA, textB;

        rec = (char *)vaGetMissionDef_Metropolis(player);

        if (*(unsigned char *)(rec + 9496) != 0) {
            hudQueuePlayerNotice_0x49bac0(0, rec);
            next = player + 1;
            anyLocal = 1;
            player = next;
            continue;
        }

        weaponSlot = playerGetEquippedWeaponSlot_Metropolis(rec);
        cls = 0;
        if (weaponSlot != -1)
            cls = (char *)&g_weaponClasses[weaponSlot * 128];

        if (*(void **)(rec + 9512) != 0) {
            char *st = (char *)*(void **)(rec + 9512);

            msgId = 0xed36;
            textB = 5;
            if (*(short *)(st + 764) == 1) {
                msgId = 0xed37;
                if (*(int *)(rec + 9548) == 5 || *(int *)(rec + 9548) == 3) {
                    textB = 8;
                    textA = *(int *)(*(char **)(*(char **)(st + 720) + 104) + 980);
                } else {
                    textA = *(int *)(*(char **)(*(char **)(st + 720) + 104) + 988);
                }
            } else {
                if (*(short *)(st + 764) == 2)
                    msgId = 0xed4b;
                textA = 5;
            }

            uiSetPlayerStatusSlot_0x49ef38(msgId, 0, 0,
                                           *(unsigned char *)(rec + 9417));
            next = player + 1;
            uiSetPlayerStatusSlot_0x49ef38(-1, 0, 1,
                                           *(unsigned char *)(rec + 9417));
            uiFormatPlayerStatusAmmoText_Metropolis(textA, textB,
                                                    *(unsigned char *)(rec + 9417));
            uiShowPlayerStatusHud_Metropolis(*(unsigned char *)(rec + 9417), 10);
            hudQueuePlayerNotice_0x49bac0(10, rec);
            st = (char *)*(void **)(rec + 9512);
            uiSetPlayerStatusWeaponIcon_Metropolis(msgId,
                                                   *(int *)(st + 728) != 0,
                                                   *(int *)(st + 732) != 0);
            goto afterSlots;
        }

        next = player + 1;
        if (cls == 0)
            goto afterSlots;

        for (i = 0; i < 3; i++) {
            unsigned char *marker = (unsigned char *)(rec + i + 6706);
            int weapon = 0;
            int bit;
            char *wc;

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
                weapon = buf[4];          /* `lbu`, not `lhu` -- one byte here */
            }

            if (weapon == 0) {
                uiSetPlayerStatusSlot_0x49ef38(0, 0, i,
                                               *(unsigned char *)(rec + 9417));
                continue;
            }

            if (playerHasWeaponUpgradeBit_Metropolis(rec, weapon) != 0)
                wc = (char *)&g_weaponClasses[
                         (int)*(signed char *)&g_weaponClasses[weapon * 128 + 33] * 128];
            else
                wc = (char *)&g_weaponClasses[weapon * 128];

            {
                unsigned char *m2 = (unsigned char *)(rec + 6721);
                int gate = 0;

                if (*m2 != 0) {
                    int row = ((int)(unsigned int)m2 - *m2) & 7;
                    int body = *m2 + 1;
                    int k, key, value, hi, mod;

                    for (k = 0; k < 24; k += 3)
                        buf[k / 3] = g_obfStoreB[body + (((row + k) & 7) * 209)];
                    key = *(int *)&buf[0] ^ (int)(unsigned int)m2;
                    value = *(int *)&buf[4] ^ key;
                    *(int *)&buf[0] = key;
                    hi = (int)((unsigned int)value >> 16);
                    mod = (int)(((unsigned int)(value ^ hi)) << 16) + 1;
                    *(int *)&buf[4] = (int)((unsigned int)hi / (unsigned int)mod);
                    gate = *(unsigned short *)&buf[4];
                }
                bit = ((int)(short)gate >> weapon) & 1;
            }

            uiSetPlayerStatusSlot_0x49ef38(*(unsigned short *)(wc + 18), bit, i,
                                           *(unsigned char *)(rec + 9417));
            if (i != 0)
                continue;

            if (weapon != 9) {
                unsigned char *m3 = (unsigned char *)(rec + weapon + 6738);
                int amount = 0;
                char *wc2;

                if (*m3 != 0) {
                    int row = ((int)(unsigned int)m3 - *m3) & 7;
                    int body = *m3 + 1;
                    int k, key, value, hi, mod;

                    for (k = 0; k < 24; k += 3)
                        buf[k / 3] = g_obfStoreB[body + (((row + k) & 7) * 209)];
                    key = *(int *)&buf[0] ^ (int)(unsigned int)m3;
                    value = *(int *)&buf[4] ^ key;
                    *(int *)&buf[0] = key;
                    hi = (int)((unsigned int)value >> 16);
                    mod = (int)(((unsigned int)(value ^ hi)) << 16) + 1;
                    *(int *)&buf[4] = (int)((unsigned int)hi / (unsigned int)mod);
                    amount = *(unsigned short *)&buf[4];
                }
                amount = (int)(short)amount;

                if (playerHasWeaponUpgradeBit_Metropolis(rec, weapon) != 0)
                    wc2 = (char *)&g_weaponClasses[
                              (int)*(signed char *)&g_weaponClasses[weapon * 128 + 33]
                              * 128];
                else
                    wc2 = (char *)&g_weaponClasses[weapon * 128];

                uiFormatPlayerStatusAmmoText_Metropolis(
                    amount, *(short *)(wc2 + 30), *(unsigned char *)(rec + 9417));
            }

            uiRefreshPlayerStatusWeaponMeter_Metropolis(weapon, rec);
            if (g_weaponClasses[weaponSlot * 128 + 8] != 0 || weaponSlot == 12)
                uiShowPlayerStatusHud_Metropolis(*(unsigned char *)(rec + 9417), 10);
        }

    afterSlots:
        if (*(int *)(rec + 9492) == 0 &&
            (*(int *)((char *)*(void **)(rec + 9524) + 420) & 0x200) != 0) {
            unsigned char *marker = (unsigned char *)(rec + 6628);
            int state = 0;

            if (*marker != 0) {
                int row = ((int)(unsigned int)marker - *marker) & 7;
                int body = *marker + 1;
                int k, key;

                for (k = 0; k < 40; k += 5)
                    buf[k / 5] = g_obfStoreA[body + (((row + k) & 7) * 255)];
                key = *(int *)&buf[0] ^ (int)(unsigned int)marker;
                state = *(int *)&buf[4] ^ key;
                *(int *)&buf[0] = key;
                *(int *)&buf[4] = state;
            }
            if (state == 0x31)
                *(int *)(rec + 9492) = 360;
        }

        if (*(unsigned char *)(rec + 9496) == 0) {
            char *pad;
            int held = 0;
            unsigned char *pool;

            if (*(int *)(rec + 9492) > 0) {
                hudQueuePlayerNotice_0x49bac0(*(int *)(rec + 9492), rec);
                *(int *)(rec + 9492) = 0;
            }
            pool = &g_hudActorPool[
                       (int)g_hudActorTable[*(unsigned char *)(rec + 9417)] * 496];

            if (pool[77] == 1) {
                pad = (char *)*(void **)(rec + 9524);
                held = (*(int *)(pad + 452) >> 10) & 1;
            } else if (pool[77] == 0) {
                pad = (char *)*(void **)(rec + 9524);
                held = (*(int *)(pad + 452) >> 8) & 1;
            } else if (pool[77] == 2) {
                pad = (char *)*(void **)(rec + 9524);
                held = (*(long long *)(pad + 448) & 0x50000000000LL) != 0;
            }

            if (held != 0) {
                pad = (char *)*(void **)(rec + 9524);
                *(unsigned char *)(rec + 17648) = 10;
                if ((*(int *)(pad + 452) & 0x100) != 0)
                    uiSetPlayerRosterSecondaryFlagCompat_Metropolis(
                        player,
                        (uiGetPlayerRosterSecondaryFlagCompat_Metropolis(player)
                         ^ 1) & 0xff);
            } else if (vaFastDecTimeByte_Metropolis(rec + 17648) == 2) {
                pad = (char *)*(void **)(rec + 9524);
                if ((*(int *)(pad + 448) & 0x400) != 0)
                    uiSetPlayerRosterSecondaryFlagCompat_Metropolis(
                        player,
                        (uiGetPlayerRosterSecondaryFlagCompat_Metropolis(player)
                         ^ 1) & 0xff);
            }

            if (uiHasPlayerRosterHudRequestCompat_Metropolis(player) != 0) {
                uiUpdatePlayerRosterHudVisibilityCompat_Metropolis(player, 10);
            } else {
                hudTickPlayerPanel_0x4a4ad0(player, 10);
                if (*(int *)g_netGameplayBlock != -1)
                    uiShowMatchTimerHud_Metropolis(player, 10);
            }
        }
        player = next;
    }

    /* -------- team meters -------- */

    if (*(int *)((char *)g_matchStatePtr + 384) == 0) {
        char *blk = *(char **)&g_netGameplayBlock[524];

        for (i = 0; i < 2; i++) {
            float want = *(float *)(blk + 328 + i * 4);

            if (want != *(float *)(blk + 296 + i * 4)) {
                g_teamMeterCur[i] = g_teamMeterReload;
                *(float *)(blk + 296 + i * 4) = *(float *)(blk + 328 + i * 4);
            }
            if (g_teamMeterCur[i] > 0 && g_teamMeterTimer[i] <= 0)
                g_teamMeterTimer[i] = g_teamMeterPeriod;

            blk = *(char **)&g_netGameplayBlock[524];
            meter[i] = (float)(g_teamMeterTimer[i] / g_teamMeterPeriod);
            ratio[i] = *(float *)(blk + i * 4 + 296) / *(float *)(blk + i * 4 + 264);
            if (1.0f < ratio[i])
                ratio[i] = 1.0f;
            if (ratio[i] < 0.0f)
                ratio[i] = 0.0f;

            vaFastDecTimeInt_Metropolis(&g_teamMeterTimer[i]);
            vaFastDecTimeInt_Metropolis(&g_teamMeterCur[i]);
        }
    } else if (*(int *)((char *)g_matchStatePtr + 384) == 1) {
        float denom = 3.0f;
        int cap = *(signed char *)((char *)g_matchStatePtr + 408);
        char *sc = *(char **)&g_netGameplayBlock[528];

        if (cap > 0) {
            denom = (float)cap;
        } else {
            float a = (float)*(int *)(sc + 8);
            float b;

            if (a < denom)
                a = denom;
            b = (float)*(int *)(sc + 12);
            if (b < a)
                b = a;
            denom = b;
        }

        sc = *(char **)&g_netGameplayBlock[528];
        ratio[0] = (float)*(int *)(sc + 8) / denom;
        ratio[1] = (float)*(int *)(sc + 12) / denom;
        meter[0] = 0.0f;
        meter[1] = 0.0f;
        if (1.0f < ratio[0])
            ratio[0] = 1.0f;
        if (ratio[0] < 0.0f)
            ratio[0] = 0.0f;
        if (1.0f < ratio[1])
            ratio[1] = 1.0f;
        if (ratio[1] < 0.0f)
            ratio[1] = 0.0f;
    } else {
        haveState = 0;
    }

    if (haveState != 0) {
        if (anyLocal == 0 || *g_playerCountPtr == 2)
            uiShowTeamStatusHud_Metropolis(10, ratio, meter);
    }

    if (*g_playerCountPtr == 2)
        uiShowRadarInsetTwoPanel_Metropolis(10);
    else if (*g_playerCountPtr == 3)
        uiShowRadarInsetSinglePanel_Metropolis(10);

    if (*(int *)g_netGameplayBlock != -1) {
        if ((anyLocal == 0 || *g_playerCountPtr == 2) && *g_playerCountPtr < 3) {
            uiShowMatchTimerHud_Metropolis(0, 10);
            return;
        }
    }
    uiHideMatchTimerHud_Metropolis();
}
