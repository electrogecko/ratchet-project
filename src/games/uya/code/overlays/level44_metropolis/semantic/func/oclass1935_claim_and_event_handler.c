/* oClass-1935 claim arbitration and event handling
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *vaPlayerStructArray_Metropolis[8];      /* 0x2494a0 */
extern unsigned char g_playerObfuscationStore[];              /* 0x3b6fe0 */
extern unsigned char g_playerCameraBlocks[];                  /* 0x24a040 */
extern unsigned char *g_spawnPoints_Metropolis;                /* 0x248680 */

extern void guberEventReadBytes_Metropolis(
    void *event, void *destination, int size);
extern void mobySetStateAndRememberPrevious_Metropolis(
    void *moby, int state, int previousState);
extern void cameraSetPlayerModeRequest_Metropolis(
    int playerSlot, int mode);
extern void cameraRequestScriptedMode_Metropolis(
    int playerSlot, const void *start, const void *end, int behavior,
    int durationTicks, unsigned int stateWord120);
extern void cameraSetScriptedModeStartVector_Metropolis(
    int playerSlot, const void *start);
extern void cameraSetScriptedModeEndVector_Metropolis(
    int playerSlot, const void *end);
extern void cameraSetScriptedModeBlendParams_Metropolis(
    int playerSlot, float rateA, float rateB);
extern void oClass1935QueueStateGuberEvent_Metropolis(
    Moby *moby, int stateValue, int forceReset, int durationTicks,
    float stateScalar);

static unsigned int oClass1935DecodePlayerMode(
    const unsigned char *player)
{
    const unsigned char *field = player + 0x19E4;
    unsigned char marker = field[0];
    unsigned char decodedBytes[8];
    unsigned int row;
    unsigned int key;
    int component;
    int step;

    if (marker == 0)
        return 0;
    row = ((unsigned int)field - marker) & 7u;
    for (component = 0, step = 0; step < 40;
         ++component, step += 5) {
        decodedBytes[component] = g_playerObfuscationStore[
            (((row + (unsigned int)step) & 7u) * 255u) + marker + 1u];
    }
    key = *(unsigned int *)&decodedBytes[0] ^ (unsigned int)field;
    return *(unsigned int *)&decodedBytes[4] ^ key;
}

static void oClass1935CallPlayerAction(
    unsigned char *player, int action, int arg2, int arg3, int arg4)
{
    unsigned char *vtable = *(unsigned char **)(player + 0x14);
    void (*callback)(void *, int, int, int, int) =
        *(void (**)(void *, int, int, int, int))(vtable + 0x34);

    callback(player, action, arg2, arg3, arg4);
}

/* oClass1935ClearPlayerClaim_Metropolis  115 instructions
 * contract : release the current player, optionally queue two reset events
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player index/table/moby pointers are trusted; the guarded +0x19e4
 *            decode uses store-A's step-five layout and pointer-derived key
 *
 * ## PLAYER MODE 0X31 SUPPRESSES THE FIVE-ARGUMENT ACTION CALLBACK
 */
void oClass1935ClearPlayerClaim_Metropolis(
    Moby *moby, int queueResetEvents)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    int playerIndex = *(int *)(pvars + 0x50);
    unsigned char *player = 0;

    if (playerIndex >= 0)
        player = vaPlayerStructArray_Metropolis[playerIndex];

    if (player != 0) {
        Moby *playerMoby = *(Moby **)(player + 0x2524);
        unsigned char *playerState = *(unsigned char **)(player + 0x2530);
        int suppressAction = 0;

        playerMoby->modeBits &= 0x7FFFu;
        if (playerState != 0 && playerState[0x27B] != 0 &&
            oClass1935DecodePlayerMode(player) == 0x31)
            suppressAction = 1;
        if (!suppressAction)
            oClass1935CallPlayerAction(player, 0, 1, 0, 1);

        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
        if (player[0x1A14] != 0)
            cameraSetPlayerModeRequest_Metropolis(player[0x24C9], 2);

        if (queueResetEvents != 0 && player[0x1A14] != 0) {
            oClass1935QueueStateGuberEvent_Metropolis(
                moby, 1, 1, 0xFA, *(float *)(pvars + 0x00));
            if (*(int *)(pvars + 0x34) != 0) {
                int durationTicks = (int)(
                    (unsigned int)*(int *)(pvars + 0x38) * 1000u);

                oClass1935QueueStateGuberEvent_Metropolis(
                    moby, 1, 1, durationTicks, 0.0f);
            }
        }
    }

    *(int *)(pvars + 0x14) = 0;
    *(int *)(pvars + 0x50) = -1;
}

static void oClass1935BeginClaimCamera(
    unsigned char *player, unsigned char *pvars)
{
    int playerSlot = player[0x24C9];
    unsigned char *camera = g_playerCameraBlocks + playerSlot * 0x460;
    unsigned char *spawn =
        g_spawnPoints_Metropolis + *(int *)(pvars + 0x20) * 0x80;

    cameraRequestScriptedMode_Metropolis(
        playerSlot, camera, camera + 0x10, 3, 0xB4, 0);
    cameraSetScriptedModeEndVector_Metropolis(playerSlot, spawn + 0x70);
    cameraSetScriptedModeStartVector_Metropolis(playerSlot, spawn + 0x30);
    cameraSetScriptedModeBlendParams_Metropolis(
        playerSlot, *(float *)(pvars + 0x28),
        *(float *)(pvars + 0x2C));
}

static void oClass1935AcceptPlayerClaim(
    Moby *moby, unsigned char *pvars, unsigned char *player,
    int claimTick)
{
    *(int *)(pvars + 0x14) = 0;
    *(int *)(pvars + 0x0C) = claimTick;
    *(int *)(pvars + 0x50) = *(int *)(player + 0x2544);
    oClass1935CallPlayerAction(player, 0x37, 1, 1, 1);
    moby->updateDist = (char)0xFF;

    if (player[0x1A14] != 0)
        oClass1935BeginClaimCamera(player, pvars);

    mobySetStateAndRememberPrevious_Metropolis(moby, 3, -1);
    if (*(int *)(pvars + 0x34) == 0) {
        unsigned char *playerObject =
            *(unsigned char **)(player + 0x2558);
        unsigned char *playerObjectState =
            *(unsigned char **)(playerObject + 4);

        if (*(int *)(playerObjectState + 0x40) == 0)
            mobySetStateAndRememberPrevious_Metropolis(moby, 4, -1);
    }

    *(int *)(pvars + 0x24) = 0;
    *(float *)(pvars + 0x18) =
        *(float *)(pvars + 0x00) * *(float *)(pvars + 0x30) *
        6.2831855f;
}

/* oClass1935HandleGuberEvent_Metropolis  249 instructions
 * contract : arbitrate type-one player claims or apply newer type-zero state
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : Ghidra mistypes integer pvar lanes as floats and drops three hidden
 *            camera/action arguments; timestamps use signed comparisons
 *
 * ## NEWER CLAIM TICKS WIN, WITH LOWER PLAYER INDEX BREAKING EXACT TIES
 */
void oClass1935HandleGuberEvent_Metropolis(Moby *moby, void *eventPointer)
{
    unsigned char *event = (unsigned char *)eventPointer;
    unsigned char *pvars = (unsigned char *)moby->pVar;
    unsigned int header = *(unsigned int *)(event + 0x00);
    unsigned int eventType = header & 0x0Fu;

    if (eventType == 1u) {
        int playerIndex;
        int claimTick;
        int currentPlayer;
        int accept = 0;
        unsigned char *player;

        guberEventReadBytes_Metropolis(event, &playerIndex, 4);
        guberEventReadBytes_Metropolis(event, &claimTick, 4);

        if (playerIndex == -1) {
            if (*(int *)(pvars + 0x0C) < claimTick) {
                *(int *)(pvars + 0x0C) = claimTick;
                oClass1935ClearPlayerClaim_Metropolis(moby, 0);
            }
            return;
        }

        currentPlayer = *(int *)(pvars + 0x50);
        if (currentPlayer == -1) {
            accept = 1;
        } else if (currentPlayer != playerIndex) {
            int currentTick = *(int *)(pvars + 0x0C);

            if (currentTick < claimTick ||
                (currentTick == claimTick && playerIndex < currentPlayer))
                accept = 1;
            if (accept)
                oClass1935ClearPlayerClaim_Metropolis(moby, 0);
        }

        player = vaPlayerStructArray_Metropolis[playerIndex];
        if (accept && player != 0) {
            oClass1935AcceptPlayerClaim(moby, pvars, player, claimTick);
            return;
        }
        moby->updateDist = 0x20;
        return;
    }

    if (eventType == 0u) {
        float stateScalar;
        int forceReset;
        int pvarValue;
        unsigned char stateValue;
        int deadline;
        int currentPlayerIndex;
        unsigned char *currentPlayer = 0;

        guberEventReadBytes_Metropolis(event, &stateScalar, 4);
        guberEventReadBytes_Metropolis(event, &forceReset, 4);
        guberEventReadBytes_Metropolis(event, &pvarValue, 4);
        guberEventReadBytes_Metropolis(event, &stateValue, 1);
        if (stateValue != 0)
            oClass1935ClearPlayerClaim_Metropolis(moby, 0);

        deadline = (int)(*(unsigned int *)(event + 4) + (header >> 13));
        if (*(int *)(pvars + 8) >= deadline)
            return;

        currentPlayerIndex = *(int *)(pvars + 0x50);
        if (currentPlayerIndex >= 0)
            currentPlayer =
                vaPlayerStructArray_Metropolis[currentPlayerIndex];

        if (forceReset != 0 || currentPlayer == 0 ||
            currentPlayer[0x1A14] == 0)
            *(float *)(pvars + 0x00) = stateScalar;

        *(int *)(pvars + 0x08) = deadline;
        *(float *)(pvars + 0x04) = stateScalar;
        if (*(float *)(pvars + 0x00) == 0.0f ||
            *(float *)(pvars + 0x00) == 1.0f)
            *(int *)(pvars + 0x5C) = pvarValue;

        if (*(int *)(pvars + 0x34) != 0 && forceReset != 0) {
            if (*(float *)(pvars + 0x00) == 1.0f) {
                mobySetStateAndRememberPrevious_Metropolis(moby, 5, -1);
            } else if (moby->state == 5) {
                mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
            }
        }
    }
}
