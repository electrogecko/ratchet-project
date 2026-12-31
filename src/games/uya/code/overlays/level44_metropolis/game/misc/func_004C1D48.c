// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

/* Preserve the leading trap. If execution resumes, read both DMA registers before EI. */

int func_004C1D48(void)
{
    register unsigned int control __asm__("$2");
    register unsigned int count __asm__("$3");
    register unsigned int flags __asm__("$4");
    register unsigned int words __asm__("$5");

    __asm__ volatile ("break 0,1" : : : "memory");
    __asm__ volatile (".p2align 3");
    control = 0x10000000;
    count = 0x10000000;
    /* Keep the two MMIO address calculations independent. */
    __asm__ ("" : "+r"(control), "+r"(count));
    control |= 0x9000;
    count |= 0x9030;
    flags = *(volatile unsigned int *)control;
    words = *(volatile unsigned int *)count;
    __asm__ volatile ("sync" : : "r"(flags), "r"(words) : "memory");
    __asm__ volatile ("ei" : : : "memory");
    return 0;
}
