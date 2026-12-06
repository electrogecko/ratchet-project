/* Match end-state snapshot assembly and winner selection.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern unsigned char g_matchStateGlobals[];       /* 0x34f2e0 */
extern unsigned char g_matchResultsSnapshot[];    /* 0x1fd968 */
extern unsigned char *D_2417C0;
extern void *D_2594A0[8];
extern int D_1A5F78;
extern int vaGAME_DATA_Metropolis;

extern void matchStateUndoElapsedTimeAdjustment_Metropolis(void);
extern void func_0x001206f4(void *destination);
extern void playerSoundClearQueuedPatternGroup_Metropolis(
    void *soundContext);
extern void *vaGetMissionDef_Metropolis(int playerIndex);
extern void renderQueueScreenSpriteCallback_Metropolis(
    void (*callback)(void), Moby *playerMoby);
extern void matchHudDrawEndStateMessageCallback_Metropolis(void);

#define MSF_U8(base, offset) \
    (*(unsigned char *)((unsigned char *)(base) + (offset)))
#define MSF_S8(base, offset) \
    (*(signed char *)((unsigned char *)(base) + (offset)))
#define MSF_S16(base, offset) \
    (*(short *)((unsigned char *)(base) + (offset)))
#define MSF_U16(base, offset) \
    (*(unsigned short *)((unsigned char *)(base) + (offset)))
#define MSF_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define MSF_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))

static int matchStateSelectIndividualWinner(
    const unsigned char *configuration, const unsigned char *snapshot)
{
    int winner = -1;
    int bestPrimary = -1;
    int tie = 0;
    int i;

    for (i = 0; i < 8; ++i) {
        int primary;

        if (MSF_S16(configuration, 0xE0 + i * 2) == -1)
            continue;
        primary = MSF_S16(snapshot, 0x140 + i * 4) -
                  MSF_S16(snapshot, 0x1B8 + i * 2);
        if (primary > bestPrimary) {
            winner = i;
            bestPrimary = primary;
            tie = 0;
        } else if (primary == bestPrimary) {
            short secondary = MSF_S16(snapshot, 0x142 + i * 4);
            short winnerSecondary =
                MSF_S16(snapshot, 0x142 + winner * 4);

            if (secondary < winnerSecondary) {
                winner = i;
                bestPrimary = primary;
                tie = 0;
            } else if (secondary == winnerSecondary) {
                tie = 1;
            }
        }
    }
    return tie ? -1 : MSF_I32(snapshot, 0x120 + winner * 4);
}

static int matchStateSelectTeamWinner(
    const unsigned char *configuration, const unsigned char *snapshot)
{
    int winningTeam = -1;
    int bestPrimary = -1;
    int bestSecondary = -1;
    int tie = 0;
    int team;

    for (team = 0; team < 8; ++team) {
        int primary = 0;
        int secondary = 0;
        int i;

        for (i = 0; i < 8; ++i) {
            if (MSF_S16(configuration, 0xE0 + i * 2) != -1 &&
                MSF_S16(configuration, 0xD0 + i * 2) == team) {
                primary += MSF_S16(snapshot, 0x140 + i * 4) -
                           MSF_S16(snapshot, 0x1B8 + i * 2);
                secondary += MSF_S16(snapshot, 0x142 + i * 4);
            }
        }
        if (primary > bestPrimary ||
            (primary == bestPrimary && secondary < bestSecondary)) {
            winningTeam = team;
            bestPrimary = primary;
            bestSecondary = secondary;
            tie = 0;
        } else if (primary == bestPrimary && secondary == bestSecondary) {
            tie = 1;
        }
    }
    return tie ? -1 : winningTeam;
}

/* matchStateFinalizeEndState_Metropolis  429 instructions
 * contract : freeze the live match tables into the results snapshot, build
 *            per-team result rows, select a winner, and queue the end-state HUD
 * confidence: high
 * matchable: NO -- retail has aligned and LDL/LDR/SDL/SDR matrix-copy paths
 * risks    : configuration/player/team ids and result-row counts are trusted;
 *            individual winner lookup assumes an eligible player exists
 *
 * Results 1/5 compute a winner. Results 2/3/4 copy the forwarded winner word.
 * Mode two selects individual or team scoring from config +0x19d; primary score
 * is score minus penalty, with lower secondary score winning an exact primary tie.
 */
void matchStateFinalizeEndState_Metropolis(int result)
{
    unsigned char *state = g_matchStateGlobals;
    unsigned char *snapshot = g_matchResultsSnapshot;
    unsigned char *configuration = D_2417C0;
    unsigned char *liveSummary = (unsigned char *)MSF_PTR(state, 0x20C);
    int i;

    MSF_I32(state, 0x08) = 2;
    MSF_I32(state, 0x1F0) = 1;
    MSF_I32(state, 0x1EC) = result;
    matchStateUndoElapsedTimeAdjustment_Metropolis();
    __builtin_memset(snapshot, 0, 0x82C);

    MSF_I32(snapshot, 0x80C) = MSF_I32(configuration, 0x180);
    MSF_I32(snapshot, 0x808) = MSF_I32(configuration, 0x184);
    MSF_I32(snapshot, 0x828) = MSF_S8(configuration, 0x19D);
    MSF_I32(snapshot, 0x818) = result;

    MSF_I32(snapshot, 0x1A4) = MSF_I32(liveSummary, 0x108);
    if (MSF_I32(liveSummary, 0x88) == 0) {
        MSF_I32(snapshot, 0x1A0) = MSF_I32(snapshot, 0x1A4);
        MSF_I32(snapshot, 0x1A4) = MSF_I32(liveSummary, 0x10C);
    } else {
        MSF_I32(snapshot, 0x1A0) = MSF_I32(liveSummary, 0x10C);
    }
    if (MSF_PTR(state, 0x210) != 0)
        MSF_I32(snapshot, 0x1AC) = MSF_S8(configuration, 0x198);

    __builtin_memcpy(snapshot + 0x1C8, state + 0x78, 0x120);
    MSF_I32(snapshot, 0x81C) = MSF_I32(state, 0x200);
    MSF_I32(snapshot, 0x820) = MSF_I32(state, 0x204);
    MSF_I32(snapshot, 0x824) = MSF_I32(state, 0x208);

    for (i = 0; i < 8; ++i) {
        unsigned char *player = (unsigned char *)D_2594A0[i];

        if (configuration == 0 || MSF_U8(configuration, i * 0x10) == 0)
            snapshot[i * 0x20] = 0;
        else
            func_0x001206f4(snapshot + i * 0x20);

        MSF_I32(snapshot, 0x100 + i * 4) = 0;
        if (player != 0) {
            int team;
            unsigned char *teamRow;
            int rowIndex;

            if (MSF_U8(player, 0x1A14) != 0) {
                MSF_I32(snapshot, 0x100 + i * 4) = 1;
                playerSoundClearQueuedPatternGroup_Metropolis(
                    MSF_PTR(player, 0x2534));
            }
            team = MSF_I32(player, 0x2548);
            MSF_I32(snapshot, 0x120 + i * 4) = team;
            teamRow = snapshot + 0x2E8 + team * 0xA4;
            rowIndex = MSF_I32(teamRow, 0x8C);
            MSF_I32(teamRow, 0x20 + rowIndex * 4) =
                MSF_I32(configuration, 0x110 + i * 4);
            MSF_I32(teamRow, 0x40 + rowIndex * 4) =
                MSF_I32(configuration, 0x130 + i * 4);
            MSF_I32(teamRow, rowIndex * 4) = i;
            MSF_I32(teamRow, 0x8C) = rowIndex + 1;
        }

        MSF_U16(snapshot, 0x140 + i * 4) = MSF_U16(state, 0x18 + i * 4);
        MSF_U16(snapshot, 0x142 + i * 4) = MSF_U16(state, 0x1A + i * 4);
        MSF_U8(snapshot, 0x160 + i) = MSF_U8(state, 0x38 + i);
        MSF_U8(snapshot, 0x168 + i) = MSF_U8(state, 0x40 + i);
        MSF_U8(snapshot, 0x170 + i) = MSF_U8(state, 0x48 + i);
        MSF_U8(snapshot, 0x178 + i) = MSF_U8(state, 0x50 + i);
        MSF_I32(snapshot, 0x180 + i * 4) = MSF_I32(state, 0x58 + i * 4);
        MSF_U16(snapshot, 0x1B8 + i * 2) = MSF_U16(state, 0x198 + i * 2);
    }

    MSF_I32(snapshot, 0x814) = D_1A5F78 - MSF_I32(state, 0x04);
    if (vaGAME_DATA_Metropolis != -1 &&
        vaGAME_DATA_Metropolis <= MSF_I32(snapshot, 0x814)) {
        MSF_I32(snapshot, 0x814) = vaGAME_DATA_Metropolis;
    }

    if (result >= 2 && result < 5) {
        MSF_I32(snapshot, 0x1A8) = MSF_I32(state, 0x10);
    } else if (result == 1 || result == 5) {
        int mode = MSF_I32(snapshot, 0x80C);

        if (mode == 2) {
            if (MSF_S8(configuration, 0x19D) != 0)
                MSF_I32(snapshot, 0x1A8) =
                    matchStateSelectTeamWinner(configuration, snapshot);
            else
                MSF_I32(snapshot, 0x1A8) =
                    matchStateSelectIndividualWinner(configuration, snapshot);
        } else if (mode == 1) {
            int first = MSF_I32(MSF_PTR(state, 0x210), 0x0C);
            int second = MSF_I32(MSF_PTR(state, 0x210), 0x08);

            if (first < second)
                MSF_I32(snapshot, 0x1A8) = 0;
            else if (first > second)
                MSF_I32(snapshot, 0x1A8) = 1;
            else
                MSF_I32(snapshot, 0x1A8) = -1;
        } else if (mode == 0) {
            MSF_I32(snapshot, 0x1A8) = -1;
        }
    }

    {
        unsigned char *player =
            (unsigned char *)vaGetMissionDef_Metropolis(0);

        renderQueueScreenSpriteCallback_Metropolis(
            matchHudDrawEndStateMessageCallback_Metropolis,
            (Moby *)MSF_PTR(player, 0x2524));
    }
}
