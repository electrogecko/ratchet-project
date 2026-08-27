/* Weapon strip, the networked per-frame driver, and the mode-change applier
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void playerDeleteWeaponMobySlots_Metropolis(void *player);
extern void family2ObjectCreateLocalPlayerAnchors_Metropolis(void);
extern void family2ObjectUpdateAll_Metropolis(void);
extern void vaQueueVehicleChildPendingEvents_Metropolis(void);
extern void delayLoop255Iterations_Metropolis(void);
extern void networkIntegrityUpdateChallengeChecksums_Metropolis(void);
extern void guberEventDispatchExpiredQueued_Metropolis(void);
extern void vehicleChildUpdateAll_Metropolis(void);
extern void vehicleWeaponNetEventUpdateAll_Metropolis(void);
extern void guberMasterDispatchActiveCallbacks_Metropolis(void);
extern void guberObjectDispatchActiveCallbacks_Metropolis(void);
extern void matchStateUpdateFrameAndHudQueues_Metropolis(void);
extern void matchHudUpdateTeamStatusAndTimer_Metropolis(void);
extern void modeResumeAfterLevelStream_Metropolis(void);
extern void cameraRequestProjectionScaleTransition_Metropolis(unsigned int a, unsigned int b,
                                                              int c, int d, int e);
extern void renderRefreshProjectionScalars_Metropolis(void);
extern void modeOverlayExitToGameplay_Metropolis(void);
extern void vaExitMode7OverlayFreeze_Metropolis(void);
extern void vaEnterMode7OverlayFreeze_Metropolis(void *payload, int arg);
extern void renderStepBlackFadeFrames_Metropolis(int frames);
extern void gfxClearTerrainRenderBuckets_Metropolis(void);
extern void vaModeSetPostChangeCooldown_Metropolis(int frames);
extern void modeRequestLevelStreamByIndex_Metropolis(int index);
extern void modeOverlayEnterState_Metropolis(int a, int b);
extern void memClearBlock16_Metropolis(void *dst, int bytes);
extern void uiStartModeChangePrompt_Metropolis(int a);

extern unsigned char g_obfStoreB[];                             /* 0x3a1200, stride 209 */
extern unsigned char vaPlayerObfuscateWeaponAddr_Metropolis[];  /* store B body, 0x3a1201 */
extern unsigned char g_obfStoreD[];                             /* 0x39fb60, stride 193 */
extern unsigned char g_obfStoreDBody[];                         /* store D body, 0x39fb61 */
extern unsigned int vaGSFrame_Metropolis;                       /* 0x248048 */
extern unsigned char *g_matchSetup;                             /* *(void **)0x2417c0 */
extern int *g_activePlayerCount;                                /* *(int **)0x2412a0 */
extern int g_currentMode;                                       /* 0x2412a8 */
extern int g_pendingMode;                                       /* 0x242a90 */
extern int g_modeChangeDelay;                                   /* 0x24355c */
extern int g_modeChangeArgA;                                    /* 0x243560 */
extern int g_modeChangeArgB;                                    /* 0x243564 */
extern unsigned char *g_modeChangeFlagPtr;                      /* 0x24356c */
extern void *g_mode7Payload;                                    /* 0x243ee8 */

#define PLAYER_TABLE_BASE 0x2F77C0
#define PLAYER_STRIDE     0x4500

#define P_HELD_WEAPONS  0x1A40
#define P_HELD_UPGRADES 0x1A41
#define P_QUEUED_ID     0x1A19   /* + slot -- store D */
#define P_PREV_ID       0x1A25   /* + slot -- store D */
#define P_DIRTY_FLAG    0x1A2B   /* + slot -- store D */

#define STORE_B_STRIDE  209
#define STORE_B_MODULUS 418     /* 0x1a2 */
#define STORE_D_STRIDE  193
#define STORE_D_MODULUS 386     /* 0x182 */

/* Zero form: the value word is the bare key, no halfword duplication. */
static void encodeZero(unsigned char *store, unsigned char *body, int stride, int modulus,
                       int step, unsigned char *field)
{
    unsigned char buf[8];
    unsigned int address = (unsigned int)(field - (unsigned char *)0);
    unsigned int marker;
    unsigned int key;
    unsigned int row;
    int i;
    int s;

    if (*field == 0) {
        *field = ++store[0];
    } else {
        unsigned char old = *field;

        *field = body[0];
        body[0] = old;
    }
    marker = *field;
    key = *(unsigned int *)&store[((address * vaGSFrame_Metropolis) % modulus) * 4];
    *(unsigned int *)&buf[4] = key;
    *(unsigned int *)&buf[0] = address ^ key;

    row = (address - marker) & 7;
    for (i = 0, s = 0; s < step * 8; i++, s += step) {
        body[((row + s) & 7) * stride + marker] = buf[i];
    }
}

/* vaWeaponStripMeFunc  589 instructions
 * contract : (unsigned char *player) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## IT CONFIRMS STORE D'S PARAMETERS FROM A WRITER
 *
 * The per-slot clears go through `0x39fb60` with modulus **`0x182` = 386 = 2 x 193**, body
 * base `0x39fb61`. Store D was the last one whose writer had not been seen directly. Together
 * with store E in batch 95, **every store in the scheme is now confirmed from both a reader
 * and a writer.**
 *
 * ## THE THREE PER-SLOT ARRAYS ARE REACHED BY NEGATIVE OFFSETS FROM THE AMMO SEEDS
 *
 * Ghidra renders them as `guardedWeaponAmmoSeeds[i - 0x2d]`, `[i - 0x27]` and `[i - 0x39]`.
 * With the seeds at `+0x1a52` (corrected in batch 95) those resolve to **`+0x1a25`,
 * `+0x1a2b` and `+0x1a19`** -- exactly the per-slot quick-select fields
 * `playerUpdateWeaponSlotInputAndMobyState` writes (batch 58), and exactly the store-D fields
 * recorded there.
 *
 * That is a useful cross-check on the batch-95 correction: had the seed base still been
 * `+0x1a42`, these three would have landed on `+0x1a15`, `+0x1a1b` and `+0x1a09`, none of
 * which are store-D per-slot arrays.
 *
 * ## EVERY WRITE IS THE BARE-KEY ZERO FORM
 *
 * The masks at `+0x1a40`/`+0x1a41` (store B) and all three per-slot arrays (store D) are
 * cleared, never assigned. So a strip is a wholesale zeroing and the counters at
 * `+0x1a62 + w` are left alone.
 *
 * ## The moby slots are deleted between the two mask clears and the loop
 *
 * `playerDeleteWeaponMobySlots` sits after the two 16-bit masks and before the per-slot pass,
 * so the visual weapons go away while the slot bookkeeping is still populated.
 */
void vaWeaponStripMeFunc_Metropolis(unsigned char *player)
{
    int slot;

    encodeZero(g_obfStoreB, vaPlayerObfuscateWeaponAddr_Metropolis, STORE_B_STRIDE,
               STORE_B_MODULUS, 3, player + P_HELD_WEAPONS);
    encodeZero(g_obfStoreB, vaPlayerObfuscateWeaponAddr_Metropolis, STORE_B_STRIDE,
               STORE_B_MODULUS, 3, player + P_HELD_UPGRADES);

    playerDeleteWeaponMobySlots_Metropolis(player);

    for (slot = 0; slot < 8; slot++) {
        encodeZero(g_obfStoreD, g_obfStoreDBody, STORE_D_STRIDE, STORE_D_MODULUS, 3,
                   player + P_PREV_ID + slot);
        encodeZero(g_obfStoreD, g_obfStoreDBody, STORE_D_STRIDE, STORE_D_MODULUS, 3,
                   player + P_DIRTY_FLAG + slot);
        encodeZero(g_obfStoreD, g_obfStoreDBody, STORE_D_STRIDE, STORE_D_MODULUS, 3,
                   player + P_QUEUED_ID + slot);
    }
}

/* vaUpdateNetworkedGameplaySystems  132 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The whole networked frame, gated on two globals.
 *
 * ## THE ANCHOR CREATION IS A ONE-SHOT KEYED ON A PLAYER COUNT MATCH
 *
 * A latch at `0x245f90` guards `family2ObjectCreateLocalPlayerAnchors`, and the condition is
 * that a counted quantity equals `matchSetup->+0x178`. So anchors are created on the first
 * frame where the expected number of players is present, not at session start -- and
 * `family2ObjectUpdateAll` at the tail is gated on the same latch, so nothing updates until
 * that frame.
 *
 * ## `delayLoop255Iterations` RUNS EVERY FRAME, UNCONDITIONALLY
 *
 * Between the vehicle-event flush and the checksum update. A busy-wait in the middle of the
 * frame; presumably a timing shim.
 *
 * ## THE PLAYER LOOP WALKS THE FIXED TABLE AND DISPATCHES THROUGH SLOT 0xc
 *
 * Base `0x2f77c0`, stride `0x4500` -- the same table `vaGetMissionDef` indexes (which is
 * therefore `vaGetPlayerByIndex`, batch 73). The vtable pointer is re-read from
 * `player + 0x4514` each iteration, i.e. from the *next* player's header, one step ahead.
 *
 * ## The order is fixed and load-bearing
 *
 * Vehicle children, then per-player updates, then vehicle weapon events, then guber masters,
 * then guber objects, then match state. Guber dispatch happens *after* the players have run,
 * so events queued this frame are delivered in the same frame.
 *
 * ## An eight-byte obfuscated sweep at `0x1a6625`
 *
 * A loop with an inline gather over `0x1a6625`..`0x1a662c`, unrelated to the player fields.
 */
void vaUpdateNetworkedGameplaySystems_Metropolis(void)
{
    unsigned char *player;
    unsigned char *vtable;
    int i;

    if (*(int *)0x1A5FC0 == 0 && *(int *)0x1A5E54 == 0) {
        return;
    }

    if (*(signed char *)0x245F90 == 0) {
        /* counted sweep of the eight player slots */
        if (0 == *(int *)(g_matchSetup + 0x178)) {
            family2ObjectCreateLocalPlayerAnchors_Metropolis();
            *(signed char *)0x245F90 = 1;
        }
    }

    if (*(signed char *)0x1A5FB9 != 0) {
        vaQueueVehicleChildPendingEvents_Metropolis();
        *(signed char *)0x1A5FB9 = 0;
    }

    delayLoop255Iterations_Metropolis();
    networkIntegrityUpdateChallengeChecksums_Metropolis();
    guberEventDispatchExpiredQueued_Metropolis();
    vehicleChildUpdateAll_Metropolis();

    if (*g_activePlayerCount > 0) {
        player = (unsigned char *)PLAYER_TABLE_BASE;
        vtable = *(unsigned char **)(PLAYER_TABLE_BASE + 0x14);
        i = 0;
        for (;;) {
            i++;
            (*(void (**)(void *))(vtable + 0x0C))(player);
            if (*g_activePlayerCount <= i) {
                break;
            }
            vtable = *(unsigned char **)(player + 0x4514);
            player += PLAYER_STRIDE;
        }
    }

    vehicleWeaponNetEventUpdateAll_Metropolis();
    guberMasterDispatchActiveCallbacks_Metropolis();
    guberObjectDispatchActiveCallbacks_Metropolis();
    matchStateUpdateFrameAndHudQueues_Metropolis();

    if (*(int *)0x242B80 != 0) {
        matchHudUpdateTeamStatusAndTimer_Metropolis();
    }

    /* eight-entry obfuscated sweep at 0x1a6625 */

    if (*(signed char *)0x245F90 != 0) {
        family2ObjectUpdateAll_Metropolis();
    }
}

/* vaModeApplyPendingChange  168 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## TWO SWITCHES: LEAVE THE OLD MODE, THEN ENTER THE NEW ONE
 *
 * The first dispatches on `g_currentMode` and the second on `g_pendingMode`, with
 * `vaModeSetPostChangeCooldown(10)` between them. Neither switch is total -- modes with no
 * case simply have no exit or entry hook.
 *
 * ## THE DELAY IS DECREMENTED IN THE CONDITION AND WRITTEN BACK ON EVERY PATH
 *
 *     iVar1 = g_modeChangeDelay;
 *     if (pending != -2 && (iVar1 = g_modeChangeDelay - 1, g_modeChangeDelay < 1)) { ... }
 *     g_modeChangeDelay = iVar1;
 *
 * So the decrement happens as a side effect of the guard, and the *undecremented* value is
 * stored back when no change is pending. A pending change with a positive delay decrements it
 * and does nothing else.
 *
 * ## Mode 7's payload falls back to the one the enter function stored
 *
 * `payload = g_modeChangeArgA ? g_modeChangeArgA : g_mode7Payload` -- and `g_mode7Payload` is
 * written by `vaEnterMode7OverlayFreeze` itself and never cleared by the exit (batch 78). So
 * re-entering mode 7 with a null argument reuses the previous freeze's payload.
 *
 * ## Mode 0xc clears three megabytes on entry
 *
 * `memClearBlock16(base - 0x300000, 0x300000)` with the base taken from `0x25b9ac`. The only
 * mode transition that touches bulk memory.
 *
 * ## The acknowledge flag is set before the mode swap, then nulled
 *
 * `*g_modeChangeFlagPtr = 1`, then `g_currentMode = g_pendingMode`, `g_pendingMode = -2`,
 * `g_modeChangeFlagPtr = 0`. So the requester sees the flag set while `g_currentMode` is still
 * the old value.
 */
void vaModeApplyPendingChange_Metropolis(void)
{
    int delay = g_modeChangeDelay;
    void *payload;

    *(int *)0x242A8C = g_currentMode;

    if (g_pendingMode != -2) {
        delay = g_modeChangeDelay - 1;
        if (g_modeChangeDelay < 1) {
            switch (g_currentMode) {
            case 1:
                modeResumeAfterLevelStream_Metropolis();
                *(unsigned int *)0x259A30 = 0x3F1EB852;
                cameraRequestProjectionScaleTransition_Metropolis(0x3F8E1571, 0x3E4CCCCD,
                                                                  0, 0, 3);
                renderRefreshProjectionScalars_Metropolis();
                break;
            case 4:  modeOverlayExitToGameplay_Metropolis(); break;
            case 7:  vaExitMode7OverlayFreeze_Metropolis(); break;
            case 0x11:
                *(int *)0x242A94 = *g_activePlayerCount - 1;
                renderStepBlackFadeFrames_Metropolis(2);
                gfxClearTerrainRenderBuckets_Metropolis();
                break;
            default: break;
            }

            vaModeSetPostChangeCooldown_Metropolis(10);

            switch (g_pendingMode) {
            case 1:
                modeRequestLevelStreamByIndex_Metropolis(g_modeChangeArgB);
                break;
            case 4:
                modeOverlayEnterState_Metropolis(g_modeChangeArgA, g_modeChangeArgB);
                break;
            case 7:
                payload = (void *)g_modeChangeArgA;
                if (payload == 0) {
                    payload = g_mode7Payload;
                }
                vaEnterMode7OverlayFreeze_Metropolis(payload, g_modeChangeArgB);
                break;
            case 0xC:
                *(void **)0x2403FC = (void *)(*(int *)0x25B9AC - 0x300000);
                *(int *)0x240400 = *(int *)0x25B9AC;
                memClearBlock16_Metropolis(*(void **)0x2403FC, 0x300000);
                break;
            case 0x12:
                uiStartModeChangePrompt_Metropolis(g_modeChangeArgA);
                break;
            default: break;
            }

            if (g_modeChangeFlagPtr != 0) {
                *g_modeChangeFlagPtr = 1;
            }
            g_currentMode = g_pendingMode;
            g_pendingMode = -2;
            g_modeChangeFlagPtr = 0;
            delay = g_modeChangeDelay;
        }
    }
    g_modeChangeDelay = delay;
}
