/* Recovered HUD notification slot update callback -- the weapon quick-select wheel
 * (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define SLOT_BASE   0x3b6310
#define SLOT_STRIDE 144

/* Slot fields, named by **offset**, not by the register they arrive in.  Batch 5's
 * defect was two payload words named after `$9`/`$10` and swapped; an offset cannot
 * be off by one register. */
#define SL_MSGID    100    /* int  -- passed to hudNotifyCancelByMessageId */
#define SL_MODE     108    /* int  -- 24 on entry, -6 on commit */
#define SL_HOLD     112    /* byte -- confirm countdown */
#define SL_REPEAT   113    /* byte -- frames the selection has been unchanged */
#define SL_SEL      116    /* int  -- selected item index, -1 = none */
#define SL_TIMER    120    /* int  -- open countdown; byte 123 is its top byte */
#define SL_TIMER_HI 123    /* signed byte alias of SL_TIMER's high byte */
#define SL_SIZE     124    /* int  -- 180 */

/* The 28-byte quick-select item record. */
#define IT_ENABLED  0
#define IT_LEFT     8
#define IT_RIGHT    12
#define IT_UP       16
#define IT_DOWN     20
#define IT_ACTION   24

/* The item array for one player, recomputed at every use exactly as retail does it:
 * `g_hudNotifyPromptTable[player]` is a pointer to an array of arrays and
 * `g_quickSelectItemSelector[player]` picks one of them.  Seven call sites, seven
 * copies of the same six instructions, never hoisted. */
#define QS_ITEMS(p) \
    ((char *)((void **)g_hudNotifyPromptTable[(p)])[g_quickSelectItemSelector[(p)]])

extern unsigned char g_hudNotifyPlayerState[]; /* 0x2466b0 -- gp-6800, one byte/player */
extern int g_quickSelectItemSelector[];        /* 0x2466a0 -- gp-6816, one word/player */
extern void *g_hudNotifyPromptTable[];         /* 0x2483c8 -- one word/player (batch 39) */
extern int g_quickSelectItemCount;             /* 0x2483c0 -- int, read through the FPU */
extern unsigned char g_missionDefGateTable[];  /* 0x3a18a0 -- 28-byte records (batch 39) */
extern unsigned char g_obfStoreA[];            /* 0x3b6fe0 -- stride 255 */
extern void *g_guiMissionDefBlock;             /* 0x242bd0 (batch 27's name) */
extern int g_playerCommand[];                  /* 0x241278 -- one word/player */
extern int g_frameCounter;                     /* 0x248048 -- gp-248 */
extern int g_quickSelectDefaultLeft;           /* 0x246688 */
extern int g_quickSelectDefaultRight;          /* 0x24668c */
extern int g_quickSelectDefaultUp;             /* 0x246690 */
extern int g_quickSelectDefaultDown;           /* 0x246694 */
extern float g_quickSelectLastWrappedDelta;    /* 0x2466c8 -- gp-6776, written only here */
extern int g_quickSelectCommitTimer[];         /* 0x249648 -- written only here */
extern int g_quickSelectCommitSelection[];     /* 0x249658 -- written only here */
extern int g_quickSelectCommitFrame[];         /* 0x249638 -- written only here */

extern void *vaGetMissionDef_Metropolis(int index);                      /* 0x4dfbe8 */
extern int padMapMaskForControlScheme_Metropolis(int scheme, int player);/* 0x488d80 */
extern void hudNotifyCoreInit_0x53a2b8(void *rec);                     /* 0x53a2b8 */
extern void uiRequestPlayerRosterVisibilityState_Metropolis(int player); /* 0x53c460 */
extern int uiPlayerRosterVisibilityStateIsVisible_Metropolis(int player);/* 0x53c488 */
extern void uiClearPlayerRosterVisibilityState_Metropolis(int player);   /* 0x53c448 */
extern void uiClearPlayerRosterSlotDirty_Metropolis(int player);         /* 0x53c438 */
extern int vaFastDecTimeShort_Metropolis(void *timer);                   /* 0x451ba8 */
extern int vaFastDecTimeByte_Metropolis(void *timer);                    /* 0x451bd8 */
extern float vaFastArcTan_Metropolis(float x, float y);                  /* 0x452570 */
extern float angleSubWrapPi_Metropolis(float a, float b);                /* 0x452f50 */
extern float angleAbsDelta_Metropolis(float a, float b);                 /* 0x452ff0 */
extern float angleWrapPi_Metropolis(float a);                            /* 0x452f98 */
extern void soundPlayGlobalDefinition_Metropolis(int id, int a, int b);  /* 0x4b7a18 */
extern void guiPlayerHudBundleResetLayout_Metropolis(void *bundle, int mode);
                                                                         /* 0x4ca050 */
extern void playerMoveWeaponToFrontOfQuickSelectOrder_Metropolis(void *rec, int weapon);
                                                                         /* 0x501fb0 */
extern void hudNotifyCancelByMessageId_Metropolis(int id);               /* 0x45d3b0 */
/* NOT a call: 0x53aec0 is a bare `sqrt.s $f20,$f0`.  Declared so the C reads, but the
 * retail code has no branch here and a `sqrtf` call would not match. */
extern float sqrtfLike(float v);

/* hudNotifyProcessSlotCallback_Metropolis  0x53ac70  2244 bytes / 561 instructions
 * name     : TSV name retained.
 * contract : (void *slot) -> void
 * confidence: medium
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the ten `nop`s objdump elides are FPU-hazard padding, not a delay loop
 *            (see below).  The `+448` / `+452` / `+460` / `+472` fields of the
 *            `rec->+9524` object and the `+328` / `+332` floats are transcribed by
 *            offset, not resolved to a pad struct.  The even/odd test at 0x53b074 is
 *            **not explained** -- see the section that flags it.
 *
 * ## WHAT THIS FUNCTION IS
 *
 * `0x501fb0` is `playerMoveWeaponToFrontOfQuickSelectOrder`, `0x452570` is
 * `vaFastArcTan`, the pad word at `+452` is masked with `0xf000` and split into four
 * bits that each pick a different field of a 28-byte record, and the angle maths is
 * built out of PI/4 and PI/8.  This is the **weapon quick-select wheel**: hold the
 * button, the wheel opens, the analog stick or the d-pad moves the selection, and a
 * confirm countdown commits it.  Nothing below depends on that reading -- it is
 * recorded because it makes the offsets legible.
 *
 * ## THE PROLOGUE IS BATCH 20'S, INSTRUCTION FOR INSTRUCTION
 *
 *     subu $2,$17,0x3b6310 / mult $2,$2,0x38e38e39 / sra $2,$2,0x4 / addiu $18,$2,-8
 *
 * Modular-inverse exact division by 144, **no `mfhi`** -- see
 * `hudNotifyInitializeSlotCallback` (batch 20) for why that is not magic-number
 * division.  The player index goes negative for slots 0..7 exactly as it does there,
 * and here it is *also* used as a word index into `0x2466a0`, `0x2483c8`, `0x249638`,
 * `0x249648` and `0x249658`, all unguarded.  Transcribed, not explained.
 *
 * ## `rec->+9540` IS AN `int`, WHICH CORRECTS BATCH 20'S DECLARATION
 *
 *     lw $3,9540($16) / mult $3,$3,28  / addu $3,$3,0x3a18a0     ; record index
 *     lw $2,9540($16) / sll $2,$2,0x2  / addu $2,$2,0x241278     ; word index
 *     lw $5,9540($16) / jal 0x488d80                             ; second argument
 *
 * Two of the three uses are unambiguous integer indexing, so the field cannot be a
 * pointer.  Batch 20 declared `padMapMaskForControlScheme(int scheme, void *pad)` and
 * passed `*(void **)(rec + 9540)`; that file has been corrected to `int player`.
 * `0x488d80` itself only ever does `0x1a5990 + $5 + 164` and loads one byte, so the
 * arithmetic works either way and nothing but a second call site could have settled it.
 *
 * ## THE MISSION GATE AND THE OBFUSCATED DECODE BOTH FEED ONE FLAG
 *
 * `$23` is set by two independent tests that never both run:
 *
 *   1. `g_missionDefGateTable[rec->+9540 * 28] != 0`  -- the same 28-byte record
 *      `guiPlayerHudBundleRenderMissionDef` (batch 39) uses as its early-out.
 *   2. otherwise, the eight-byte obfuscated gather from hand-off 8.1 -- Store A, body
 *      `0x3b6fe0`, stride 255 (`sll 8` then `subu`), row `(address - marker) & 7`,
 *      step 5 bounded by `slti $5,40`, `key = buf[0..3] ^ address` and
 *      `value = buf[4..7] ^ key` -- decoding to state **`0x14`**.
 *
 * Step 5 with no divide layer is Store A, so there is no second indirection.  When the
 * marker byte is zero the loop is skipped entirely and `$3` is left 0, which
 * `xori $2,$3,0x14` then reads as "not 0x14" -- the zero case falls out of the same
 * comparison rather than being tested separately.
 *
 * ## A BRANCH ON `$23` THAT CAN NEVER BE TAKEN
 *
 *     0x53adb8  bnez $23,0x53ae38          ; the only way past here has $23 == 0
 *     ...
 *     0x53ae0c  bnez $23,0x53ae38          ; so this one is dead
 *
 * Both paths into the pad test at 0x53adc4 have already proved `$23 == 0` -- one
 * through the `beqzl` at 0x53adb0 and one through the `bnez` at 0x53adb8.  The second
 * test is still emitted in full.  It is transcribed as written; deleting it would
 * change the instruction count.
 *
 * ## `$21` IS TWO CONDITIONS, ASSIGNED IN THREE PLACES
 *
 *     0x53ad9c  addiu $21,$0,1             ; delay slot of jal 0x53c460 -- always runs
 *     0x53adbc  daddu $21,$0,$0            ; delay slot of bnez $23 -- always runs
 *
 * so `$21` ends up `uiPlayerRosterVisibilityStateIsVisible(player) && $23 == 0`, built
 * without a single explicit `and`.  The `beqzl` at 0x53adb0 is the only reason the
 * second store does not always win: when `$23 == 0` it jumps clear of it.
 *
 * ## THE TEN ELIDED WORDS ARE FPU-HAZARD `nop`s, NOT A DELAY LOOP
 *
 * objdump prints a bare `...` for runs of zero bytes.  The five gaps are at 0x53aeb8,
 * 0x53aed4, 0x53aee0, 0x53aff0 and 0x53affc, two words each, and every one of them
 * follows an `add.s`, `div.s` or `mul.s`.  That is GCC padding the EE's FPU result
 * latency, so unlike the elisions in `matchHudDrawScoreEventListCallback` these carry
 * no timing meaning and cost nothing at match time.
 *
 * ## THE OPEN TIMER LIVES IN ONE WORD, READ TWO WAYS
 *
 *     lw $4,120($17) / sra $2,$4,0x18      ; top byte, as a word
 *     lb $3,123($17)                       ; the same top byte, as a byte
 *
 * Little-endian, so byte 123 *is* bits 24..31 of the word at 120.  The block that
 * decrements the timer runs only while that byte is zero; when the count reaches zero
 * it is reloaded with `0x010000ff` -- top byte 1, which both disables further
 * decrementing and is exactly the value `lb $3,123($17) == 1` later tests to decide the
 * wheel is open.  One word carrying a counter and a state, addressed as both.
 *
 * The initialiser (batch 20) writes `+0x78 = 30` and `+0x74 = -2`, so the wheel opens
 * thirty frames after the stick passes half deflection.
 *
 * One store in that block is transient and only a delay slot explains it:
 *
 *     bne   $2,$3,0x53af54
 *     sw    $2,120($17)                    ; ordinary branch -- always executes
 *     lui   $2,0x100                       ; fall-through overwrites it
 *
 * When the timer is already 0 the delay slot writes `-1` into `+120` and the very next
 * instructions replace it with `0x010000ff`.  The C below writes only the final value;
 * a byte-exact attempt has to reproduce the pair.
 *
 * ## THE STICK ANGLE IS BUILT WITH A VARIABLE COUNT AND CONSUMED WITH A FIXED ONE
 *
 *     div.s $f5,PI,$f3                     ; $f3 = (float)g_quickSelectItemCount
 *     div.s $f2,$f3,TWO_PI
 *     ...
 *     mul.s $f21,$f22,$f2                  ; index = angle * N / 2PI
 *     ...
 *     mul.s $f12,$f12,0x3f490fdb           ; but here: * PI/4
 *     add.s $f12,$f12,0x3ec90fdb           ;           + PI/8
 *
 * The forward transform divides the circle into `g_quickSelectItemCount` segments; the
 * reverse transform, forty instructions later, hard-codes eight.  They agree only when
 * the global is 8.  Both are transcribed as written -- collapsing them to one constant
 * would hide the disagreement.
 *
 * `0x2483c0` is read here as `lwc1` **followed by `cvt.s.w`**, the int-through-FPU
 * idiom, so it is an `int` -- the same correction batch 6 had to make after reading the
 * `lwc1` without its successor.  It is also used as a plain integer divisor at
 * 0x53b064 and 0x53b308, which independently confirms it.
 *
 * ## THE HYSTERESIS IS ONE COMPARISON WITH A CONSTANT NOBODY WILL RECOGNISE
 *
 *     angleAbsDelta(itemAngle, angleSubWrapPi(stickAngle, PI/2)) > 0.5890486f
 *
 * `0x3f16cbe4` is 3*PI/16 = 33.75 degrees, half of a 45-degree segment plus a quarter.
 * Below it the current selection is kept and the whole recompute is skipped.  Note the
 * `PI/2` second argument to `angleSubWrapPi` is *not* a constant loaded for the call --
 * it is `$f13`, left over from the `add.s $f0,$f0,$f13` twenty instructions earlier.
 * Reading the call site alone gives no clue where the value came from.
 *
 * ## AN EVEN/ODD TEST ON THE REMAINDER THAT IS NOT EXPLAINED
 *
 *     div  $0,$4,$2 / mfhi $2
 *     xori $3,$2,0x1 / andi $3,$3,0x1
 *     beqz $3,0x53b0e4                     ; taken when bit 0 of the remainder is set
 *
 * The 0.8 / 0.2 fractional nudge and the `(r + N) % N` normalisation that follows it
 * run **only for even remainders**.  Odd remainders take the raw signed remainder from
 * `mfhi`, which for a negative dividend is negative, straight into `slot->+116` as an
 * array index.  I could not find a reading of this that is not either a deliberate
 * asymmetry between segments or a defect, so it is transcribed exactly and left open.
 *
 * ## FOUR D-PAD DIRECTIONS, FOUR NEAR-IDENTICAL BLOCKS, WRITTEN OUT FOUR TIMES
 *
 *   | bit | default global | record field |
 *   |---|---|---|
 *   | `0x1000` | `0x246690` | `+16` |
 *   | `0x4000` | `0x246694` | `+20` |
 *   | `0x8000` | `0x246688` | `+8`  |
 *   | `0x2000` | `0x24668c` | `+12` |
 *
 * The four blocks differ only in those three values and each re-reads `+452` from the
 * pad object rather than reusing the word already in a register.  They are written out
 * in full: a table would invite reordering, and the bit order is not the field order.
 *
 * The four defaults are read here and **nowhere else in the overlay**, and they are
 * reached through `lui $4,0x24` while their neighbour `0x2466a0` twelve bytes away is
 * reached through `$gp`.  Adjacent globals, different addressing modes -- separate
 * symbols, the split-addressing tell, seventh sighting in this cluster.
 *
 * ## THE COMMIT WRITES THREE PER-PLAYER ARRAYS NOTHING IN THE OVERLAY READS
 *
 *     g_quickSelectCommitSelection[player] = slot->+116
 *     g_quickSelectCommitTimer[player]     = slot->+120
 *     g_quickSelectCommitFrame[player]     = g_frameCounter
 *
 * `0x249638`, `0x249648` and `0x249658` have exactly these three stores and no load
 * anywhere in the 3,372 functions.  Either the reader is in the base ELF or they are
 * debug state.  Recorded so that nobody later deletes them as dead.
 *
 * `g_frameCounter` at `0x248048` is itself worth a line: `frameStepRenderNormalMode`
 * loads it through `lui $3,0x25` and stores it through `$gp` **in the same function**,
 * which is the cleanest proof yet that one symbol really can carry two addressing
 * modes -- the Ghidra normalisation hazard, seen from the other side.
 *
 * ## `slot + 112` IS RECOMPUTED THREE TIMES ON THREE ARMS
 *
 *     0x53ad10  addiu $19,$17,112          ; marker-zero arm
 *     0x53ad30  addiu $19,$17,112          ; decode arm
 *     0x53ad90  addiu $17,$17,112          ; mission-gate arm
 *
 * Never hoisted above the branch.  All three are `$19` and all three are 112.
 */
void hudNotifyProcessSlotCallback_Metropolis(void *slot)
{
    char *s = (char *)slot;
    int index = (int)((char *)slot - SLOT_BASE) * 0x38e38e39;   /* exact /144 */
    int player;
    char *rec;
    char *w;              /* $19 -- slot + 112 */
    char *pad;            /* rec->+9524 */
    int gate = 0;         /* $23 */
    int visible = 1;      /* $21 */
    int step = 0;         /* $22 */
    int sel, prevSel;
    float mag, nx, ny, stickAngle;

    index = index >> 4;
    player = index - 8;
    rec = (char *)vaGetMissionDef_Metropolis(player);

    if (*(int *)(g_missionDefGateTable + *(int *)(rec + 9540) * 28) != 0) {
        gate = 1;
    } else {
        unsigned char buf[8];
        unsigned char *marker = (unsigned char *)(rec + 6630);
        int decoded = 0;

        if (*marker != 0) {
            int row = ((int)(unsigned int)marker - *marker) & 7;
            int body = *marker + 1;
            int i;
            int key;

            for (i = 0; i < 40; i += 5) {
                int r = (row + i) & 7;
                buf[i / 5] = g_obfStoreA[body + r * 255];
            }
            key = *(int *)&buf[0] ^ (int)(unsigned int)marker;
            decoded = *(int *)&buf[4] ^ key;
            *(int *)&buf[0] = key;
            *(int *)&buf[4] = decoded;
        }
        if (decoded == 0x14)
            gate = 1;
    }
    w = s + SL_HOLD;

    uiRequestPlayerRosterVisibilityState_Metropolis(player);
    if (uiPlayerRosterVisibilityStateIsVisible_Metropolis(player) == 0 || gate != 0)
        visible = 0;

    if (gate == 0) {
        int mask = padMapMaskForControlScheme_Metropolis(8, *(int *)(rec + 9540)) | 2;

        pad = (char *)*(void **)(rec + 9524);
        if ((*(int *)(pad + 448) & mask) != 0) {
            if (g_hudNotifyPlayerState[player] == 0) {
                g_hudNotifyPlayerState[player] = 5;
                hudNotifyCoreInit_0x53a2b8(rec);
            }
        } else if (gate == 0 && (*(int *)(pad + 448) & 0x10) != 0) {
            /* The `gate == 0` re-test is the dead branch at 0x53ae0c. */
            if (vaFastDecTimeByte_Metropolis(&g_hudNotifyPlayerState[player]) != 0)
                hudNotifyCoreInit_0x53a2b8(rec);
        }
    }

    if (visible != 0 && g_guiMissionDefBlock != 0) {
        guiPlayerHudBundleResetLayout_Metropolis(
            (char *)g_guiMissionDefBlock + 0x1fca8 + player * 2896 + 6304, 2);
    }

    *(int *)(s + SL_SIZE) = 180;
    *(int *)(s + SL_MODE) = 24;

    if (gate == 0) {
        if (vaFastDecTimeShort_Metropolis(rec + 9380) != 0 && visible != 0)
            *(int *)((char *)*(void **)(rec + 9524) + 460) = 2;
    }
    pad = (char *)*(void **)(rec + 9524);

    nx = *(float *)(pad + 328);
    ny = *(float *)(pad + 332);
    mag = sqrtfLike(nx * nx + ny * ny);
    if (mag != 0.0f) {
        nx = nx / mag;
        ny = ny / mag;
    }
    stickAngle = vaFastArcTan_Metropolis(nx, ny);

    if ((*(int *)(s + SL_TIMER) >> 24) == 0) {
        int timer = *(int *)(s + SL_TIMER);

        if ((*(int *)(pad + 452) & 0xf000) != 0) {
            *(int *)(s + SL_SEL) = -1;
            *(int *)(s + SL_TIMER) = 0x010000ff;
        } else if (mag < 0.5f) {
            *(int *)(s + SL_SEL) = -1;
            *(int *)(s + SL_TIMER) = 0x010000ff;
        } else if (timer - 1 == -1) {
            *(int *)(s + SL_SEL) = -1;
            *(int *)(s + SL_TIMER) = 0x010000ff;
        } else {
            *(int *)(s + SL_TIMER) = timer - 1;
        }
    }

    prevSel = *(int *)(s + SL_SEL);
    if (*(signed char *)(s + SL_TIMER_HI) == 1 &&
        (*(int *)(pad + 448) & 0x10) != 0 && visible != 0) {

        if (0.9f < mag) {
            float count = (float)g_quickSelectItemCount;
            float segment = 3.14159265f / count;
            float itemAngle = ((float)prevSel * 6.2831853f) / count - 3.14159265f;
            float wheel = stickAngle + 3.14159265f + 3.14159265f + 1.5707963f + segment;
            float scaled = wheel * (count / 6.2831853f);
            int recompute = 1;

            if (prevSel != -1) {
                float d = angleAbsDelta_Metropolis(
                             itemAngle,
                             angleSubWrapPi_Metropolis(stickAngle, 1.5707963f));
                if (!(0.5890486f < d))
                    recompute = 0;
            }

            if (recompute) {
                int trunc = (int)scaled;
                int r = trunc % g_quickSelectItemCount;
                float back;

                if ((r & 1) == 0) {
                    float frac = scaled - (float)trunc;
                    if (0.8f < frac)
                        r = r + 1;
                    else if (frac < 0.2f)
                        r = r - 1;
                    r = (r + g_quickSelectItemCount) % g_quickSelectItemCount;
                }
                step = -1;
                *(int *)(s + SL_SEL) = r;
                back = angleWrapPi_Metropolis(
                           wheel - ((float)r * 0.7853981f + 0.39269909f));
                g_quickSelectLastWrappedDelta = back;
                if (0.0f < back)
                    step = 1;
            }
        } else if (*(int *)(pad + 472) == 0 &&
                   (*(int *)(pad + 452) & 0xf000) != 0) {
            int next = prevSel;

            /* Four blocks, written out; see the note above. */
            if ((*(int *)(pad + 452) & 0x1000) != 0) {
                if (next == -1)
                    next = g_quickSelectDefaultUp;
                else
                    next = *(int *)(QS_ITEMS(player) + next * 28 + IT_UP);
            }
            if ((*(int *)(pad + 452) & 0x4000) != 0) {
                if (next == -1)
                    next = g_quickSelectDefaultDown;
                else
                    next = *(int *)(QS_ITEMS(player) + next * 28 + IT_DOWN);
            }
            if ((*(int *)(pad + 452) & 0x8000) != 0) {
                if (next == -1)
                    next = g_quickSelectDefaultLeft;
                else
                    next = *(int *)(QS_ITEMS(player) + next * 28 + IT_LEFT);
            }
            if ((*(int *)((char *)*(void **)(rec + 9524) + 452) & 0x2000) != 0) {
                if (next == -1)
                    next = g_quickSelectDefaultRight;
                else
                    next = *(int *)(QS_ITEMS(player) + next * 28 + IT_RIGHT);
            }
            *(int *)(s + SL_SEL) = next;
        }

        /* Validate the selection, and take at most one step past a disabled item.
         * `cur` is not range-checked: -1 indexes `items[-1]`. */
        {
            char *items = QS_ITEMS(player);
            int cur = *(int *)(s + SL_SEL);

            if (*(int *)(items + cur * 28 + IT_ENABLED) == 0 && step != 0) {
                int probe = (cur + step) % g_quickSelectItemCount;
                if (*(int *)(items + probe * 28 + IT_ENABLED) != 0)
                    *(int *)(s + SL_SEL) = probe;
            }
        }
    }
    sel = *(int *)(s + SL_SEL);

    if (sel != prevSel) {
        *(unsigned char *)(w + 1) = 0;
        soundPlayGlobalDefinition_Metropolis(3, 0, 0);
    } else if (*(unsigned char *)(w + 1) < 8) {
        *(unsigned char *)(w + 1) = (unsigned char)(*(unsigned char *)(w + 1) + 1);
    }

    pad = (char *)*(void **)(rec + 9524);
    if ((*(int *)(pad + 448) & 0x10) == 0 && gate == 0) {
        int hold = *(unsigned char *)w;
        int fire = 1;

        if (hold != 0) {
            *(unsigned char *)w = (unsigned char)(hold - 1);
            if (((hold - 1) & 0xff) != 0)
                fire = 0;
        }
        if (fire && *(int *)(s + SL_SEL) >= 0) {
            int action = *(int *)(QS_ITEMS(player) +
                                  *(int *)(s + SL_SEL) * 28 + IT_ACTION);

            if (action == -1) {
                *(unsigned char *)(rec + 6673) = 2;
            } else if (action == -2) {
                g_playerCommand[*(int *)(rec + 9540)] = 2;
            } else if (action == -3) {
                g_playerCommand[*(int *)(rec + 9540)] = 1;
            } else if (action == -4) {
                g_playerCommand[*(int *)(rec + 9540)] = 0;
            } else if (action != 0) {
                playerMoveWeaponToFrontOfQuickSelectOrder_Metropolis(rec, action);
            }
        }
        uiClearPlayerRosterVisibilityState_Metropolis(player);
        uiClearPlayerRosterSlotDirty_Metropolis(player);
    } else if (*(unsigned char *)w < 8) {
        *(unsigned char *)w = (unsigned char)(*(unsigned char *)w + 1);
    }

    if (*(unsigned char *)w == 0 || gate != 0) {
        g_quickSelectCommitSelection[player] = *(int *)(s + SL_SEL);
        g_quickSelectCommitTimer[player] = *(int *)(s + SL_TIMER);
        hudNotifyCancelByMessageId_Metropolis(*(int *)(s + SL_MSGID));
        *(int *)(s + SL_MODE) = -6;
        g_quickSelectCommitFrame[player] = g_frameCounter;
    }
}
