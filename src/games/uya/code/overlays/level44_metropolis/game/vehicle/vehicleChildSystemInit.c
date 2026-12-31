// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
// shelf-hoist-only: vehicleChildPoolCount_Metropolis

#include "metropolis_quadword.h"

extern int vehicleChildPoolCount_Metropolis;
extern unsigned char vehicleChildPool_Metropolis[];
extern unsigned char vehicleChildRegisteredCallbacks_Metropolis[];

#define VEHICLE_CHILD_COUNT       16
#define VEHICLE_CHILD_STRIDE      0x340
#define VEHICLE_CALLBACK_COUNT    5
#define VEHICLE_CALLBACK_STRIDE   0x1C

void vehicleChildSystemInit_Metropolis(void)
{
    int i;

    vehicleChildPoolCount_Metropolis = 0;
    for (i = 0; i < VEHICLE_CHILD_COUNT; ++i) {
        unsigned char *child =
            vehicleChildPool_Metropolis + i * VEHICLE_CHILD_STRIDE;

        *(unsigned int *)(child + 0x000) = 0xFFFFFFFFU;
        clearQuadword(child + 0x270);
        *(void **)(child + 0x2D0) = 0;
        clearQuadword(child + 0x280);
        *(void **)(child + 0x2D4) = 0;
        *(void **)(child + 0x2D8) = 0;
        *(void **)(child + 0x2DC) = 0;
        *(unsigned int *)(child + 0x2F8) = 0;
        *(float *)(child + 0x308) = 40.0f;
        *(float *)(child + 0x30C) = 40.0f;
        *(float *)(child + 0x310) = 0.0f;
        *(short *)(child + 0x2FC) = -1;
        *(short *)(child + 0x304) = -1;
        *(unsigned int *)(child + 0x31C) = 0;
        *(unsigned int *)(child + 0x320) = 0;
        *(unsigned int *)(child + 0x324) = 0;
        *(short *)(child + 0x306) = 0;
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
