/* Scanner-blind generic queued-event predicates (Task 13, semantic reconstruction -- not linked). */

extern void *guberEventFindQueuedForMoby_Metropolis(
    void *moby, int eventId, void *payloadFilter);
extern void *guberEventFindQueued_Metropolis(
    void *object, int eventId, void *payloadFilter);

/* attachedMobyHasQueuedPlayerIndexedEffectGuberEvent_Metropolis  8 instructions
 * contract : (moby, playerIndex) -> normalized queued-event presence
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int attachedMobyHasQueuedPlayerIndexedEffectGuberEvent_Metropolis(
    void *moby, int playerIndex)
{
    return guberEventFindQueuedForMoby_Metropolis(
        moby, playerIndex, 0) != 0;
}

/* guberEventQueuedExists_Metropolis  8 instructions
 * contract : (object, eventId) -> normalized queued-event presence
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int guberEventQueuedExists_Metropolis(void *object, int eventId)
{
    return guberEventFindQueued_Metropolis(object, eventId, 0) != 0;
}
