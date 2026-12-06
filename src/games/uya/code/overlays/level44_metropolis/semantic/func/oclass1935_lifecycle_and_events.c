/* oClass-1935 lifecycle and guber-event helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int D_242A94;                                      /* 0x242a94 */
extern int D_241298;                                      /* 0x241298 */
extern int D_1A5F78;                                      /* 0x1a5f78 */
extern float D_2477C0;                                    /* 0x2477c0 */
extern unsigned int D_2477B8[];                           /* 0x2477b8 */
extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;         /* 0x2485dc */
extern unsigned char *mobyDynamicEnd_Metropolis;           /* 0x2485e4 */

extern void mobyTerrainInstancePlaceOnce_Metropolis(
    Moby *moby, int instanceGroup);
extern void mobySetStateAndRememberPrevious_Metropolis(
    void *moby, int state, int previousState);
extern void vaMobyDeleteFunc_Metropolis(void *moby);
extern void *vaMobyCreateFunc_Metropolis(int oClass, int pvarBytes);
extern void mobyRefreshTransformBoundsAndGrid_Metropolis(void *moby);
extern void *guberEventCreateForMoby_Metropolis(
    void *moby, int type, int arg2, int durationTicks);
extern void guberEventWriteBytes_Metropolis(
    void *event, const void *source, int size);

/* oClass1935EnterActiveState_Metropolis  17 instructions
 * contract : place a state-zero instance in any terrain group, then enter state one
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the terrain placement's second argument is signed -1; an earlier
 *            reconstruction incorrectly omitted that ABI argument and is corrected
 *
 * ## THE TERRAIN INSTANCE SEARCH EXPLICITLY USES GROUP -1
 */
void oClass1935EnterActiveState_Metropolis(Moby *moby)
{
    if (moby->state == 0) {
        mobyTerrainInstancePlaceOnce_Metropolis(moby, -1);
        mobySetStateAndRememberPrevious_Metropolis(moby, 1, -1);
    }
}

/* oClass1935DeleteForLocalPlayerSlot_Metropolis  23 instructions
 * contract : delete the locally owned instance, otherwise clear mode bits 0/6
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : non-null pvars imply pvar word zero is a valid player pointer; retail
 *            dereferences it without a second null check
 *
 * ## ONLY THE LOCAL PLAYER-SLOT MATCH TAKES THE EARLY DELETE RETURN
 */
void oClass1935DeleteForLocalPlayerSlot_Metropolis(Moby *moby)
{
    if (D_242A94 != 0 && moby->pVar != 0) {
        unsigned char *player = *(unsigned char **)moby->pVar;

        if (player[0x24C9] == D_241298) {
            vaMobyDeleteFunc_Metropolis(moby);
            return;
        }
    }
    moby->modeBits &= 0xFFBEu;
}

/* oClass1935QueueStateGuberEvent_Metropolis  45 instructions
 * contract : queue float, reset word, pvar +0x50, and one-byte state payload
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : Ghidra omitted the independent f12 argument and rendered its first
 *            four-byte payload uninitialized; float and integer ABI lanes are separate
 *
 * ## THE TYPE-ZERO PAYLOAD IS EXACTLY THIRTEEN BYTES IN FOUR WRITES
 */
void oClass1935QueueStateGuberEvent_Metropolis(
    Moby *moby, int stateValue, int forceReset, int durationTicks,
    float stateScalar)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    void *event =
        guberEventCreateForMoby_Metropolis(moby, 0, 0, durationTicks);
    int pvarValue = *(int *)(pvars + 0x50);
    unsigned char stateByte = (unsigned char)stateValue;

    guberEventWriteBytes_Metropolis(event, &stateScalar, 4);
    guberEventWriteBytes_Metropolis(event, &forceReset, 4);
    guberEventWriteBytes_Metropolis(event, &pvarValue, 4);
    guberEventWriteBytes_Metropolis(event, &stateByte, 1);
}

/* oClass1935QueuePlayerClaimGuberEvent_Metropolis  34 instructions
 * contract : queue player index and current frame as two four-byte payload words
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : player -1 uses duration 0xfa; every real index uses duration -1
 *
 * ## RELEASE AND CLAIM EVENTS DIFFER IN DURATION BEFORE SHARING THE PAYLOAD
 */
void oClass1935QueuePlayerClaimGuberEvent_Metropolis(
    Moby *moby, int playerIndex)
{
    int durationTicks = playerIndex == -1 ? 0xFA : -1;
    void *event = guberEventCreateForMoby_Metropolis(
        moby, 1, 0, durationTicks);
    int payload[2];

    payload[0] = playerIndex;
    guberEventWriteBytes_Metropolis(event, &payload[0], 4);
    payload[1] = D_1A5F78;
    guberEventWriteBytes_Metropolis(event, &payload[1], 4);
}

/* oClass1935CreateForPlayer_Metropolis  69 instructions
 * contract : conditionally allocate/configure one 0x1935 player-linked moby
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the optional 0x1c57 scan initializes a shared height only while it
 *            is exactly 0.0; player and team indices are trusted
 *
 * ## OFFLINE CREATION REQUIRES AN INACTIVE PLAYER, ONLINE CREATION DOES NOT
 */
Moby *oClass1935CreateForPlayer_Metropolis(void *playerPointer)
{
    unsigned char *player = (unsigned char *)playerPointer;
    Moby *moby;
    unsigned char *pvars;

    if (D_242A94 == 0 && player[0x1A14] != 0)
        return 0;

    moby = (Moby *)vaMobyCreateFunc_Metropolis(0x1935, 0x80);
    if (moby == 0)
        return 0;
    pvars = (unsigned char *)moby->pVar;

    if (D_2477C0 == 0.0f) {
        unsigned char *candidate;

        for (candidate = vaBEGIN_MOBY_PTR_Metropolis;
             candidate < mobyDynamicEnd_Metropolis;
             candidate += 0x100) {
            if (((Moby *)candidate)->oClass == 0x1C57) {
                D_2477C0 = ((Moby *)candidate)->position[2] + 10.0f;
                break;
            }
        }
    }

    moby->updateDist = (char)0xFF;
    moby->drawn = 1;
    moby->modeBits |= 0x0110u;
    moby->drawDist = 0;
    moby->state = 0;
    *(unsigned int *)((unsigned char *)moby + 0x78) =
        D_2477B8[*(int *)(player + 0x2548)];
    *(void **)pvars = player;
    moby->modeBits |= 0x0041u;
    mobyRefreshTransformBoundsAndGrid_Metropolis(moby);
    return moby;
}
