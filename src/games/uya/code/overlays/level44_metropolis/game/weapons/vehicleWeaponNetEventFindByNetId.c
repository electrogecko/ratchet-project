/* shelf-compile-profile: opt_stack */
/* Subsystem: weapons | Shelf: vehicleWeaponNetEventFindByNetId */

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

