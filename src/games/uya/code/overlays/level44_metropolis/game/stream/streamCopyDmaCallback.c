// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: g_streamDecodeWorkQueue_Metropolis

typedef struct StreamDecodeWorkQueue StreamDecodeWorkQueue;
extern StreamDecodeWorkQueue *g_streamDecodeWorkQueue_Metropolis;
extern void streamDecodeWorkQueueConsumeReady_Metropolis(StreamDecodeWorkQueue *queue);
extern volatile int D_2492B0;

int streamCopyDmaCallback_Metropolis(void)
{
    if (D_2492B0) {
        streamDecodeWorkQueueConsumeReady_Metropolis(g_streamDecodeWorkQueue_Metropolis);
        D_2492B0 = 0;
    }
    /* Both paths synchronize before re-enabling interrupts. */
    __asm__ volatile ("sync" : : : "memory");
    __asm__ volatile ("ei" : : : "memory");
    return 0;
}
