// shelf-compile-profile: g8_opt_stack_contactbits_ps2eeas_g8

extern int D_0025BA00[];

int vaCollHotspot_Metropolis(void)
{
    register int *contact __asm__("$1") = D_0025BA00;
    int mask;
    int value;

    /* Keep the contact address and field mask in separate EE registers. */
    __asm__ ("" : "+r"(contact));
    value = contact[7];
    mask = 31;
    __asm__ ("" : "+r"(mask));

    if (value < 0)
        goto missing;
    value &= mask;
    /* All five bits set is the missing hotspot marker. */
    if (value == mask)
        goto missing;
    __asm__ ("" : "+r"(value));
    return value;

missing:
    return -1;
}
