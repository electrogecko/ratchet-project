// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

/* Read the second EE performance counter without resetting it. */
unsigned int func_0046A280(void)
{
    unsigned int count;

    __asm__ volatile ("mfpc %0,1" : "=r"(count));
    return count;
}
