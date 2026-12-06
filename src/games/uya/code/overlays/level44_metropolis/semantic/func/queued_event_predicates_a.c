extern void *guberEventFindQueuedForMoby_Metropolis(void *moby, int eventId, void *payloadFilter);

/* ammoPickupHasQueuedPickupEvent  0x3cab88, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether pickup event 0 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int ammoPickupHasQueuedPickupEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 0, 0) != 0;
}

/* ammoPickupHasQueuedResetEvent  0x3cabf8, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether reset event 1 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int ammoPickupHasQueuedResetEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 1, 0) != 0;
}

/* gatlingTurretHasQueuedDestroyedEvent  0x41a008, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether destroyed event 1 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int gatlingTurretHasQueuedDestroyedEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 1, 0) != 0;
}

/* gatlingTurretHasQueuedTargetEvent  0x419fe0, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether target event 0 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int gatlingTurretHasQueuedTargetEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 0, 0) != 0;
}

/* networkIntegrityHasQueuedChallengeEvent  0x428f68, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether challenge event 0 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int networkIntegrityHasQueuedChallengeEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 0, 0) != 0;
}

/* nodeOrTurretHasQueuedClearTargetEvent  0x4134a0, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether clear-target event 1 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int nodeOrTurretHasQueuedClearTargetEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 1, 0) != 0;
}

/* nodeOrTurretHasQueuedTargetEvent  0x413478, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether target event 0 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int nodeOrTurretHasQueuedTargetEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 0, 0) != 0;
}
