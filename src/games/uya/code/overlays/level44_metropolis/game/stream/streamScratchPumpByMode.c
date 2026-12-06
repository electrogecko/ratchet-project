/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

extern void streamScratchPumpMode4Noop_Metropolis(void *scratch);
extern void streamScratchPumpMode2_Metropolis(void *scratch);
extern void streamScratchPumpMode3_Metropolis(void *scratch);

#define STREAM_SCRATCH_ACTIVE 0x00
#define STREAM_SCRATCH_MODE   0x04

void streamScratchPumpByMode_Metropolis(unsigned char *scratch)
{
    int mode;

    if (*(int *)(scratch + STREAM_SCRATCH_ACTIVE) == 0)
        return;

    mode = *(int *)(scratch + STREAM_SCRATCH_MODE);
    if (mode == 4) {
        streamScratchPumpMode4Noop_Metropolis(scratch);
    } else if (mode == 2) {
        streamScratchPumpMode2_Metropolis(scratch);
    } else if (mode == 3) {
        streamScratchPumpMode3_Metropolis(scratch);
    }
}
