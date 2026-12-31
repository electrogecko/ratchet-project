// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

/* Read the first EE performance counter without resetting it. */
unsigned int func_0046A270(void)
{
    unsigned int count;

    __asm__ volatile ("mfpc %0,0" : "=r"(count));
    return count;
}
