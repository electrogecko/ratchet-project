/* Fixed vehicle-child pool count, indexing, and lookup helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct VehicleChild VehicleChild;

extern int vehicleChildPoolCount_Metropolis;       /* 0x246378 */
extern unsigned char vehicleChildPool_Metropolis[]; /* 0x333ec0, 16 x 0x340 */

#define VEHICLE_CHILD_STRIDE 0x340
#define VEHICLE_CHILD_HANDLE 0x000
#define VEHICLE_CHILD_OWNER  0x2D0

/* vehicleGetCount  2 instructions
 * contract : (void) -> int count
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The complete body is `jr $ra` with the count load in its delay slot.
 */
int vehicleGetCount_Metropolis(void)
{
    return vehicleChildPoolCount_Metropolis;
}

/* vehicleGetByIndex  11 instructions
 * contract : (int vehicleIndex) -> VehicleChild *recordOrNull
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * ## NEGATIVE INDICES ADDRESS BEFORE THE POOL
 *
 * Retail performs only signed `vehicleIndex < count`; there is no lower-bound test. Any negative
 * index therefore passes whenever the count is nonnegative and produces
 * `0x333ec0 + index*0x340`. The 16-record physical capacity is not checked either.
 */
VehicleChild *vehicleGetByIndex_Metropolis(int vehicleIndex)
{
    if (vehicleIndex < vehicleChildPoolCount_Metropolis)
        return (VehicleChild *)(vehicleChildPool_Metropolis +
                                vehicleIndex * VEHICLE_CHILD_STRIDE);
    return 0;
}

/* vehicleChildFindByHandle  16 instructions
 * contract : (int handle) -> VehicleChild *recordOrNull
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * The count is loaded once before the loop and retained as its bound. A concurrent count change
 * does not alter this scan. Records are visited from the fixed pool base in 0x340-byte steps.
 */
VehicleChild *vehicleChildFindByHandle_Metropolis(int handle)
{
    int count = vehicleChildPoolCount_Metropolis;
    int i;

    for (i = 0; i < count; ++i) {
        unsigned char *record =
            vehicleChildPool_Metropolis + i * VEHICLE_CHILD_STRIDE;
        if (*(int *)(record + VEHICLE_CHILD_HANDLE) == handle)
            return (VehicleChild *)record;
    }
    return 0;
}

/* vehicleChildFindByOwner  16 instructions
 * contract : (Moby *owner) -> VehicleChild *recordOrNull
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : none
 *
 * This is instruction-for-instruction the owner-field sibling of the handle scan: it snapshots
 * the same count and compares the pointer at record `+0x2d0`, with no pool-capacity guard.
 */
VehicleChild *vehicleChildFindByOwner_Metropolis(Moby *owner)
{
    int count = vehicleChildPoolCount_Metropolis;
    int i;

    for (i = 0; i < count; ++i) {
        unsigned char *record =
            vehicleChildPool_Metropolis + i * VEHICLE_CHILD_STRIDE;
        if (*(Moby **)(record + VEHICLE_CHILD_OWNER) == owner)
            return (VehicleChild *)record;
    }
    return 0;
}
