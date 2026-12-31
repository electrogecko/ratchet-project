// shelf-compile-profile: g8_opt_stack_eeas_loop6_keep_g8

#include "metropolis_stream_dma_ring.h"

extern void streamWriteDmaChannel1Control_Metropolis(u32 value);
extern void streamWriteDmaChannel0Control_Metropolis(u32 value);

#define READ_REG(addr) (*(volatile u32 *)(addr))

int streamDmaRingSnapshotIopState_Metropolis(Ring *ring)
{
    u32 status;

    func_1262A0(ring->semaphore);
    ring->active = 0;
    streamWriteDmaChannel1Control_Metropolis(5);
    ring->dma1Addr = READ_REG(0x1000B410);
    ring->dma1Tag = READ_REG(0x1000B430);
    ring->dma1Count = READ_REG(0x1000B420);
    ring->dma1Control = READ_REG(0x1000B400);
    status = READ_REG(0x10002010);
    while (status & 0xF0)
        status = READ_REG(0x10002010);
    streamWriteDmaChannel0Control_Metropolis(0);
    ring->dma0Addr = READ_REG(0x1000B010);
    ring->dma0Count = READ_REG(0x1000B020);
    ring->dma0Control = READ_REG(0x1000B000);
    ring->ipuBits = READ_REG(0x10002020);
    ring->ipuControl = READ_REG(0x10002010);
    func_126280(ring->semaphore);
    return 1;
}
