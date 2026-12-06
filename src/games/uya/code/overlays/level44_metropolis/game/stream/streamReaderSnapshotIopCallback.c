/* shelf-compile-profile: opt_stack_nosplit */
typedef unsigned char u8;
extern u8 *D_0024928C;
void streamDmaRingSnapshotIopState_Metropolis(void *);

int streamReaderSnapshotIopCallback_Metropolis(void) {
    streamDmaRingSnapshotIopState_Metropolis(D_0024928C + 72);
    return 1;
}
