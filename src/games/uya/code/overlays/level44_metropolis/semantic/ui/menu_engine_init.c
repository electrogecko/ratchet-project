/* Menu engine bring-up and gameplay HUD group entry
 * (Task 17, semantic reconstruction -- not linked).
 *
 * uiInitMenuEngine is the cluster's root: levelMainFrameLoop calls it, and it
 * constructs everything the other 200-odd ui functions assume exists -- the
 * property maps, the screen metrics, the engine state, five group handles,
 * ten provider slots and two allocator buffers.
 */
#include "uya_overlay_types.h"

extern void  guiSetWideScaleFlag_Metropolis(int on);                       /* 0x4c43a0, Task 18 */
extern void  uiInitWidgetPropertyHandlers_Metropolis(void);                /* 0x4d6ca8 */
extern void  uiInitDefaultScreenMetrics_Metropolis(int mode);              /* 0x4d4d70 */
extern void *uiInitEngineState_Metropolis(void);                           /* 0x4d4628 */
extern void *uiGetPlayerGroupHandle_Metropolis(int player);                /* 0x49ac50 */
extern void  uiInitGroupHandle_Metropolis(void *group, int index);         /* 0x4d3518 */
extern int   uiRegisterEngineGroupHandle_Metropolis(void *eng, int i, void *g); /* 0x4d46f8 */
extern void *uiGetSharedHudImageProvider_Metropolis(void);                 /* 0x4a0180 */
extern void *uiGetPlayerHudImageProvider_Metropolis(int player);           /* 0x4a01b8 */
extern void *uiGetStaticHudImageProvider_Metropolis(void);                 /* 0x4a0240 */
extern void *uiGetRadarImageProvider_Metropolis(int player);               /* 0x4a0270 */
extern int   uiRegisterProviderSlot_Metropolis(void *eng, int slot, void *p);/* 0x4d43d0 */
extern int   uiCreateEngineGroupBuffer_Metropolis(void *eng, int group, int cap,
                                                  void *buffer, int blockSize); /* 0x4d4730 */
extern int   uiSetEngineCurrentGroupIndex_Metropolis(void *eng, int index); /* 0x4d4848 */
extern void  uiEnterGameplayHudGroups_Metropolis(void);                    /* 0x49af08 */

extern void *uiGetTeamStatusHudHandle_Metropolis(int slot);                /* 0x49de58 */
extern void *uiGetMatchTimerHudHandle_Metropolis(int slot);                /* 0x4a71c0 */
extern void *uiGetRadarInsetHudHandle_Metropolis(int slot);                /* 0x4a33d8 */
extern void *uiGetPlayerPercentHudHandle_Metropolis(int player);           /* 0x49be18 */
extern void *uiGetPlayerStatusHudHandle_Metropolis(int player);            /* 0x49ed70 */
extern void *uiGetPlayerRosterHudHandle_Metropolis(int player);            /* 0x4a6540 */
extern void *uiGetRadarHudHandle_Metropolis(int player);                   /* 0x4a2d48 */
extern void *uiGetPlayerScoreStatusHudHandle_Metropolis(int player);       /* 0x4a4980 */
extern void  uiClearMenuHandleState_Metropolis(void *handle);              /* 0x4d4a18 */
extern int   uiSelectActiveGroup_Metropolis(int index);                    /* 0x4d5e48 */
extern int   uiQueueHandleInActiveGroup_Metropolis(void *handle);          /* 0x4d5fc8 */
extern void  uiSetPlayerActiveFlag_Metropolis(int player, int on);         /* 0x49ac40 */

extern void *g_uiEngineSingleton_Metropolis;   /* 0x2493d0; state pointer at +4 */
extern int  *g_uiPlayerCountPtr_Metropolis;    /* 0x2412a0 */
extern int   g_uiPendingLevelId_Metropolis;    /* 0x24145c */
extern unsigned char g_uiCurrentLevelId_Metropolis; /* 0x1a4854 */
extern unsigned char g_uiGroupBuffer0_Metropolis[1024];    /* 0x293740 */
extern unsigned char g_uiGroupBuffer1_Metropolis[0x1e800]; /* 0x293340 */

/* ==========================================================================
 * uiInitMenuEngine_Metropolis  0x49ace0  552 bytes / 138 words
 * proposed: name retained == TSV_symbol 0x49ace0
 * contract: () -> int   (1 only if BOTH group buffers were created)
 * confidence: high; risks: no group-handle or provider registration result is
 *             checked, so a rejected registration is silent
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * THE RADAR PROVIDER REGISTRATION IS WRONG IN RETAIL, and it is the kind of
 * wrong that a paraphrase would quietly "fix".  Provider slots 6..9 take the
 * per-player radar providers, and the four calls pass player indices
 *
 *     slot 6 -> 0,  slot 7 -> 1,  slot 8 -> 1,  slot 9 -> 1
 *
 * -- three consecutive `addiu $4,$0,1` at 0x49ae28, 0x49ae40 and 0x49ae58.
 * Players 2 and 3 never get their radar provider registered; slots 8 and 9
 * hold a second and third reference to player 1's.  The parallel
 * uiGetPlayerHudImageProvider block immediately above it does pass 0,1,2,3
 * correctly, which is what makes the radar block look right at a glance.
 * Preserved exactly as retail has it.
 *
 * uiInitEngineState IS CALLED TWICE on a cold start path that cannot happen.
 * It runs unconditionally at 0x49ad10, and batch 10 established it always
 * republishes the static state block -- so the `engine[+4] == 0` test at
 * 0x49ad20 is answered by the call that just ran, and the second call at
 * 0x49ad2c is unreachable in practice.  Both are written out.
 *
 * uiGetPlayerGroupHandle is likewise called twice per group with the same
 * argument, once to initialize and once to register.  The house pattern.
 *
 * THE TAIL GATE uses two different globals against the same constant 0x27 with
 * opposite senses: it enters the gameplay HUD groups only when the pending
 * level id is NOT 0x27 and the current level id IS 0x27.  0x27 is the level
 * the pause-root exit path requests a blocking reload of, so the pair reads as
 * "we are in level 0x27 and not on our way out of it".
 *
 * The return value is the AND of a constant 1 with both buffer-creation
 * results, each normalized through `sltu $0`.  Group registration and provider
 * registration results are all discarded.
 */
int uiInitMenuEngine_Metropolis(void)
{
    void *engine;
    void *group;
    int i, ok = 1;

    guiSetWideScaleFlag_Metropolis(1);
    uiInitWidgetPropertyHandlers_Metropolis();
    uiInitDefaultScreenMetrics_Metropolis(0);      /* mode 0 -> 512x416 */
    uiInitEngineState_Metropolis();

    engine = &g_uiEngineSingleton_Metropolis;
    if (*(void **)((char *)engine + 4) == 0)
        engine = uiInitEngineState_Metropolis();   /* unreachable, see note */

    for (i = 0; i < 5; i++) {
        uiInitGroupHandle_Metropolis(uiGetPlayerGroupHandle_Metropolis(i), i);
        group = uiGetPlayerGroupHandle_Metropolis(i);   /* second lookup, retail */
        uiRegisterEngineGroupHandle_Metropolis(engine, i, group);
    }

    uiRegisterProviderSlot_Metropolis(engine, 0, uiGetSharedHudImageProvider_Metropolis());
    uiRegisterProviderSlot_Metropolis(engine, 1, uiGetPlayerHudImageProvider_Metropolis(0));
    uiRegisterProviderSlot_Metropolis(engine, 2, uiGetPlayerHudImageProvider_Metropolis(1));
    uiRegisterProviderSlot_Metropolis(engine, 3, uiGetPlayerHudImageProvider_Metropolis(2));
    uiRegisterProviderSlot_Metropolis(engine, 4, uiGetPlayerHudImageProvider_Metropolis(3));
    uiRegisterProviderSlot_Metropolis(engine, 5, uiGetStaticHudImageProvider_Metropolis());
    uiRegisterProviderSlot_Metropolis(engine, 6, uiGetRadarImageProvider_Metropolis(0));
    uiRegisterProviderSlot_Metropolis(engine, 7, uiGetRadarImageProvider_Metropolis(1));
    uiRegisterProviderSlot_Metropolis(engine, 8, uiGetRadarImageProvider_Metropolis(1)); /* retail: 1, not 2 */
    uiRegisterProviderSlot_Metropolis(engine, 9, uiGetRadarImageProvider_Metropolis(1)); /* retail: 1, not 3 */

    ok = ok & (uiCreateEngineGroupBuffer_Metropolis(engine, 0, 1024,
                   g_uiGroupBuffer0_Metropolis, 16) != 0);
    ok = ok & (uiCreateEngineGroupBuffer_Metropolis(engine, 1, 0x1e800,
                   g_uiGroupBuffer1_Metropolis, 100) != 0);

    uiSetEngineCurrentGroupIndex_Metropolis(engine, 0);

    if (g_uiPendingLevelId_Metropolis != 0x27 && g_uiCurrentLevelId_Metropolis == 0x27)
        uiEnterGameplayHudGroups_Metropolis();

    return ok;
}

/* ==========================================================================
 * uiEnterGameplayHudGroups_Metropolis  0x49af08  388 bytes / 97 words
 * proposed: name retained == TSV_symbol 0x49af08
 * contract: () -> void
 * confidence: high; risks: every select/queue result discarded
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * Two phases per handle family, and the order is the point: EVERY handle is
 * cleared first, then the group is selected, then the same handles are queued.
 * The singleton families (team status, match timer, radar inset) are cleared
 * and queued around a single group selection; the five per-player families
 * repeat the pattern once per player with the group set to the PLAYER INDEX.
 *
 * `movn $16,$0,$2` at 0x49af38 selects the singleton group: $2 is
 * `playerCount < 2`, and MOVN WRITES ON NONZERO, so fewer than two players
 * gives group 0 and two or more gives group 4.  Reading it as move-if-zero
 * swaps the split-screen and full-screen HUD layouts.
 *
 * The radar-inset handle is cleared but NOT queued in the singleton phase --
 * it is fetched at 0x49af7c and queued at 0x49af84, after the group has
 * already been selected, so it rides the same selection as the other two.
 * Match timer is fetched twice (0x49af44 and 0x49af6c) exactly like the
 * duplicated getters elsewhere in this cluster.
 *
 * The per-player loop runs `player < *g_uiPlayerCountPtr` and re-reads the
 * count from memory on every iteration, so a count that changes mid-loop is
 * honoured.  It also calls uiSetPlayerActiveFlag(player, 0) between the clear
 * and the queue phases.  The routine ends by selecting group 0 unconditionally.
 */
void uiEnterGameplayHudGroups_Metropolis(void)
{
    int group, player;

    /* movn: nonzero condition writes, so <2 players -> group 0, else 4 */
    group = (*g_uiPlayerCountPtr_Metropolis < 2) ? 0 : 4;

    uiClearMenuHandleState_Metropolis(uiGetTeamStatusHudHandle_Metropolis(0));
    uiClearMenuHandleState_Metropolis(uiGetMatchTimerHudHandle_Metropolis(0));
    uiSelectActiveGroup_Metropolis(group);
    uiQueueHandleInActiveGroup_Metropolis(uiGetTeamStatusHudHandle_Metropolis(0));
    uiQueueHandleInActiveGroup_Metropolis(uiGetMatchTimerHudHandle_Metropolis(0));
    uiQueueHandleInActiveGroup_Metropolis(uiGetRadarInsetHudHandle_Metropolis(0));

    for (player = 0; player < *g_uiPlayerCountPtr_Metropolis; player++) {
        uiClearMenuHandleState_Metropolis(uiGetPlayerPercentHudHandle_Metropolis(player));
        uiClearMenuHandleState_Metropolis(uiGetPlayerStatusHudHandle_Metropolis(player));
        uiClearMenuHandleState_Metropolis(uiGetPlayerRosterHudHandle_Metropolis(player));
        uiClearMenuHandleState_Metropolis(uiGetRadarHudHandle_Metropolis(player));
        uiClearMenuHandleState_Metropolis(uiGetPlayerScoreStatusHudHandle_Metropolis(player));
        uiSetPlayerActiveFlag_Metropolis(player, 0);
        uiSelectActiveGroup_Metropolis(player);
        uiQueueHandleInActiveGroup_Metropolis(uiGetPlayerPercentHudHandle_Metropolis(player));
        uiQueueHandleInActiveGroup_Metropolis(uiGetPlayerStatusHudHandle_Metropolis(player));
        uiQueueHandleInActiveGroup_Metropolis(uiGetPlayerRosterHudHandle_Metropolis(player));
        uiQueueHandleInActiveGroup_Metropolis(uiGetRadarHudHandle_Metropolis(player));
        uiQueueHandleInActiveGroup_Metropolis(uiGetPlayerScoreStatusHudHandle_Metropolis(player));
    }

    uiSelectActiveGroup_Metropolis(0);
}
