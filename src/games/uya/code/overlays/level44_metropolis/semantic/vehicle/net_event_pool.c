/* Vehicle-weapon network-event pool and active-list primitives
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct VehicleWeaponNetEvent VehicleWeaponNetEvent;

extern unsigned char vehicleWeaponNetEventPool_Metropolis[]; /* 0x34dd00, 50 x 0x70 */
extern unsigned char *vehicleWeaponNetEventFreeList_Metropolis;   /* 0x2495f8 */
extern unsigned char *vehicleWeaponNetEventActiveList_Metropolis; /* 0x2495fc */

#define VEHICLE_NET_EVENT_COUNT  50
#define VEHICLE_NET_EVENT_STRIDE 0x70
#define EVENT_PREV                0x20
#define EVENT_NEXT                0x24
#define EVENT_SPAWNED_MOBY        0x28
#define EVENT_SOURCE_MOBY         0x2C
#define EVENT_SOURCE_AUX          0x30
#define EVENT_SOURCE_PLAYER       0x4C
#define EVENT_NET_ID              0x58

/* vehicleWeaponNetEventInitPool  36 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : meanings of several cleared pointer fields follow later consumers
 *
 * ## FIFTY RECORDS FORM A DOUBLY LINKED FREE LIST
 *
 * Retail walks exactly 0x32 records at 0x70-byte stride, clears eight payload/pointer words,
 * and writes both neighbor links. The first previous link and last next link are null. It then
 * clears the active head and publishes record zero as the free head. There is no separate
 * capacity word.
 */
void vehicleWeaponNetEventInitPool_Metropolis(void)
{
    int i;

    for (i = 0; i < VEHICLE_NET_EVENT_COUNT; ++i) {
        unsigned char *event =
            vehicleWeaponNetEventPool_Metropolis + i * VEHICLE_NET_EVENT_STRIDE;

        *(void **)(event + EVENT_SPAWNED_MOBY) = 0;
        *(void **)(event + EVENT_SOURCE_PLAYER) = 0;
        *(void **)(event + 0x40) = 0;
        *(void **)(event + 0x44) = 0;
        *(void **)(event + 0x48) = 0;
        *(void **)(event + EVENT_SOURCE_MOBY) = 0;
        *(unsigned int *)(event + EVENT_SOURCE_AUX) = 0;
        *(unsigned int *)(event + 0x60) = 0;

        *(unsigned char **)(event + EVENT_PREV) =
            i == 0 ? 0 : event - VEHICLE_NET_EVENT_STRIDE;
        *(unsigned char **)(event + EVENT_NEXT) =
            i == VEHICLE_NET_EVENT_COUNT - 1 ?
                0 : event + VEHICLE_NET_EVENT_STRIDE;
    }

    vehicleWeaponNetEventActiveList_Metropolis = 0;
    vehicleWeaponNetEventFreeList_Metropolis = vehicleWeaponNetEventPool_Metropolis;
}

/* vehicleWeaponNetEventAlloc  21 instructions
 * contract : (void) -> VehicleWeaponNetEvent *eventOrNull
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## THE LAST FREE RECORD IS NEVER ALLOCATED
 *
 * Allocation fails not only when the free head is null, but also when `freeHead->next` is null.
 * Thus the 50-record pool intentionally retains one free-list sentinel and permits at most 49
 * active events. A successful allocation removes the head, clears both new-head previous and
 * allocated-record previous, then prepends the record to the active list.
 */
VehicleWeaponNetEvent *vehicleWeaponNetEventAlloc_Metropolis(void)
{
    unsigned char *event = vehicleWeaponNetEventFreeList_Metropolis;
    unsigned char *nextFree;
    unsigned char *active;

    if (event == 0)
        return 0;
    nextFree = *(unsigned char **)(event + EVENT_NEXT);
    if (nextFree == 0)
        return 0;

    vehicleWeaponNetEventFreeList_Metropolis = nextFree;
    *(unsigned char **)(nextFree + EVENT_PREV) = 0;
    *(unsigned char **)(event + EVENT_PREV) = 0;
    active = vehicleWeaponNetEventActiveList_Metropolis;
    *(unsigned char **)(event + EVENT_NEXT) = active;
    if (active != 0)
        *(unsigned char **)(active + EVENT_PREV) = event;
    vehicleWeaponNetEventActiveList_Metropolis = event;
    return (VehicleWeaponNetEvent *)event;
}

/* vehicleWeaponNetEventFree  30 instructions
 * contract : (VehicleWeaponNetEvent *event) -> VehicleWeaponNetEvent *nextActive
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Returns the event's active-list successor captured before any relinking, allowing callers to
 * delete while iterating. Spawned moby `+0x28` is conditionally cleared; source moby `+0x2c`
 * and word `+0x30` are always cleared. Retail repairs both active neighbors and the active head,
 * then prepends the event to the free list.
 *
 * Free-list insertion has no null check before writing `oldFreeHead->prev`. The allocator's
 * reserved final node makes that safe under the initialized invariant. Assembly also reloads the
 * active head on the next-nonnull path and reloads the free head when removing the active head;
 * those duplicate global reads are compiler-order artefacts required by a future byte match.
 */
VehicleWeaponNetEvent *vehicleWeaponNetEventFree_Metropolis(
    VehicleWeaponNetEvent *eventPtr)
{
    unsigned char *event = (unsigned char *)eventPtr;
    unsigned char *nextActive = *(unsigned char **)(event + EVENT_NEXT);
    unsigned char *previous = *(unsigned char **)(event + EVENT_PREV);
    unsigned char *oldFreeHead;

    if (*(void **)(event + EVENT_SPAWNED_MOBY) != 0)
        *(void **)(event + EVENT_SPAWNED_MOBY) = 0;
    *(void **)(event + EVENT_SOURCE_MOBY) = 0;
    *(unsigned int *)(event + EVENT_SOURCE_AUX) = 0;

    if (previous != 0)
        *(unsigned char **)(previous + EVENT_NEXT) = nextActive;
    if (nextActive != 0)
        *(unsigned char **)(nextActive + EVENT_PREV) = previous;
    if (vehicleWeaponNetEventActiveList_Metropolis == event)
        vehicleWeaponNetEventActiveList_Metropolis = nextActive;

    oldFreeHead = vehicleWeaponNetEventFreeList_Metropolis;
    *(unsigned char **)(oldFreeHead + EVENT_PREV) = event;
    *(unsigned char **)(event + EVENT_NEXT) = oldFreeHead;
    *(unsigned char **)(event + EVENT_PREV) = 0;
    vehicleWeaponNetEventFreeList_Metropolis = event;
    return (VehicleWeaponNetEvent *)nextActive;
}

/* vehicleWeaponNetEventFindByNetId  14 instructions
 * contract : (int netEventId) -> VehicleWeaponNetEvent *eventOrNull
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * Walks the active list from its head and compares word `+0x58`. The branch-likely which advances
 * to `+0x24` annuls that load on a match; there is no list-length or cycle guard.
 */
VehicleWeaponNetEvent *vehicleWeaponNetEventFindByNetId_Metropolis(int netEventId)
{
    unsigned char *event = vehicleWeaponNetEventActiveList_Metropolis;

    while (event != 0) {
        if (*(int *)(event + EVENT_NET_ID) == netEventId)
            return (VehicleWeaponNetEvent *)event;
        event = *(unsigned char **)(event + EVENT_NEXT);
    }
    return 0;
}
