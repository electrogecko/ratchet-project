// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

/* Poll the DMA start bit. Preserve three idle cycles after each MMIO read. */

void gfxWaitTerrainCompactionDma_Metropolis(volatile unsigned int *anchor)
{
    register volatile unsigned int *base __asm__("$4") = anchor;
    register unsigned int busy __asm__("$1");

    do {
        __asm__ volatile ("lw %0,-11264(%1)" : "=r"(busy) : "r"(base) : "memory");
        __asm__ volatile ("nop\n\tnop\n\tnop" : "+r"(busy));
        busy &= 0x100;
        __asm__ (".p2align 3" : "+r"(busy));
    } while (busy);
}
