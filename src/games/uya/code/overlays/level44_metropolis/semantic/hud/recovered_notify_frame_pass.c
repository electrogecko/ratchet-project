/* Recovered HUD notification initialisation, per-frame tick and render/fade pass
 * (Task 18, gui/hud/matchHud cluster -- not linked).
 * Brief: .agents/tasks/18_gui_hud_cluster.md */
#include "uya_overlay_types.h"

#define SLOT_BASE   0x3b6310
#define SLOT_STRIDE 144
#define SLOT_COUNT  13

#define S_WORD04       0x04   /* flags */
#define S_UPDATE_CB    0x14   /* called by hudNotifyUpdateSlots */
#define S_RENDER_CB    0x18   /* called by hudNotifyRenderSlotsAndFade */
#define P_MESSAGE_ID   0x20
#define P_FLAGS        0x24
#define S_TOKEN        0x64
#define S_DIRTY        0x68
#define S_AGE          0x6c   /* rises to 30 while ticking, falls to a floor of -6 */
#define S_TIMER        0x7c

#define FLAG_FORCE_TICK 0x10
#define AGE_ACTIVATE   (-6)   /* activation fires at EXACTLY this value */
#define AGE_CEILING     30
#define TIMER_FLOOR     10

extern int  g_hudNotifyTokenCounter;   /* 0x248360 */
extern int  g_hudNotifyForceTick;      /* 0x248364 -- cleared by init, read by update */
extern int  g_hudTextureQuadWord;      /* 0x24836c -- consumed by every hudTextureDrawFrameQuad* */
extern int  g_hudSuppressOneFrame;     /* 0x248398 -- shared with render/ui/matchHud */
extern int  g_renderMenuFadeActive;    /* 0x24805c -- owned by renderResetPerFrameToggles */
extern int  g_hudFadeTimer;            /* 0x2482b8 -- gp+376 AND absolute */
extern int  g_hudFadeAlpha;            /* 0x2482bc -- gp+380 AND absolute */
extern int  g_hudFadeResetValue;       /* 0x2482c0 */
extern int  g_hudNotifyGateMode;       /* 0x2412a8 -- gp-28312; also the `== 5` gate
                                        * in hudNotifyRequestSlot */
extern unsigned char *g_hudNotifyBufA; /* 0x2483d8 -- gp+664 AND absolute */
extern unsigned char *g_hudNotifyBufACopy1; /* 0x2483dc */
extern unsigned char *g_hudNotifyBufACopy2; /* 0x2483e0 -- gp+672 */
extern unsigned char *g_hudNotifyBufB;      /* 0x2483e4 */
extern unsigned char *g_hudNotifyBufC;      /* 0x2483ec */
extern int  g_hudNotifyZero3F0;              /* 0x2483f0 */
extern int  g_hudNotifyZero3F4;              /* 0x2483f4 */
extern unsigned char *g_hudNotifyBufCCopy1;  /* 0x2483f8 */
extern unsigned char *g_hudNotifyBufCCopy2;  /* 0x2483fc -- gp+700 */
extern int  g_hudNotifyPromptCount;          /* 0x2483c0 */
extern void *g_hudNotifyPromptTable;         /* 0x2483c8 */
extern int  g_hudNotifyPromptFlag;           /* 0x242c58 -- gp-21736 */
extern unsigned char g_hudNotifyPromptBlob[]; /* 0x242ca0 -- gp-21664 */
extern unsigned char g_hudScratchTag[];       /* 0x242ca8 -- the debug-alloc tag */

extern void memClearBlock16_Metropolis(void *dst, int byteCount);      /* 0x451cb8 */
extern void memFill32_Metropolis(void *dst, int value, int byteCount); /* 0x451c90 */
extern void *hudScratchAllocAligned_Metropolis(int size, int unused,
                                               const void *file, int line); /* 0x45d1b8 */
extern int hudNotifyRequestSlot_Metropolis(int packed, int messageId, void *callback,
                                           int arg7, int arg8, int arg9, int arg10);
extern void hudNotifyActivateSlot_Metropolis(void *slot);              /* 0x45d348 */
extern void hudNotifyResetPromptState_Metropolis(void);                /* 0x45d5a0 */

/* hudNotifyResetPromptState_Metropolis  0x45d5a0  32 bytes / 8 instructions
 * name     : TSV name retained.
 * contract : (void) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none. An earlier version of this block claimed a type conflict on
 *            `0x2483c0`; it was wrong, and the correction is below.
 *
 * Three stores, three different globals, three different addressing modes:
 *
 *     lui $1,0x25 / sw $2,-31808($1)     ; 0x2483c0 = 8      absolute
 *     lui $1,0x25 / sw $3,-31800($1)     ; 0x2483c8 = &blob  absolute
 *     sw $0,-21736($28)                  ; 0x242c58 = 0      $gp-relative
 *
 * while the value stored into `0x2483c8` is itself formed `$gp`-relative
 * (`addiu $3,$28,-21664` = `0x242ca0`). `0x2483c4` is skipped entirely.
 *
 * ## `0x2483c0` IS AN INT -- A CONFLICT THIS FILE CLAIMED AND THAT DOES NOT EXIST
 *
 * This file originally recorded an unresolved type conflict: the integer 8 stored here
 * against two readers using `lwc1` "and no `cvt.s.w`, which by the project's own rule
 * means the global is a float."
 *
 * **Both readers do have a `cvt.s.w`, on the very next instruction** --
 * `guiPlayerHudBundleDrawPlayerStatusOverlay` at 0x4cb7b8 and
 * `hudNotifyProcessSlotCallback` at 0x53afb8. That is the int-through-FPU idiom, which
 * carries the opposite implication: the global is an `int`, loaded into the FPU to be
 * converted. It agrees with the 8 stored here and with the `beqz` integer test at the
 * top of the status overlay.
 *
 * The claim came from reading the `lwc1` without reading the instruction after it.
 * `metropolisRecoveredDirectCall_0053a2b8` also writes the word from `$6`; nothing
 * about that contradicts an integer.
 *
 * `0x242ca0` sits eight bytes below `0x242ca8`, the pointer every
 * `hudScratchAllocAligned` call in this module passes as its debug-allocator tag --
 * so this area is module-level static data, and `0x242ca0` being a table base is
 * consistent with, but not proven by, that neighbourhood.
 */
void hudNotifyResetPromptState_Metropolis(void)
{
    g_hudNotifyPromptCount = 8;
    g_hudNotifyPromptTable = g_hudNotifyPromptBlob;
    g_hudNotifyPromptFlag = 0;
}

/* hudNotifyInitSlotsAndBuffers_Metropolis  0x45cd38  388 bytes / 97 instructions
 * name     : TSV name retained.
 * contract : (void) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the five buffer globals are named by address because they all end up
 *            holding the same pointer -- see the zero-size section. Any name
 *            implying distinct buffers would be a claim this function contradicts.
 *
 * ## IT SEEDS EACH SLOT SO THE DEDUP CHECK CANNOT MATCH, THEN REQUESTS IT
 *
 *     sw $20,64($16)        ; token = -1      ($16 = slot + 0x24)
 *     sw $19,-4($16)        ; pending message = 0x10000
 *     dli $5,0xffff
 *     jal 0x45d240          ; request with message 0xffff
 *
 * `0x10000` is written to the pending message id and then `0xffff` is requested, so
 * `hudNotifyRequestSlot`'s seven-way comparison is guaranteed to fail on its very
 * first term and take the fresh-request path. Reproducing the seed values matters:
 * with them equal, thirteen slots would silently take the dedup path and never get a
 * token.
 *
 * The base register is the slot's `+0x24`, so every displacement in the loop is
 * biased: `64($16)` is `+0x64`, `-4($16)` is `+0x20`, `-32($16)` is `+0x04`,
 * `0($16)` is `+0x24`, `72($16)` is `+0x6c`, `88($16)` is `+0x7c`. Reading these as
 * slot-relative offsets puts every field 0x24 bytes wrong.
 *
 * ## THE POST-CALL STORES UNDO PART OF THE REQUEST
 *
 * After the `jal` returns, the loop clears `+0x04` and `+0x24` -- the flags the
 * request just wrote -- and sets `+0x6c = -6`, the exact value
 * `hudNotifyUpdateSlots` treats as the activation trigger. So every slot leaves
 * initialisation armed to activate on the first update that finds its dirty flag set.
 *
 * ## THREE ZERO-SIZE ALLOCATIONS, SO FIVE GLOBALS ALIAS
 *
 *     daddu $4,$0,$0 ... jal 0x45d1b8   with lines 382, 383, 384
 *
 * All three request **zero bytes**. `hudScratchAllocAligned` rounds zero to zero and
 * returns the cursor unchanged, so all three return the arena base and
 * `0x2483d8`, `0x2483dc`, `0x2483e0`, `0x2483e4`, `0x2483ec`, `0x2483f8` and
 * `0x2483fc` all end up holding the same pointer. Whether that is vestigial code or
 * a latent defect is not decidable from here; transcribe it.
 *
 * ## THE FIRST CALL'S RESULT IS STORED IN THE SECOND CALL'S DELAY SLOT
 *
 *     jal 0x45d1b8
 *     sw  $2,664($28)        ; $2 still holds call #1's return value
 *
 * so `0x2483d8` gets result #1 and `0x2483e4` gets result #2. Reading the store as
 * belonging to the second call attributes both globals to the same result -- which
 * happens to be true here only because the sizes are zero.
 *
 * ## BOTH CLEARS RELY ON MANDATORY-FIRST-ITERATION BEHAVIOUR
 *
 * `memClearBlock16(ptr, 0)` still executes one `sq $0` -- 16 bytes -- because the
 * loop tests after storing. `memFill32(ptr, 0, 0)` likewise writes one word. A
 * size-0 call to either is not a no-op, and a C `for` loop written the natural way
 * would make it one.
 *
 * ## A DEAD ARGUMENT SETUP BEFORE THE TAIL CALL
 *
 *     addiu $2,$0,255
 *     daddu $4,$0,$0         ; $4 = 0, and the callee takes no arguments
 *     jal  0x45d5a0
 *     sb   $2,32($3)         ; delay slot: *(buf + 32) = 255
 */
void hudNotifyInitSlotsAndBuffers_Metropolis(void)
{
    char *s = (char *)SLOT_BASE;
    int i;

    g_hudNotifyTokenCounter = 0;
    g_hudNotifyForceTick = 0;

    for (i = 0; i < SLOT_COUNT; i++) {
        *(int *)(s + S_TOKEN) = -1;
        *(int *)(s + P_MESSAGE_ID) = 0x10000;      /* cannot equal 0xffff */
        hudNotifyRequestSlot_Metropolis(i, 0xffff, 0, 0, 0, 0, 1);
        *(int *)(s + S_TIMER) = 0;
        *(int *)(s + S_AGE) = AGE_ACTIVATE;
        *(int *)(s + S_WORD04) = 0;
        *(int *)(s + P_FLAGS) = 0;
        s += SLOT_STRIDE;
    }

    if (g_hudNotifyBufA == 0) {
        unsigned char *a = hudScratchAllocAligned_Metropolis(0, 0, g_hudScratchTag, 382);
        unsigned char *b = hudScratchAllocAligned_Metropolis(0, 0, g_hudScratchTag, 383);
        unsigned char *c;

        g_hudNotifyBufA = a;      /* stored in call #2's delay slot */
        g_hudNotifyBufB = b;
        c = hudScratchAllocAligned_Metropolis(0, 0, g_hudScratchTag, 384);
        g_hudNotifyBufC = c;
    }

    g_hudNotifyBufACopy1 = g_hudNotifyBufA;
    g_hudNotifyBufACopy2 = g_hudNotifyBufA;
    if (g_hudNotifyBufA != 0) {
        memClearBlock16_Metropolis(g_hudNotifyBufA, 0);   /* clears 16 bytes */
        g_hudNotifyZero3F0 = 0;
        g_hudNotifyZero3F4 = 0;
        g_hudNotifyBufCCopy1 = g_hudNotifyBufC;
        g_hudNotifyBufCCopy2 = g_hudNotifyBufC;
        memFill32_Metropolis(g_hudNotifyBufC, 0, 0);      /* clears 4 bytes */
    }

    *(unsigned char *)(g_hudNotifyBufA + 32) = 255;
    hudNotifyResetPromptState_Metropolis();
}

/* hudNotifyUpdateSlots_Metropolis  0x45d5d0  288 bytes / 72 instructions
 * name     : TSV name retained.
 * contract : (int runCallbacks) -> int      (count of slots whose timer was live)
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `runCallbacks` is named from its only use -- gating the `+0x14`
 *            callback. `0x248364`'s owner is not in this batch.
 *
 * ## THE LOOP IS SOFTWARE-PIPELINED THROUGH A BRANCH-LIKELY DELAY SLOT
 *
 *     lw   $2,4($16)           ; peeled load for iteration 0
 *   L: andi $2,$2,0x10
 *     ...
 *     slt  $2,$16,$21
 *     bnezl $2,L
 *     lw   $2,4($16)           ; the NEXT iteration's load, annulled on exit
 *
 * The flags word is loaded one iteration ahead, in the loop-back branch's delay slot,
 * and the `bnezl` annuls it on the final pass so it never reads past the table. A
 * straightforward `for` loop puts the load at the top and does not match.
 *
 * ## FIVE BRANCH-LIKELY FORMS, AND EACH ONE CHANGES WHAT RUNS
 *
 * `bnezl` at 0x45d614, 0x45d630, 0x45d66c, 0x45d6c0 and `beqzl` at 0x45d69c,
 * 0x45d6a8. Their delay slots are annulled on fall-through. Two of the `beqzl`s
 * carry `addiu $16,$16,144` -- the slot advance -- so **the advance happens three
 * times in the source and exactly once per iteration at run time**:
 *
 *     beqzl $18,next           ; advance in the delay slot, if taken
 *     lw    $2,20($16)
 *     beqzl $2,next            ; advance again, if taken
 *     jalr  $2
 *     daddu $4,$16,$0
 *     addiu $16,$16,144        ; and once more on the fall-through
 *
 * Collapsing them to one advance after the `if` is semantically identical and cannot
 * match.
 *
 * ## THE TIMER FLOOR IS APPLIED ONLY UNDER A FLAG *OR* A GLOBAL
 *
 * `+0x04 & 0x10` set, or `0x248364` nonzero, forces `+0x7c` up to at least 10.
 * Otherwise the timer is used as it stands. The first test's `bnezl` annuls its load
 * of `+0x7c`, and the second test's ordinary `beqz` does not -- so the value reaching
 * the clamp comes from a different instruction on each path, both loading the same
 * address.
 *
 * ## THE COUNTER INCREMENTS EVEN WHEN THE AGE IS ALREADY AT ITS CEILING
 *
 *     slti $2,$3,30
 *     beqz $2,skip_store
 *     addiu $17,$17,1          ; ordinary beqz -- the delay slot always runs
 *
 * So the return value counts every slot with a live timer, including those whose age
 * has already saturated at 30 and are no longer being stored. Guarding the increment
 * with the `< 30` test undercounts.
 *
 * ## THE AGE IS A SIGNED RAMP WITH A HARD FLOOR AT -6, AND ACTIVATION IS AN EQUALITY
 *
 * Live timer: age rises by one, capped at 30 (`slti $2,$3,30`, store skipped above).
 * Dead timer: age falls by one until `age < -5`, at which point the store is skipped
 * -- so the floor is exactly -6. Activation then requires `age == -6` *and* the dirty
 * flag, using `bne $2,$19` against a register holding -6. It is an equality, not a
 * threshold: a slot that somehow reached -7 would never activate.
 *
 * ## THE TIMER DECREMENT IS STORED BEFORE ITS OWN GUARD IS TESTED
 *
 *     blez $2,dead             ; on the loaded value
 *     addiu $2,$2,-1           ; delay slot, always
 *     blez $2,dead             ; on the decremented value
 *     sw   $2,124($16)         ; delay slot, always -- stored even when <= 0
 *
 * A timer of 1 is decremented to 0, **stored**, and then takes the dead branch. So
 * the transition to dead happens with 0 persisted, not 1.
 */
int hudNotifyUpdateSlots_Metropolis(int runCallbacks)
{
    char *s = (char *)SLOT_BASE;
    char *end = (char *)(SLOT_BASE + SLOT_COUNT * SLOT_STRIDE);
    int live = 0;

    while (s < end) {
        int timer = *(int *)(s + S_TIMER);
        int age;

        if ((*(int *)(s + S_WORD04) & FLAG_FORCE_TICK) != 0 || g_hudNotifyForceTick != 0) {
            if (timer < TIMER_FLOOR) {
                *(int *)(s + S_TIMER) = TIMER_FLOOR;
            }
            timer = *(int *)(s + S_TIMER);
        }

        age = *(int *)(s + S_AGE);
        if (timer > 0 && (timer - 1) > 0) {
            *(int *)(s + S_TIMER) = timer - 1;
            live++;                              /* even when age >= 30 */
            if (age < AGE_CEILING) {
                *(int *)(s + S_AGE) = age + 1;
            }
        } else {
            if (timer > 0) {
                *(int *)(s + S_TIMER) = timer - 1;   /* stored, then treated as dead */
            }
            if (age >= -5) {
                *(int *)(s + S_AGE) = age - 1;
            }
        }

        if (*(int *)(s + S_DIRTY) != 0 && *(int *)(s + S_AGE) == AGE_ACTIVATE) {
            hudNotifyActivateSlot_Metropolis(s);
        }

        if (runCallbacks != 0) {
            void (*cb)(void *) = *(void (**)(void *))(s + S_UPDATE_CB);

            if (cb != 0) {
                cb(s);
            }
        }
        s += SLOT_STRIDE;
    }
    return live;
}

/* hudNotifyRenderSlotsAndFade_Metropolis  0x45d6f0  300 bytes / 75 instructions
 * name     : TSV name retained.
 * contract : (void) -> void
 * confidence: medium-high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : `0x24836c`'s value is transcribed, not interpreted -- see below. The
 *            fade globals are named from their arithmetic, not from a consumer.
 *
 * ## THE SUPPRESS FLAG IS ONE-SHOT, AND IT IS CLEARED ON A PATH THAT DOES NOTHING ELSE
 *
 *     lw   $2,-31848($2)       ; 0x248398
 *     bnez $2,bail
 *     ...
 *     lw   $2,-32676($2)       ; 0x24805c
 *     beqz $2,proceed
 *   bail: sw $0,-31848($1)     ; clear 0x248398 and return
 *
 * The pass runs only when **both** globals are zero, and either way of skipping it
 * clears `0x248398`. `0x248398` is shared machinery -- `renderFrameViewPass`,
 * `uiRunHudUpdateCallbacks`, `uiEngineRenderSelectedGroup` and all three
 * `matchHudDraw*Callback`s read it, and `fluxRifleUpdate` sets it -- so clearing it
 * here has effects outside the HUD.
 *
 * ## `0x24836c` IS PUBLISHED HERE AND CONSUMED BY EVERY QUAD DRAWER
 *
 *     lui $2,0xff              ; in a delay slot, so it runs on both arms
 *     ori $2,$2,0xfff0         ; 0x00fffff0
 *     sw  $2,-31892($1)
 *
 * Ten sites read it: `hudTextureDrawFrameQuad`, `...Colored`, `...Rotated` (four
 * reads each). It is the only writer. The value is `0x00fffff0`; whether that is a
 * colour, a mask or a packet field is not established, and both halves of it are
 * built by instructions whose top bit is clear, so `lui`/`ori` is correct.
 *
 * ## THIRTEEN RENDER CALLBACKS, COUNTED DOWN FROM 12, WITH A DUPLICATED DECREMENT
 *
 *     addiu $17,$0,12
 *   L: lw   $2,24($16)
 *     beqzl $2,skip
 *     addiu $17,$17,-1         ; annulled unless taken
 *     jalr $2
 *     daddu $4,$16,$0
 *     addiu $17,$17,-1         ; the fall-through copy
 *   skip: bgez $17,L
 *     addiu $16,$16,144
 *
 * `bgez` against a counter that starts at 12 gives thirteen iterations. Two copies of
 * the decrement, one per arm of the `beqzl`.
 *
 * ## THE FADE CLAMPS STORE THE UNCLAMPED VALUE FIRST, ON BOTH DIRECTIONS
 *
 *     in:  addiu $2,$2,16  / slti $3,$2,129 / bnez $3,done
 *          sw $2,380($28)                       ; the raw sum, always
 *          addiu $2,$0,128 / sw $2,380($28)     ; then 128
 *     out: addiu $2,$2,-16 / bgez $2,done
 *          sw $2,380($28)                       ; the raw difference, possibly negative
 *          sw $0,-32068($1)                     ; then 0
 *
 * Both directions write twice on the clamping path, and the intermediate store puts a
 * value outside `[0,128]` into the global. Nothing reads it between the two stores in
 * this function, but the store pair is what has to be emitted.
 *
 * Note the two stores also disagree on addressing: `sw $2,380($28)` for the raw value
 * and `sw $0,-32068($1)` for the clamp, same address `0x2482bc`.
 *
 * ## THE 100 IS MATERIALISED IN A DELAY SLOT AND OVERWRITES THE VALUE BEING TESTED
 *
 *     bnez $2,set100           ; $2 = the gate mode being tested
 *     addiu $2,$0,100          ; delay slot: $2 becomes 100 before the target runs
 *   set100: sw $2,-32064($1)
 *
 * so the branch's own predicate register is the one carrying the stored constant. The
 * fall-through path re-materialises the same 100 at 0x45d7fc and drops into the same
 * two-instruction tail.
 *
 * ## A BRANCH-LIKELY EXISTS ONLY TO ZERO THE TIMER AT EXACTLY 1000
 *
 *     addiu $2,$0,1000
 *     beql  $3,$2,epilogue
 *     sw    $0,376($28)        ; runs only on equality
 *
 * The timer was decremented two instructions earlier, so this fires when the
 * post-decrement value is exactly 1000. Transcribed as read; no reader in this batch
 * explains it.
 */
void hudNotifyRenderSlotsAndFade_Metropolis(void)
{
    char *s;
    int i;

    if (g_hudSuppressOneFrame != 0 || g_renderMenuFadeActive != 0) {
        g_hudSuppressOneFrame = 0;
        return;
    }

    g_hudTextureQuadWord = 0x00fffff0;

    s = (char *)SLOT_BASE;
    for (i = 12; i >= 0; i--) {
        void (*cb)(void *) = *(void (**)(void *))(s + S_RENDER_CB);

        if (cb != 0) {
            cb(s);
        }
        s += SLOT_STRIDE;
    }

    /* `0x2412a8` is loaded in the delay slots of BOTH preceding branches, so the
     * load happens twice in the source. On the `timer == 0` path the first copy is
     * dead -- `$2` is overwritten by the alpha load two instructions later. Emit
     * both. */
    if (g_hudFadeTimer == 0 && g_hudFadeAlpha == 0) {
        g_hudFadeResetValue = 100;
        return;
    }
    if (g_hudNotifyGateMode != 0) {
        g_hudFadeResetValue = 100;
        return;
    }

    if (g_hudFadeTimer != 0) {
        int a = g_hudFadeAlpha + 16;

        g_hudFadeAlpha = a;                        /* raw, before the clamp */
        if (a >= 129) {
            g_hudFadeAlpha = 128;
        }
    } else {
        int a = g_hudFadeAlpha - 16;

        g_hudFadeAlpha = a;                        /* raw, possibly negative */
        if (a < 0) {
            g_hudFadeAlpha = 0;
        }
    }

    if (g_hudFadeTimer != 0) {
        g_hudFadeTimer = g_hudFadeTimer - 1;
    }
    if (g_hudFadeTimer == 1000) {
        g_hudFadeTimer = 0;
    }
}

/* ## THE FADE BLOCK'S THREE PREDICATES SHARE TWO LOADS
 *
 *     lw   $3,-32072($3)       ; 0x2482b8  timer   -- stays live to 0x45d790
 *     bnez $3,0x45d788
 *     lw   $2,-28312($28)      ; 0x2412a8  gate    -- delay slot copy #1
 *     lui  $2,0x25             ; clobbers it on this path
 *     lw   $2,-32068($2)       ; 0x2482bc  alpha
 *     beqz $2,0x45d7fc
 *     lw   $2,-28312($28)      ; 0x2412a8  gate    -- delay slot copy #2
 *     bnez $2,0x45d800
 *     addiu $2,$0,100          ; delay slot; dead unless the branch is taken
 *     beqz $3,0x45d7b4         ; the timer again, still in $3
 *     lw   $2,380($28)         ; 0x2482bc  alpha, reloaded for the arithmetic
 *
 * The gate is loaded twice and one copy is always dead; the alpha is loaded twice at
 * two different addressing modes for the same address; the timer is loaded once and
 * tested twice from `$3`; and the `100` is materialised in a delay slot whose own
 * branch decides whether it is used. Five artefacts in eleven instructions -- this is
 * the densest block in the batch and the one most likely to be "simplified" into
 * something that cannot match. */
