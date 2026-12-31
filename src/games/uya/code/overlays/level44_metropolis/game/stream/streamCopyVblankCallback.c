// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: g_streamDecodeWorkQueue_Metropolis

extern int D_00241520;
extern unsigned int D_00249298[2];
extern volatile int D_002492A4, D_002492A8, D_002492AC, D_2492B0, D_002492B4;
extern volatile int D_002492B8;
extern void *g_streamDecodeWorkQueue_Metropolis;
extern int func_13AB50(int channel);
extern int func_1331A0(int mode, int flags);
extern int *streamDecodeWorkQueueGetReadyEntry_Metropolis(void *queue);
extern void streamCopyEmitUploadAndStatusTextDma_Metropolis(int addr, int flag);
extern void func_13AE38(int channel, void *list);

int streamCopyVblankCallback_Metropolis(void)
{
    int channel = func_13AB50(2);
    int *entry;
    register int count __asm__("$2");

    /* Select the field from the GS status bit or alternate it in software. */
    D_002492B4 = D_00241520 ? D_002492B4 ^ 1 : (int)((*(volatile unsigned long *)0x12001000 >> 13) & 1);
    if (D_002492A8) {
        D_002492AC++;
        D_002492B8 = func_1331A0(1, 0);
        if (!D_002492B8) {
            entry = streamDecodeWorkQueueGetReadyEntry_Metropolis(g_streamDecodeWorkQueue_Metropolis);
            if (!entry) {
                __asm__ volatile ("sync" : : : "memory");
                __asm__ volatile ("ei" : : : "memory");
                return 0;
            }
            /* A ready entry goes from 2 to 1 to 0 over two fields. */
            if (D_002492B4 == 0 && *entry == 2) {
                func_1331A0(0, 0);
                streamCopyEmitUploadAndStatusTextDma_Metropolis((D_00249298[0] & 0x0FFFFFFF) | 0x20000000, 0);
                func_13AE38(channel, (char *)entry + 64);
                count = D_002492A4;
                *entry = 1;
                D_002492A4 = count + 1;
            } else if (D_002492B4 == 1 && *entry == 1) {
                func_1331A0(0, 0);
                streamCopyEmitUploadAndStatusTextDma_Metropolis((D_00249298[1] & 0x0FFFFFFF) | 0x20000000, 0);
                func_13AE38(channel, (char *)entry + 0x13F40);
                count = D_002492A4;
                *entry = 0;
                D_002492A4 = count + 1;
                D_2492B0 = 1;
            }
        }
    }
    __asm__ volatile ("sync" : : : "memory");
    __asm__ volatile ("ei" : : : "memory");
    return 0;
}
