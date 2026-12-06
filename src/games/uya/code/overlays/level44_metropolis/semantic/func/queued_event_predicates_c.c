extern void *guberEventFindQueuedForMoby_Metropolis(void *moby, int eventId, void *payloadFilter);

/* weaponPickupHasQueuedCleanupEvent  0x4179e0, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether cleanup event 2 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int weaponPickupHasQueuedCleanupEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 2, 0) != 0;
}

/* weaponPickupHasQueuedInitEvent  0x417800, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether init event 0 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int weaponPickupHasQueuedInitEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 0, 0) != 0;
}

/* weaponPickupHasQueuedPlayerTakeEvent  0x417a30, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether player-take event 1 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int weaponPickupHasQueuedPlayerTakeEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 1, 0) != 0;
}

/* weaponRewardHasQueuedClaimEvent  0x41c940, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether claim event 0 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int weaponRewardHasQueuedClaimEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 0, 0) != 0;
}

/* weaponRewardHasQueuedCleanupEvent  0x41c990, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether cleanup event 2 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int weaponRewardHasQueuedCleanupEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 2, 0) != 0;
}

/* weaponRewardHasQueuedMaskEvent  0x41c968, 36 bytes / 9 instructions
 * contract : (moby) -> bool; reports whether mask event 1 is queued
 * confidence: high -- direct constant-argument wrapper
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 */
int weaponRewardHasQueuedMaskEvent_Metropolis(void *moby)
{
    return guberEventFindQueuedForMoby_Metropolis(moby, 1, 0) != 0;
}
