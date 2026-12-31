// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

/* Clear bit 31 while preserving the other breakpoint control bits. */
void func_0046A2A0(void)
{
    register unsigned int control __asm__("$8");
    register unsigned int mask __asm__("$9");

    __asm__ volatile ("sync.p" : : : "memory");
    __asm__ volatile ("mfbpc %0" : "=r"(control));
    mask = 0x7FFFFFFFu;
    control &= mask;
    __asm__ volatile ("mtbpc %0" : : "r"(control));
    __asm__ volatile ("sync.p" : : : "memory");
}
