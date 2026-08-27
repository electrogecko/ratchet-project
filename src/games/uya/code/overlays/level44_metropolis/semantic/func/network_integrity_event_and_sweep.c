/* Network-integrity guber-event handling and slot sweeping.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

typedef struct NetworkIntegritySlotRecord {
    int resultWord;
    int pendingToken;
    short challengeKey;
    unsigned char challengeMode;
    unsigned char pad0B;
} NetworkIntegritySlotRecord;

typedef struct NetworkIntegrityPVars {
    int challengeEventOrder;                 /* +0x00 */
    int lastChallengeTick;                   /* +0x04 */
    int challengeQueueTick;                  /* +0x08 */
    int remoteSlotIndex;                     /* +0x0c */
    int localChallengeActive;                /* +0x10 */
    int challengeQueuedTick;                 /* +0x14 */
    unsigned char reserved18[0x18];          /* +0x18 */
    int resultWords[8];                      /* +0x30 */
    unsigned char resultReceived[8];         /* +0x50 */
    NetworkIntegritySlotRecord slotRecords[8]; /* +0x58 */
} NetworkIntegrityPVars;

typedef struct NetworkIntegrityEvent {
    unsigned int header;
    int orderOrTick;
} NetworkIntegrityEvent;

typedef union NetworkIntegrityGuardBuffer {
    unsigned char byte[8];
    unsigned int word[2];
} NetworkIntegrityGuardBuffer;

extern int D_1A5E58;                         /* local network slot */
extern int D_1A5F78;                         /* current network tick */
extern int D_1A6C08;                         /* detected-cheater flag */
extern unsigned char *vaPlayerStructArray_Metropolis[8];

extern unsigned char g_integrityGuardMarker0_Metropolis; /* 0x240590 */
extern unsigned char g_trackGuardMarker_Metropolis;      /* 0x240598 */
extern unsigned char g_integrityGuardMarker2_Metropolis; /* 0x2405a0 */
extern unsigned char g_trackGuardStore_Metropolis[];     /* 0x241240 */
extern unsigned int vaGSFrame_Metropolis;                /* 0x258048 */
extern char s_This_game_has_cheaters_00247cc8[];

extern void guberEventReadBytes_Metropolis(
    void *event, void *destination, int size);
extern unsigned char networkIntegrityQueuePrimaryChallenge_Metropolis(int word);
extern unsigned char networkIntegrityQueueSecondaryChallenge_Metropolis(int word);
extern int networkIntegrityValidateSlotChallenge_Metropolis(void *slotRecord);
extern void networkIntegrityQueueChallengeResultEvent_Metropolis(
    Moby *moby, int slotIndex, int resultWord);
extern void networkIntegrityQueueFailureEvent_Metropolis(Moby *moby);
extern void func_0x0011d534(void *destination, int value, int size);
extern void func_0x001962f8(void);
extern void vaUIShowPopup_Metropolis(const char *text, int duration, int arg2);

static unsigned int decodeIntegrityGuard(
    unsigned int fieldAddress, unsigned char marker,
    NetworkIntegrityGuardBuffer *buffer)
{
    unsigned int row;
    int step;
    int byteIndex = 0;

    if (marker == 0)
        return 0;

    row = (fieldAddress - marker) & 7u;
    for (step = 0; step < 40; step += 5) {
        unsigned int lane = (row + (unsigned int)step) & 7u;

        buffer->byte[byteIndex++] =
            g_trackGuardStore_Metropolis[1 + marker + lane * 4];
    }

    buffer->word[0] ^= fieldAddress;
    buffer->word[1] ^= buffer->word[0];
    {
        unsigned int high = buffer->word[1] >> 16;

        return ~((buffer->word[1] ^ high) | high);
    }
}

static unsigned char rotateIntegrityGuardMarker(unsigned char *markerAddress)
{
    unsigned char marker = *markerAddress;

    if (marker == 0) {
        marker = (unsigned char)(g_trackGuardStore_Metropolis[0] + 1u);
        *markerAddress = marker;
        g_trackGuardStore_Metropolis[0] = marker;
    } else {
        unsigned char bodyHead = g_trackGuardStore_Metropolis[1];

        g_trackGuardStore_Metropolis[1] = marker;
        *markerAddress = bodyHead;
        marker = bodyHead;
    }
    return marker;
}

static void writeIntegrityGuard(
    unsigned int fieldAddress, unsigned char marker,
    const NetworkIntegrityGuardBuffer *buffer)
{
    unsigned int row = (fieldAddress - marker) & 7u;
    int step;
    int byteIndex = 0;

    for (step = 0; step < 40; step += 5) {
        unsigned int lane = (row + (unsigned int)step) & 7u;

        g_trackGuardStore_Metropolis[1 + marker + lane * 4] =
            buffer->byte[byteIndex++];
    }
}

static void incrementIntegrityGuard(
    unsigned int fieldAddress, unsigned char *markerAddress,
    NetworkIntegrityGuardBuffer *buffer)
{
    unsigned int decoded = decodeIntegrityGuard(
        fieldAddress, *markerAddress, buffer);
    unsigned char marker = rotateIntegrityGuardMarker(markerAddress);
    unsigned int inverted = ~(decoded + 1u);
    unsigned int duplicated =
        (inverted & 0xFFFFu) | (inverted << 16);
    unsigned int keyIndex = (fieldAddress * vaGSFrame_Metropolis) & 7u;
    unsigned int key =
        *(unsigned int *)(g_trackGuardStore_Metropolis + keyIndex * 4);

    buffer->word[0] = fieldAddress ^ key;
    buffer->word[1] = duplicated ^ key;
    writeIntegrityGuard(fieldAddress, marker, buffer);
}

static void refreshIntegrityEventGuards(void)
{
    const unsigned int field0 = 0x240590u;
    const unsigned int field1 = 0x240598u;
    const unsigned int field2 = 0x2405A0u;
    NetworkIntegrityGuardBuffer buffer;
    unsigned char marker;
    unsigned int duplicated;
    unsigned int keyIndex;
    unsigned int key;

    incrementIntegrityGuard(
        field0, &g_integrityGuardMarker0_Metropolis, &buffer);
    incrementIntegrityGuard(
        field1, &g_trackGuardMarker_Metropolis, &buffer);

    marker = rotateIntegrityGuardMarker(
        &g_integrityGuardMarker2_Metropolis);
    keyIndex = (field2 * vaGSFrame_Metropolis) & 7u;
    key = *(unsigned int *)(g_trackGuardStore_Metropolis + keyIndex * 4);

    /* Retail reuses the second guard's encoded stack buffer and clears only its
     * low byte before duplicating the remaining low halfword. */
    buffer.byte[4] = 0;
    duplicated = (buffer.word[1] & 0xFFFFu) | (buffer.word[1] << 16);
    buffer.word[0] = field2 ^ key;
    buffer.word[1] = duplicated ^ key;
    writeIntegrityGuard(field2, marker, &buffer);
}

/* networkIntegrityHandleGuberEvent  353 instructions
 * contract : consume challenge/result events or advance the integrity guards
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : event and pvar pointers are trusted; a queued-token low byte of
 *            zero suppresses remote-slot initialization despite queue mutation
 *
 * Type one records a result word and receipt bit.  Type zero queues a challenge
 * only for a remote slot, then initializes that slot record on nonzero token and
 * stamps the remote index/tick even when queueing failed.  Type two increments
 * the first two rotating guards, derives the third from the reused encoded
 * buffer, invokes the integrity check, and shows the retail popup when flagged.
 */
void networkIntegrityHandleGuberEvent_Metropolis(Moby *moby, void *eventPointer)
{
    NetworkIntegrityEvent *event = (NetworkIntegrityEvent *)eventPointer;
    NetworkIntegrityPVars *pvars = (NetworkIntegrityPVars *)moby->pVar;
    unsigned int eventType = event->header & 0x0Fu;

    if (eventType == 1) {
        int resultWord;
        unsigned int resultIndex;
        unsigned int slotIndex;

        guberEventReadBytes_Metropolis(event, &resultWord, 4);
        resultIndex = (event->header >> 10) & 7u;
        slotIndex = (event->header >> 10) & 7u;
        pvars->resultWords[resultIndex] = resultWord;
        pvars->resultReceived[slotIndex] = 1;
    } else if (eventType == 0) {
        int challengeWord;
        unsigned char challengeMode;
        unsigned int slotIndex = (event->header >> 10) & 7u;

        guberEventReadBytes_Metropolis(event, &challengeWord, 4);
        guberEventReadBytes_Metropolis(event, &challengeMode, 1);
        pvars->challengeEventOrder =
            event->orderOrTick + (int)(event->header >> 13);

        if ((int)slotIndex != D_1A5E58) {
            unsigned char token;

            if (challengeMode == 0)
                token = networkIntegrityQueuePrimaryChallenge_Metropolis(
                    challengeWord);
            else
                token = networkIntegrityQueueSecondaryChallenge_Metropolis(
                    challengeWord);

            if (token != 0) {
                NetworkIntegritySlotRecord *slot =
                    &pvars->slotRecords[slotIndex];

                func_0x0011d534(slot, 0, 0x0C);
                slot->resultWord = 0;
                slot->pendingToken = 1;
                slot->challengeKey = (short)token;
                slot->challengeMode = challengeMode;
            }
            pvars->remoteSlotIndex = (int)slotIndex;
            pvars->challengeQueueTick = D_1A5F78;
        }
    } else if (eventType == 2) {
        refreshIntegrityEventGuards();
        func_0x001962f8();
        if (D_1A6C08 != 0) {
            vaUIShowPopup_Metropolis(
                s_This_game_has_cheaters_00247cc8, 600, 0);
        }
    }
}

/* networkIntegritySweepChallengeSlots  134 instructions
 * contract : resolve the local consensus challenge and service remote results
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : each player-supplied slot index writes an unchecked byte into the
 *            eight-byte active-slot map; timeout uses a strict signed comparison
 *
 * Local completion waits only for slots represented by a player with a nonnull
 * +0x2558 owner record.  Once all active slots have replied, any mismatch queues
 * failure; an incomplete challenge also fails after queuedTick+30000.  Finishing
 * clears the local state/record.  Every pending remote record is then validated,
 * and each success queues its result event using that record's result word.
 */
void networkIntegritySweepChallengeSlots_Metropolis(Moby *moby)
{
    NetworkIntegrityPVars *pvars = (NetworkIntegrityPVars *)moby->pVar;
    int localSlot = D_1A5E58;
    int finishLocal = 0;
    int index;

    if (pvars->localChallengeActive != 0) {
        int expectedResult = 0;
        int allReceived = 1;
        int allMatch = 1;
        unsigned char activeSlots[8];
        NetworkIntegritySlotRecord *localRecord =
            &pvars->slotRecords[localSlot];

        if (localRecord->pendingToken == 0) {
            expectedResult = localRecord->resultWord;
            func_0x0011d534(activeSlots, 0, 8);

            for (index = 0; index < 8; ++index) {
                unsigned char *player = vaPlayerStructArray_Metropolis[index];

                if (player != 0) {
                    int *slotPointer = *(int **)(player + 0x2558);

                    if (slotPointer != 0)
                        activeSlots[*slotPointer] = 1;
                }
            }
        } else {
            allReceived = 0;
        }

        if (allReceived) {
            for (index = 0; index < 8; ++index) {
                if (activeSlots[index] == 0)
                    continue;
                if (pvars->resultReceived[index] == 0) {
                    allReceived = 0;
                    break;
                }
                if (pvars->resultWords[index] != expectedResult)
                    allMatch = 0;
            }

            if (allReceived) {
                finishLocal = 1;
                if (!allMatch)
                    networkIntegrityQueueFailureEvent_Metropolis(moby);
            } else if (pvars->challengeQueuedTick > 0 &&
                       pvars->challengeQueuedTick + 30000 < D_1A5F78) {
                finishLocal = 1;
                networkIntegrityQueueFailureEvent_Metropolis(moby);
            }
        }

        if (finishLocal) {
            pvars->localChallengeActive = 0;
            pvars->challengeQueuedTick = 0;
            func_0x0011d534(localRecord, 0, 0x0C);
        }
    }

    for (index = 0; index < 8; ++index) {
        NetworkIntegritySlotRecord *slot = &pvars->slotRecords[index];

        if (slot->pendingToken != 0 &&
            networkIntegrityValidateSlotChallenge_Metropolis(slot)) {
            networkIntegrityQueueChallengeResultEvent_Metropolis(
                moby, index & 0xFF, slot->resultWord);
        }
    }
}
