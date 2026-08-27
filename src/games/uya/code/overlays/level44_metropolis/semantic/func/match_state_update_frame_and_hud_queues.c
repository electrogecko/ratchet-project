/* Match-state frame progression and HUD callback queue management.
 * Task 13 semantic reconstruction -- not linked. UI callbacks stay external.
 */
#include "uya_overlay_types.h"

extern unsigned char g_matchStateGlobals[]; /* 0x34f2e0 */
extern int *g_playerCount;                   /* 0x2412a0 */
extern int g_matchTextQueueCount;            /* 0x249620 */
extern int g_matchTextQueueTimers[];         /* 0x249600 */
extern int g_matchTransitionMode;             /* 0x2415c0 */
extern int g_levelReloadAuxiliary;            /* 0x242a94 */
extern int g_matchCurrentTick;                /* 0x1a5f78 */
extern int g_matchHostCount;                  /* 0x1a5f7c */
extern unsigned char g_matchIsHost;           /* 0x1a5fb8 */
extern int g_matchIsRemoteSession;            /* 0x1a5fc0 */
extern unsigned char g_matchAdjustmentDone;   /* 0x1a5f0c */
extern float g_matchElapsedThresholdSeconds;  /* 0x1a6bcc */
extern unsigned char g_matchForcedEnd;        /* 0x246560 */
extern unsigned char *g_matchRules;           /* 0x2417c0 */
extern unsigned char *vaPlayerStructArray_Metropolis[];

extern unsigned char *vaGetMissionDef_Metropolis(int index);
extern void playerSoundClearQueuedPatternGroup_Metropolis(void *soundContext);
extern void renderQueueScreenSpriteCallback_Metropolis(
    void (*callback)(void *), void *argument);
extern void matchHudDrawEndStateMessageCallback_Metropolis(void *argument);
extern void matchHudDrawTimedTextMessagesCallback_Metropolis(void *argument);
extern void matchHudDrawScoreEventListCallback_Metropolis(void *argument);
extern void levelRequestBlockingReload_Metropolis(int levelId, int mode);
extern void memCopy_Metropolis(void *destination, const void *source, int size);
extern void matchStateSendForwardedSummaryPacket_Metropolis(int resultCode);
extern void vaGameEndFunc_Metropolis(int reason);
extern void matchStateApplyElapsedTimeAdjustment_Metropolis(void);

#define MSU_I8(base, offset) \
    (*(signed char *)((unsigned char *)(base) + (offset)))
#define MSU_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define MSU_I16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define MSU_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define MSU_F32(base, offset) \
    (*(float *)((unsigned char *)(base) + (offset)))
#define MSU_PTR(base, offset) \
    (*(unsigned char **)((unsigned char *)(base) + (offset)))

/* matchStateUpdateFrameAndHudQueues_Metropolis  317 instructions
 * contract : advance end-state/reload timing, age HUD queues, enforce elapsed
 *            and score win conditions, and enqueue the owned draw callbacks
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : match-rule, player, score, and three-entry HUD queue tables are
 *            trusted; UI draw callbacks are deliberately external ownership
 */
void matchStateUpdateFrameAndHudQueues_Metropolis(void)
{
    unsigned char *state = g_matchStateGlobals;
    int i;

    if (MSU_I32(state, 0x1F0) != 0) {
        for (i = 0; i < *g_playerCount; ++i) {
            unsigned char *player = vaGetMissionDef_Metropolis(i);
            playerSoundClearQueuedPatternGroup_Metropolis(
                MSU_PTR(player, 0x2534));
        }
        MSU_I32(state, 0x1F0)++;
        renderQueueScreenSpriteCallback_Metropolis(
            matchHudDrawEndStateMessageCallback_Metropolis,
            MSU_PTR(vaGetMissionDef_Metropolis(0), 0x2524));
        if (MSU_I32(state, 0x1F0) < 300)
            return;
        g_matchTransitionMode = g_matchIsRemoteSession != 0 ? 3 : 4;
        g_levelReloadAuxiliary = 0;
        levelRequestBlockingReload_Metropolis(0x27, 1);
        return;
    }

    if (g_matchTextQueueCount != 0) {
        for (i = 0; i < g_matchTextQueueCount; ++i) {
            int oldTimer = g_matchTextQueueTimers[i];
            g_matchTextQueueTimers[i] = oldTimer - 1;
            if (oldTimer - 1 == 0) {
                --g_matchTextQueueCount;
                if (i < g_matchTextQueueCount) {
                    g_matchTextQueueTimers[i] =
                        g_matchTextQueueTimers[g_matchTextQueueCount];
                    memCopy_Metropolis(
                        state + 0x218 + i * 0x30,
                        state + 0x218 + g_matchTextQueueCount * 0x30,
                        0x30);
                }
            }
        }
        renderQueueScreenSpriteCallback_Metropolis(
            matchHudDrawTimedTextMessagesCallback_Metropolis, 0);
    }

    MSU_I32(state, 0x00C) = g_matchHostCount;
    if (MSU_I32(state, 0x004) == -1) {
        MSU_I32(state, 0x008) = 1;
        MSU_I32(state, 0x004) = g_matchCurrentTick;
        if (g_matchIsHost != 0)
            matchStateSendForwardedSummaryPacket_Metropolis(-1);
    }
    if (g_matchForcedEnd != 0 ||
        (MSU_I32(state, 0x000) != -1 &&
         MSU_I32(state, 0x000) <= g_matchCurrentTick - MSU_I32(state, 0x004))) {
        vaGameEndFunc_Metropolis(1);
    }
    if (g_matchAdjustmentDone == 0 &&
        g_matchCurrentTick - MSU_I32(state, 0x004) > 0 &&
        g_matchElapsedThresholdSeconds * 1000.0f <
            (float)(g_matchCurrentTick - MSU_I32(state, 0x004))) {
        matchStateApplyElapsedTimeAdjustment_Metropolis();
    }

    if (g_matchIsHost != 0 && MSU_I32(state, 0x1F0) == 0) {
        int mode = MSU_I32(g_matchRules, 0x180);

        if (mode == 1) {
            int target = MSU_I8(g_matchRules, 0x198);
            if (target > 0) {
                unsigned char *score = MSU_PTR(state, 0x210);
                if (MSU_I32(score, 0x08) >= target) {
                    MSU_I32(state, 0x010) = 0;
                    vaGameEndFunc_Metropolis(4);
                } else if (MSU_I32(score, 0x0C) >= target) {
                    MSU_I32(state, 0x010) = 1;
                    vaGameEndFunc_Metropolis(4);
                }
            }
        } else if (mode == 0) {
            if (MSU_I32(state, 0x010) != -1)
                vaGameEndFunc_Metropolis(3);
        } else if (mode == 2 && g_matchRules != 0 &&
                   MSU_I8(g_matchRules, 0x197) > 0) {
            int target = MSU_I8(g_matchRules, 0x197);
            int teamMode = MSU_I8(g_matchRules, 0x19D);

            for (i = 0; i < 8; ++i) {
                int scoreDelta = 0;
                if (teamMode == 0) {
                    if (MSU_I16(g_matchRules, 0x0E0 + i * 2) != -1) {
                        scoreDelta = MSU_I16(state, 0x018 + i * 4) -
                                     MSU_I16(state, 0x198 + i * 2);
                        if (scoreDelta >= target) {
                            unsigned char *player = vaPlayerStructArray_Metropolis[i];
                            unsigned char *object = MSU_PTR(player, 0x2558);
                            object = MSU_PTR(object, 0x04);
                            MSU_I32(state, 0x010) = MSU_I32(object, 0x40);
                            vaGameEndFunc_Metropolis(2);
                            break;
                        }
                    }
                } else {
                    int j;
                    for (j = 0; j < 8; ++j) {
                        if (MSU_I16(g_matchRules, 0x0E0 + j * 2) != -1 &&
                            MSU_I16(g_matchRules, 0x0D0 + j * 2) == i) {
                            scoreDelta += MSU_I16(state, 0x018 + j * 4) -
                                          MSU_I16(state, 0x198 + j * 2);
                        }
                    }
                    if (scoreDelta >= target) {
                        MSU_I32(state, 0x010) = i;
                        vaGameEndFunc_Metropolis(2);
                        break;
                    }
                }
            }
        }
    }

    if (MSU_I32(state, 0x1A8) != 0 && g_matchRules != 0) {
        renderQueueScreenSpriteCallback_Metropolis(
            matchHudDrawScoreEventListCallback_Metropolis, 0);
        for (i = 0; i < 3; ++i) {
            int *record = (int *)(state + 0x1B8 + i * 0x14);
            if (record[1] == 0) {
                if (record[0] != 0 && --record[0] == 0)
                    MSU_I32(state, 0x1A8)--;
            } else {
                record[1]--;
            }
        }
    }
}
