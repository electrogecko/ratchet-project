// shelf-compile-profile: g8_opt_stack_contactbits_ps2eeas_g8

extern int D_0025BA00[];

int func_00445E28(void)
{
    register int *contact __asm__("$1") = D_0025BA00;
    register int mask __asm__("$3");
    register int value __asm__("$2");

    /* Keep the contact address and field mask in separate EE registers. */
    __asm__ ("" : "+r"(contact));
    value = contact[7];
    mask = 96;
    __asm__ ("" : "+r"(mask));

    if (value < 0)
        return -1;
    value &= mask;
    value = (unsigned)value >> 5;
    __asm__ ("" : "+r"(value));
    return value;
}
