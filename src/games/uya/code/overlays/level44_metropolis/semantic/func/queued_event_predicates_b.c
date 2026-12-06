extern void *guberEventFindQueuedForMoby_Metropolis(void *moby, int eventId, void *payloadFilter);

/* oClass0cbeHasQueuedArmEvent  0x3ea978, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether arm event 0 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int oClass0cbeHasQueuedArmEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 0, 0) != 0;
}

/* oClass0cbeHasQueuedPathActivateEvent  0x3eaa78, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether path-activate event 2 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int oClass0cbeHasQueuedPathActivateEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 2, 0) != 0;
}

/* oClass0cbeHasQueuedTeamChoiceEvent  0x3ea9c8, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether team-choice event 1 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int oClass0cbeHasQueuedTeamChoiceEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 1, 0) != 0;
}

/* oClass1935HasQueuedPlayerClaimGuberEvent  0x410848, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether player-claim event 1 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int oClass1935HasQueuedPlayerClaimGuberEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 1, 0) != 0;
}

/* teamControlHasQueuedTeamEvent  0x412440, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether team event 0 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int teamControlHasQueuedTeamEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 0, 0) != 0;
}

/* teamDamageObjectiveHasQueuedDestroyedEvent  0x426300, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether destroyed event 0 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int teamDamageObjectiveHasQueuedDestroyedEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 0, 0) != 0;
}

/* vaFlagHasQueuedDropPositionEvent  0x424f70, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether drop-position event 2 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int vaFlagHasQueuedDropPositionEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 2, 0) != 0;
}

/* vaFlagHasQueuedPickupEvent  0x424e68, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether pickup event 0 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int vaFlagHasQueuedPickupEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 0, 0) != 0;
}

/* vaFlagHasQueuedReturnEvent  0x424ed8, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether return event 1 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int vaFlagHasQueuedReturnEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 1, 0) != 0;
}
