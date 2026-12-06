/* Small fixed-kind guber event queue helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern void *guberEventCreateForMoby_Metropolis(
    void *moby, int kind, int argument, int priority);
extern void guberEventWriteBytes_Metropolis(
    void *event, const void *source, int size);

static void queueWordEvent(void *moby, int value)
{
    void *event = guberEventCreateForMoby_Metropolis(moby, 0, 0, 0xFA);
    guberEventWriteBytes_Metropolis(event, &value, 4);
}

/* ammoPickupQueuePickupEvent_Metropolis  17 instructions
 * contract : queue kind zero at priority 0xfa with a four-byte player handle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : event creation failure is forwarded unchecked to the writer
 *
 * ## QUEUES AN AMMO-PICKUP CLAIM EVENT WITH ONE WORD OF PAYLOAD
 */
void ammoPickupQueuePickupEvent_Metropolis(void *moby, int playerHandle)
{
    queueWordEvent(moby, playerHandle);
}

/* ammoPickupQueueResetEvent_Metropolis  9 instructions
 * contract : create kind-one event at priority 0xfa
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## QUEUES THE AMMO-PICKUP RESET EVENT WITHOUT A PAYLOAD
 */
void *ammoPickupQueueResetEvent_Metropolis(void *moby)
{
    return guberEventCreateForMoby_Metropolis(moby, 1, 0, 0xFA);
}

/* oClass0cbeQueueArmEvent_Metropolis  9 instructions
 * contract : create kind-zero event at priority 0xfa
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## QUEUES THE CLASS-0CBE ARM EVENT WITHOUT A PAYLOAD
 */
void *oClass0cbeQueueArmEvent_Metropolis(void *moby)
{
    return guberEventCreateForMoby_Metropolis(moby, 0, 0, 0xFA);
}

/* oClass0cbeQueuePathActivateEvent_Metropolis  9 instructions
 * contract : create kind-two event at priority 0xfa
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## QUEUES THE CLASS-0CBE PATH-ACTIVATE EVENT WITHOUT A PAYLOAD
 */
void *oClass0cbeQueuePathActivateEvent_Metropolis(void *moby)
{
    return guberEventCreateForMoby_Metropolis(moby, 2, 0, 0xFA);
}

/* nodeOrTurretQueueTargetEvent_Metropolis  17 instructions
 * contract : queue kind zero at priority 0xfa with a four-byte target handle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : event creation failure is forwarded unchecked to the writer
 *
 * ## QUEUES A NODE/TURRET TARGET-SELECTION EVENT
 */
void nodeOrTurretQueueTargetEvent_Metropolis(void *moby, int targetHandle)
{
    queueWordEvent(moby, targetHandle);
}

/* gatlingTurretQueueTargetEvent_Metropolis  17 instructions
 * contract : queue kind zero at priority 0xfa with a four-byte target handle
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : event creation failure is forwarded unchecked to the writer
 *
 * ## QUEUES A GATLING-TURRET TARGET-SELECTION EVENT
 */
void gatlingTurretQueueTargetEvent_Metropolis(void *moby, int targetHandle)
{
    queueWordEvent(moby, targetHandle);
}

/* networkIntegrityQueueFailureEvent_Metropolis  9 instructions
 * contract : create kind-two event with zero priority
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 *
 * ## QUEUES THE NETWORK-INTEGRITY FAILURE EVENT WITHOUT A PAYLOAD
 */
void *networkIntegrityQueueFailureEvent_Metropolis(void *moby)
{
    return guberEventCreateForMoby_Metropolis(moby, 2, 0, 0);
}
