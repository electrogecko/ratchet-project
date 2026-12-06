/* Vehicle-child fixed-pool and callback-table initialization
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int vehicleChildPoolCount_Metropolis;        /* 0x246378 */
extern unsigned char vehicleChildPool_Metropolis[]; /* 0x333ec0, 16 x 0x340 */
extern unsigned char vehicleChildRegisteredCallbacks_Metropolis[]; /* 0x3372c8, 5 x 0x1c */

#define VEHICLE_CHILD_COUNT       16
#define VEHICLE_CHILD_STRIDE      0x340
#define VEHICLE_CALLBACK_COUNT    5
#define VEHICLE_CALLBACK_STRIDE   0x1C

/* vehicleChildSystemInit  46 instructions
 * contract : (void) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : descriptive names for pending-state fields follow the typed export
 *
 * ## THE SYSTEM HAS TWO UNCHECKED FIXED CAPACITIES
 *
 * Retail clears exactly 16 child records from `0x333ec0` through `0x3372bf`, then exactly five
 * seven-pointer callback records from `0x3372c8` through `0x337353`. The child count is reset to
 * zero first. Each child receives handle/slot/owner-UID sentinels, 40 health and maximum health,
 * and cleared ownership, seat, flag, vector, spring, and pending-state fields.
 *
 * The loop writes the next record's handle in a branch-likely delay slot, so the first handle is
 * seeded before the loop and every later handle only after the previous record advances. The
 * callback loop uses the same shape for each next record's first callback.
 */
void vehicleChildSystemInit_Metropolis(void)
{
    int i;

    vehicleChildPoolCount_Metropolis = 0;
    for (i = 0; i < VEHICLE_CHILD_COUNT; ++i) {
        unsigned char *child =
            vehicleChildPool_Metropolis + i * VEHICLE_CHILD_STRIDE;

        *(int *)(child + 0x000) = -1;
        *(unsigned long long *)(child + 0x270) = 0;
        *(unsigned long long *)(child + 0x278) = 0;
        *(void **)(child + 0x2D0) = 0;
        *(unsigned long long *)(child + 0x280) = 0;
        *(unsigned long long *)(child + 0x288) = 0;
        *(void **)(child + 0x2D4) = 0;
        *(void **)(child + 0x2D8) = 0;
        *(void **)(child + 0x2DC) = 0;
        *(unsigned int *)(child + 0x2F8) = 0;
        *(float *)(child + 0x308) = 40.0f;
        *(float *)(child + 0x30C) = 40.0f;
        *(float *)(child + 0x310) = 0.0f;
        *(short *)(child + 0x2FC) = -1;
        *(short *)(child + 0x304) = -1;
        *(short *)(child + 0x306) = 0;
        *(unsigned int *)(child + 0x31C) = 0;
        *(unsigned int *)(child + 0x320) = 0;
        *(unsigned int *)(child + 0x324) = 0;
    }

    for (i = 0; i < VEHICLE_CALLBACK_COUNT; ++i) {
        unsigned char *callbacks =
            vehicleChildRegisteredCallbacks_Metropolis +
            i * VEHICLE_CALLBACK_STRIDE;
        *(void **)(callbacks + 0x00) = 0;
        *(void **)(callbacks + 0x04) = 0;
        *(void **)(callbacks + 0x08) = 0;
        *(void **)(callbacks + 0x0C) = 0;
        *(void **)(callbacks + 0x10) = 0;
        *(void **)(callbacks + 0x14) = 0;
        *(void **)(callbacks + 0x18) = 0;
    }
}

/* vehicleChildRegisterCallbacks  18 instructions
 * contract : ($4=int classIndex, $5..$11=seven callback pointers) -> void
 * confidence: high
 * matchable: YES -- mechanical: no Task 24 compiler-barrier class detected; evidence: Result summary
 * risks    : callback signatures differ by slot and remain intentionally opaque here
 *
 * ## FOUR CALLBACK ARGUMENTS LIVE BEYOND GHIDRA'S SIGNATURE
 *
 * The export names only `$5..$7`; assembly stores all seven pointer lanes `$5..$11` into one
 * 0x1c-byte record. There is no signed lower-bound or five-record upper-bound check, so an invalid
 * class index writes before or after the callback table.
 */
void vehicleChildRegisterCallbacks_Metropolis(
    int classIndex, void *initCallback, void *updateCallback,
    void *syncCallback, void *substateCallback, void *manipCallbackA,
    void *manipCallbackB, void *pilotCallback)
{
    unsigned char *callbacks =
        vehicleChildRegisteredCallbacks_Metropolis +
        classIndex * VEHICLE_CALLBACK_STRIDE;

    *(void **)(callbacks + 0x00) = initCallback;
    *(void **)(callbacks + 0x04) = updateCallback;
    *(void **)(callbacks + 0x08) = syncCallback;
    *(void **)(callbacks + 0x0C) = substateCallback;
    *(void **)(callbacks + 0x10) = manipCallbackA;
    *(void **)(callbacks + 0x14) = manipCallbackB;
    *(void **)(callbacks + 0x18) = pilotCallback;
}
