/* Network-integrity challenge event construction and periodic scheduling.
 * Task 13 semantic reconstruction -- not linked.
 */
#include "uya_overlay_types.h"

extern int D_1A5E58;
extern int D_1A5F78;
extern int D_1A5F7C;

extern void *guberEventCreateForMoby_Metropolis(
    Moby *moby, int eventType, int arg2, int arg3);
extern void guberEventWriteBytes_Metropolis(
    void *event, const void *source, int byteCount);
extern void guberEventRemoveQueued_Metropolis(void *event);
extern void func_0x0011d534(void *destination, int value, int size);
extern int networkIntegrityPickChallenge_Metropolis(
    int *outChallengeWord, unsigned char *outMode);
extern int randomIntMod_Metropolis(int modulus);
extern int networkIntegrityHasQueuedChallengeEvent_Metropolis(Moby *moby);

/* networkIntegrityQueueChallengeEvent  74 instructions
 * contract : reset local challenge state and queue one picked challenge event
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : event allocation and the global slot index are trusted; a failed
 *            pick removes the newly queued event rather than avoiding creation
 *
 * Clears all result/scratch/receipt arrays before picking.  On success it writes
 * the four-byte challenge word followed by its one-byte mode, initializes the
 * selected twelve-byte local slot, and stamps the active/tick fields.  The picker
 * result becomes the slot's signed-halfword challenge key; zero means failure and
 * causes removal of the event that was already created.
 */
void networkIntegrityQueueChallengeEvent_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;
    void *event = guberEventCreateForMoby_Metropolis(moby, 0, 0, 0);
    int challengeWord;
    int eventWord;
    unsigned char mode;
    unsigned char eventMode;
    int challengeKey;

    func_0x0011d534(pvars + 0x30, 0, 0x20);
    func_0x0011d534(pvars + 0x20, 0, 0x0C);
    func_0x0011d534(pvars + 0x50, 0, 0x08);
    *(int *)(pvars + 0x14) = 0;

    challengeKey = networkIntegrityPickChallenge_Metropolis(
        &challengeWord, &mode);
    if (challengeKey == 0) {
        guberEventRemoveQueued_Metropolis(event);
    } else {
        int slotIndex = D_1A5E58;
        unsigned char *slot = pvars + 0x58 + slotIndex * 0x0C;

        eventWord = challengeWord;
        guberEventWriteBytes_Metropolis(event, &eventWord, 4);
        eventMode = mode;
        guberEventWriteBytes_Metropolis(event, &eventMode, 1);

        func_0x0011d534(slot, 0, 0x0C);
        *(short *)(slot + 0x08) = (short)challengeKey;
        *(int *)(slot + 0x04) = 1;
        *(int *)(slot + 0x00) = 0;
        slot[0x0A] = mode;
        *(int *)(pvars + 0x10) = 1;
        *(int *)(pvars + 0x14) = D_1A5F78;
    }
}

/* networkIntegrityMaybeQueueChallenge  66 instructions
 * contract : probabilistically queue the local slot during its timeline window
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : the raw modulo/division schedule assumes a nonnegative global tick;
 *            signed C remainder semantics are preserved
 *
 * Runs only for non-master state-one mobies.  The participant count is clamped to
 * 1..8, each participant receives the first 5000 ticks of its 10000-tick bucket,
 * and the configured local slot must match.  A challenge also requires no active
 * local challenge, a 45000-tick cooldown, a 1-in-250 draw equal to one, and no
 * already queued type-zero event.
 */
void networkIntegrityMaybeQueueChallenge_Metropolis(Moby *moby, int masterMode)
{
    unsigned char *pvars;
    int participantCount;
    int phase;
    int bucket;
    int clampedBucket;

    if (masterMode != 0 || moby->state != 1) {
        return;
    }

    pvars = (unsigned char *)moby->pVar;
    participantCount = D_1A5F7C;
    if (participantCount > 8) {
        participantCount = 8;
    }
    if (participantCount < 1) {
        participantCount = 1;
    }

    phase = D_1A5F78 % (participantCount * 10000);
    bucket = phase / 10000;
    clampedBucket = bucket;
    if (clampedBucket > 7) {
        clampedBucket = 7;
    }
    if (clampedBucket < 0) {
        clampedBucket = 0;
    }

    if (clampedBucket != D_1A5E58 || phase % 10000 >= 5000) {
        return;
    }
    if (*(int *)(pvars + 0x10) != 0) {
        return;
    }
    if (*(int *)(pvars + 0x04) + 45000 >= D_1A5F78) {
        return;
    }
    if (randomIntMod_Metropolis(250) != 1) {
        return;
    }
    if (networkIntegrityHasQueuedChallengeEvent_Metropolis(moby)) {
        return;
    }

    networkIntegrityQueueChallengeEvent_Metropolis(moby);
}
