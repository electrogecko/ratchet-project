/* Teleporter-pad access, per-player event, and prompt controller.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

typedef struct TeleporterPadVec4 {
    float x;
    float y;
    float z;
    float w;
} TeleporterPadVec4;

extern int *g_missionCount;                                /* 0x2412a0 */
extern unsigned char *g_effectControllerGameState;         /* 0x2417c0 */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;         /* 0x2485dc */
extern unsigned char *g_matchTeamControlTable;             /* 0x34f4ec */
extern unsigned char g_obfStoreA[];                        /* 0x3b6fe0 */
extern unsigned char vaPlayerObfuscateAddr_Metropolis[];   /* 0x3b6fe1 */
extern unsigned char g_rosterRequestTable[];               /* 0x3a18a0 */

extern void vaMobyDeleteFunc_Metropolis(Moby *moby);       /* 0x46a7b0 */
extern void guberMobyEnsureStatic_Metropolis(Moby *moby);  /* 0x531dd8 */
extern void mobySetStateAndRememberPrevious_Metropolis(
    Moby *moby, int state, int previousState);             /* 0x475180 */
extern void *vaGetMissionDef_Metropolis(int index);        /* 0x4dfbe8 */
extern int vaFastDecTimeShort_Metropolis(short *timer);    /* 0x451ba8 */
extern int attachedMobyHasQueuedPlayerIndexedEffectGuberEvent_Metropolis(
    Moby *moby, int playerIndex);                          /* 0x408288 */
extern void attachedMobyQueuePlayerIndexedEffectGuberEvent_Metropolis(
    float effectParam, Moby *moby, int playerIndex,
    const float *position, int flag);                      /* 0x4081e0 */
extern int uiHudTextWidgetHasVisibleAlpha_Metropolis(void);/* 0x4695d8 */
extern void uiShowPopupMessage_Metropolis(
    int messageId, int mode, unsigned int localIndex);     /* 0x47f850 */

#define TELE_I32(base, offset) \
    (*(int *)((unsigned char *)(base) + (offset)))
#define TELE_PTR(base, offset) \
    (*(void **)((unsigned char *)(base) + (offset)))

#define STORE_A_STRIDE 255

static unsigned int teleporterPadDecodeGuardedWord(
    const unsigned char *field)
{
    unsigned char decoded[8];
    unsigned int address =
        (unsigned int)(field - (const unsigned char *)0);
    unsigned int marker = *field;
    unsigned int row;
    unsigned int key;
    int byteIndex;
    int step;

    if (marker == 0)
        return 0;

    row = (address - marker) & 7;
    for (byteIndex = 0, step = 0; step < 40; ++byteIndex, step += 5) {
        decoded[byteIndex] = vaPlayerObfuscateAddr_Metropolis[
            ((row + step) & 7) * STORE_A_STRIDE + marker];
    }
    key = *(unsigned int *)&decoded[0] ^ address;
    return *(unsigned int *)&decoded[4] ^ key;
}

/* teleporterPadUpdate_Metropolis  367 instructions
 * contract : initialize the static teleporter, evaluate each owning player's
 *            linked-team/state gates, and queue movement events or prompt messages
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : retail trusts every mission player before its nominal null test and
 *            uses lq/sq for the event position; UI routines remain external ownership
 */
void teleporterPadUpdate_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;

    if (*(unsigned short *)((unsigned char *)moby + 0x96) < 0x7ffd)
        ++*(unsigned short *)((unsigned char *)moby + 0x96);

    if (moby->state == 0) {
        int slot;

        if (*(signed char *)(g_effectControllerGameState + 0x195) == 0) {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
        guberMobyEnsureStatic_Metropolis(moby);
        for (slot = 3; slot >= 0; --slot)
            *(short *)(pvars + 0x40 + slot * 2) = 0;
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        return;
    }

    if (moby->state == 1 && TELE_I32(pvars, 0x00) != -1) {
        Moby *linkedMoby = 0;
        int linkedTeam = -1;
        int linkedAllowsUse = 1;
        int gameMode = TELE_I32(g_effectControllerGameState, 0x180);
        int linkedIndex = TELE_I32(pvars, 0x1c);
        int playerSlot = 0;

        if (linkedIndex >= 0) {
            unsigned char *linkedPvars;
            int classIndex;

            linkedMoby = (Moby *)(
                vaBEGIN_MOBY_PTR_Metropolis + linkedIndex * 0x100);
            linkedPvars = (unsigned char *)linkedMoby->pVar;
            linkedAllowsUse = TELE_I32(linkedPvars, 0x40);
            classIndex = TELE_I32(linkedPvars, 0x1c);
            linkedTeam = *(int *)(
                g_matchTeamControlTable + classIndex * 4 + 0x88);
            if (gameMode == 2)
                linkedAllowsUse = 1;
            else if (gameMode == 1)
                linkedAllowsUse = 0;
        }

        while (playerSlot < *g_missionCount) {
            unsigned char *player =
                (unsigned char *)vaGetMissionDef_Metropolis(playerSlot);
            unsigned int localIndex = player[0x24c9];
            short *promptTimer =
                (short *)(pvars + 0x40 + localIndex * 2);

            vaFastDecTimeShort_Metropolis(promptTimer);
            if (player != 0) {
                int *trackedPlayer =
                    (int *)(pvars + 0x50 + localIndex * 4);
                int *messageId =
                    (int *)(pvars + 0x60 + localIndex * 4);

                *trackedPlayer = 0;
                if (*(Moby **)(player + 0x2cc) == moby &&
                    teleporterPadDecodeGuardedWord(player + 0x19e6) != 20u) {
                    int blockedSpecialState = 0;

                    if (*(void **)(player + 0x2530) != 0 &&
                        *(unsigned char *)(
                            *(unsigned char **)(player + 0x2530) + 0x27b) != 0) {
                        blockedSpecialState =
                            teleporterPadDecodeGuardedWord(
                                player + 0x19e4) == 49u;
                    }

                    if (!blockedSpecialState &&
                        *(short *)(player + 0x2de) < 14 &&
                        TELE_I32(g_rosterRequestTable,
                            TELE_I32(player, 0x2544) * 28) != 5) {
                        int rosterIndex = TELE_I32(player, 0x2544);
                        int playerTeam = TELE_I32(player, 0x2548);
                        int playerBusy = TELE_I32(player, 0x251c) != 0;
                        int canActivate =
                            (linkedAllowsUse != 0 || linkedTeam == playerTeam) &&
                            !playerBusy;

                        *trackedPlayer = (int)player;
                        if (canActivate) {
                            TELE_I32(g_rosterRequestTable, rosterIndex * 28) = 4;
                            TELE_I32(g_rosterRequestTable, rosterIndex * 28 + 8) = 10;
                            *messageId = linkedMoby != 0 ? 0x0a40 : 0x0a41;

                            if ((TELE_I32(
                                    *(unsigned char **)(player + 0x2534),
                                    0x1a4) & 0x10) != 0) {
                                TeleporterPadVec4 eventPosition;

                                if (attachedMobyHasQueuedPlayerIndexedEffectGuberEvent_Metropolis(
                                        moby, rosterIndex)) {
                                    return;
                                }
                                if (teleporterPadDecodeGuardedWord(
                                        player + 0x19e4) == 0x66u) {
                                    return;
                                }

                                eventPosition =
                                    *(const TeleporterPadVec4 *)moby->position;
                                eventPosition.z += 0.2f;
                                attachedMobyQueuePlayerIndexedEffectGuberEvent_Metropolis(
                                    *(float *)(
                                        *(unsigned char **)(player + 0x2524) + 0xf8),
                                    moby, rosterIndex,
                                    (const float *)&eventPosition,
                                    linkedMoby != 0);
                                return;
                            }
                        } else {
                            *messageId = -1;
                            if (playerBusy && playerTeam == linkedTeam)
                                *messageId = 0x1701;
                            else if (gameMode == 0)
                                *messageId = 0x0a3f;
                        }

                        if (uiHudTextWidgetHasVisibleAlpha_Metropolis()) {
                            if (*promptTimer < 120)
                                *promptTimer = 120;
                        } else if (*promptTimer == 0 && *messageId != -1) {
                            uiShowPopupMessage_Metropolis(
                                *messageId, -1, localIndex);
                            *promptTimer = 420;
                        }
                    }
                }
            }
            ++playerSlot;
        }
    }
}
