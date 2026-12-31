// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

/* Update the data address and mask between synchronized control writes. */
void func_0046A2C8(unsigned int address, unsigned int addressMask)
{
    register unsigned int control __asm__("$8");
    register unsigned int mask __asm__("$9");

    __asm__ volatile ("sync" : : : "memory");
    __asm__ volatile ("mfbpc %0" : "=r"(control));
    mask = 0x0FC27FF8u;
    control &= mask;
    __asm__ volatile ("mtbpc %0" : : "r"(control));
    __asm__ volatile ("sync.p" : : : "memory");

    __asm__ volatile ("mtdab %0" : : "r"(address));
    __asm__ volatile ("mtdabm %0" : : "r"(addressMask));
    mask = 0x20380000u;
    control |= mask;
    __asm__ volatile ("mtbpc %0" : : "r"(control));
    __asm__ volatile ("sync.p" : : : "memory");
}
