/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

void streamDecodeWorkQueueReset_Metropolis(int *q) {
    *(volatile int *)(q + 3) = 0;
    *(volatile int *)(q + 2) = 0;
}
