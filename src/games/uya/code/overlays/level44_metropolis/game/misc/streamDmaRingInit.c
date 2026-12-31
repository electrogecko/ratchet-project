// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int D_00126260(int *);
extern int streamDmaRingReset_Metropolis(int *);

int streamDmaRingInit_Metropolis(int *ring, int source, unsigned dst, int count, int a, int b)
{
    int config[8];
    ring[0] = source;
    ring[1] = (dst & 0xfffffff) | 0x20000000;
    ring[2] = count;
    ring[6] = count * 2048;
    ring[20] = a;
    ring[21] = b;
    config[2] = 1;
    config[1] = 1;
    ring[16] = D_00126260(config);
    streamDmaRingReset_Metropolis(ring);
    *(long *)(ring + 18) = 0;
    return 1;
}
