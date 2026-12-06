/* shelf-compile-profile: shared */
#include "uya_overlay_types.h"

extern void streamCopyYieldThread_Metropolis(void);
extern void streamDmaRingPumpToIop_Metropolis(void *ring);

int streamReaderPumpIopDmaCallback_Metropolis(void)
{
    char *reader;
    streamCopyYieldThread_Metropolis();
    reader = *(char **)0x24928C;
    streamDmaRingPumpToIop_Metropolis(reader + 0x48);
    return 1;
}
