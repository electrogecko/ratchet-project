// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern int streamLockAcquire(int);
extern void streamLockRelease(int);

void streamDmaRingAlignProducedToSector_Metropolis(int *ring)
{
    streamLockAcquire(ring[16]);
    ring[5] = ((ring[5] + 2047) / 2048) * 2048;
    streamLockRelease(ring[16]);
}
