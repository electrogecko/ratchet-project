// shelf-compile-profile: g8_opt_stack_eeas_loop6_keep_g8
// shelf-hoist-only: g_streamDecodeWorkQueue_Metropolis
// ProDG ee-as -g keeps the delay-slot NOP in the volatile drain loop.

extern volatile int *D_00249260;
extern void *g_streamDecodeWorkQueue_Metropolis;
extern int streamDmaRingReset_Metropolis(void *);
extern void streamDecodeWorkQueueReset_Metropolis(void *);
extern int streamDecodeThreadLoop_Metropolis(void *);
extern int streamReaderSetState_Metropolis(void *, int);

void streamDecodeThreadEntry_Metropolis(char *reader)
{
    streamDmaRingReset_Metropolis(reader + 72);
    streamDecodeWorkQueueReset_Metropolis(g_streamDecodeWorkQueue_Metropolis);
    streamDecodeThreadLoop_Metropolis(reader);
    while (D_00249260[3]) {}
    streamReaderSetState_Metropolis(reader, 3);
}
