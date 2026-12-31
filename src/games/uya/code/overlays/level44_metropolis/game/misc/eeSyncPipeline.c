// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

/* Synchronize the EE pipeline. */
void func_0046A290(void)
{
    __asm__ volatile ("sync.p" : : : "memory");
}
