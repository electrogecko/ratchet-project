/* Gatling-turret target, event, and collision helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *vaBEGIN_MOBY_PTR_Metropolis;              /* 0x2485dc */
extern unsigned char *D_34F4EC;                                 /* 0x34f4ec */
extern Moby *D_25BA18;                                          /* 0x25ba18 */

extern void mobySetStateAndRememberPrevious_Metropolis(
    void *moby, int state, int previousState);
extern int gatlingTurretIsLinkedControlMoby_Metropolis(void *moby);
extern void *vehicleChildFindByHandle_Metropolis(int handle);
extern void *vaGuberGetObjectByUID_Metropolis(int uid);
extern void *guberEventCreateForMoby_Metropolis(
    void *moby, int type, int arg2, int priority);
extern void *guberEventFindQueuedForMoby_Metropolis(
    void *moby, int type, int mode);
extern void guberEventWriteBytes_Metropolis(
    void *event, const void *source, int size);
extern void guberEventReadBytes_Metropolis(
    void *event, void *destination, int size);
extern void guberEventRemoveQueued_Metropolis(void *event);
extern int vaCollLineFix_Metropolis(
    const void *start, const void *end, int flags, void *ignoreMoby,
    void *hitOutput);

/* gatlingTurretBaseCollisionPartUpdate_Metropolis  16 instructions
 * contract : initialize state/mode bits once, with optional collision-base bit
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : pvar word zero alone selects whether mode bit 0x8000 is set
 *
 * ## STATE ZERO LATCHES MODE BIT ONE AND NEVER REVISITS THE PVAR TEST
 */
void gatlingTurretBaseCollisionPartUpdate_Metropolis(Moby *moby)
{
    if (moby->state == 0) {
        unsigned short mode = moby->modeBits;

        if (*(int *)moby->pVar != 0) {
            moby->modeBits = mode | 0x8000u;
            mode = moby->modeBits;
        }
        moby->state = 1;
        moby->modeBits = mode | 1u;
    }
}

/* gatlingTurretClearTargetSuppression_Metropolis  18 instructions
 * contract : clear suppression and move active/alternate-active states to two
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : no state transition occurs when +0x2a0 was already zero
 *
 * ## CLEARING THE WORD, NOT THE CURRENT STATE ALONE, GATES THE TRANSITION
 */
void gatlingTurretClearTargetSuppression_Metropolis(Moby *moby)
{
    unsigned char *pvars = (unsigned char *)moby->pVar;

    if (*(int *)(pvars + 0x2A0) != 0) {
        *(int *)(pvars + 0x2A0) = 0;
        if (*(unsigned char *)((unsigned char *)moby + 0x20) == 1 ||
            *(unsigned char *)((unsigned char *)moby + 0x20) == 4)
            mobySetStateAndRememberPrevious_Metropolis(moby, 2, -1);
    }
}

/* gatlingTurretGetLinkedControlTeamValue_Metropolis  32 instructions
 * contract : resolve a valid linked control and return its player's +0x88 value
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : valid indices, linked pvars, player index, and global table are
 *            trusted after the class predicate succeeds
 *
 * ## THE LINK INDEX IS RELOADED AFTER VALIDATION RATHER THAN CACHED
 */
int gatlingTurretGetLinkedControlTeamValue_Metropolis(void *pvarsPointer)
{
    unsigned char *pvars = (unsigned char *)pvarsPointer;
    int linkedIndex = *(int *)(pvars + 0x238);
    unsigned char *linked;
    int playerIndex;

    if (linkedIndex < 0)
        return -1;
    linked = vaBEGIN_MOBY_PTR_Metropolis + linkedIndex * 0x100;
    if (!gatlingTurretIsLinkedControlMoby_Metropolis(linked))
        return -1;

    linkedIndex = *(int *)(pvars + 0x238);
    linked = vaBEGIN_MOBY_PTR_Metropolis + linkedIndex * 0x100;
    playerIndex = *(int *)((unsigned char *)((Moby *)linked)->pVar + 0x1C);
    return *(int *)(D_34F4EC + 0x88 + playerIndex * 4);
}

/* gatlingTurretTargetLineBlocked_Metropolis  31 instructions
 * contract : line-test copied endpoints, exempt three collision oClasses
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : Ghidra drops both the integer return and hidden t0 fifth argument;
 *            retail copies each endpoint with an EE lq/sq pair
 *
 * ## THREE CONTROL-NODE CLASSES ARE TRANSPARENT TO THE TURRET TRACE
 */
int gatlingTurretTargetLineBlocked_Metropolis(
    const unsigned int *start, const unsigned int *end, void *ignoreMoby)
{
    unsigned int startCopy[4];
    unsigned int endCopy[4];
    int result;
    int component;

    for (component = 0; component < 4; ++component) {
        startCopy[component] = start[component];
        endCopy[component] = end[component];
    }
    result = vaCollLineFix_Metropolis(
        startCopy, endCopy, 0x12, ignoreMoby, 0);
    if (result != 0 && D_25BA18 != 0) {
        int oClass = D_25BA18->oClass;

        if (oClass == 0x107C || oClass == 0x107E || oClass == 0x10C2)
            return 0;
    }
    return result;
}

/* gatlingTurretResolveTargetUidOrHandle_Metropolis  26 instructions
 * contract : resolve family-three handles or generic guber UIDs to a moby
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : family-three lookup is dereferenced without a null check; the
 *            generic object callback is reached through object +0x14, slot +0x10
 *
 * ## UID FAMILY THREE BYPASSES THE GUBER OBJECT LOOKUP ENTIRELY
 */
Moby *gatlingTurretResolveTargetUidOrHandle_Metropolis(int targetUidOrHandle)
{
    if (((unsigned int)targetUidOrHandle >> 24 & 0x0Fu) == 3u) {
        unsigned char *child =
            (unsigned char *)vehicleChildFindByHandle_Metropolis(
                targetUidOrHandle);

        return *(Moby **)(child + 0x2D0);
    } else {
        unsigned char *object =
            (unsigned char *)vaGuberGetObjectByUID_Metropolis(
                targetUidOrHandle);

        if (object != 0) {
            void **vtable = *(void ***)(object + 0x14);
            Moby *(*getMoby)(void *) =
                (Moby *(*)(void *))vtable[0x10 / 4];

            return getMoby(object);
        }
    }
    return 0;
}

/* gatlingTurretReadPendingDamageEvent_Metropolis  26 instructions
 * contract : consume queued type-two payload into damage and eight contribution bytes
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : a missing event returns exact float zero and leaves contribution bytes untouched
 *
 * ## THE EVENT CURSOR IS RESET BEFORE BOTH SEQUENTIAL READS
 */
float gatlingTurretReadPendingDamageEvent_Metropolis(
    Moby *moby, void *contributionBytes)
{
    float damage = 0.0f;
    unsigned char *event = (unsigned char *)
        guberEventFindQueuedForMoby_Metropolis(moby, 2, 1);

    if (event != 0) {
        event[0x54] = 0;
        guberEventReadBytes_Metropolis(event, &damage, 4);
        guberEventReadBytes_Metropolis(event, contributionBytes, 8);
    }
    return damage;
}

/* nodeOrTurretQueueClearTargetEvent_Metropolis  24 instructions
 * contract : queue type one, then remove an active queued type-two event
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : creation failure is unchecked and its result is intentionally ignored
 *
 * ## EVENT +0X55, NOT EVENT EXISTENCE ALONE, AUTHORIZES REMOVAL
 */
void nodeOrTurretQueueClearTargetEvent_Metropolis(Moby *moby)
{
    unsigned char *event;

    guberEventCreateForMoby_Metropolis(moby, 1, 0, 0xFA);
    event = (unsigned char *)
        guberEventFindQueuedForMoby_Metropolis(moby, 2, 0);
    if (event != 0 && event[0x55] != 0)
        guberEventRemoveQueued_Metropolis(event);
}

/* gatlingTurretQueueDestroyedEvent_Metropolis  31 instructions
 * contract : queue eight contribution bytes, then remove active type-two event
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : creation failure is unchecked before the payload write
 *
 * ## DESTROYED AND CLEAR-TARGET SHARE THE SAME CONDITIONAL QUEUE REMOVAL
 */
void gatlingTurretQueueDestroyedEvent_Metropolis(
    Moby *moby, const void *contributionBytes)
{
    void *created =
        guberEventCreateForMoby_Metropolis(moby, 1, 0, 0xFA);
    unsigned char *queued;

    guberEventWriteBytes_Metropolis(created, contributionBytes, 8);
    queued = (unsigned char *)
        guberEventFindQueuedForMoby_Metropolis(moby, 2, 0);
    if (queued != 0 && queued[0x55] != 0)
        guberEventRemoveQueued_Metropolis(queued);
}
