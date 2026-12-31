// shelf-compile-profile: g8_opt_stack_busywait_ps2eeas_g8

void fastBusyWait_Metropolis(int count)
{
    /* Six idle instructions precede every test, including the last one.
     * The EE delay slot subtracts two even on the untaken branch. */
    do {
        __asm__ volatile ("nop\n\tnop\n\tnop\n\tnop\n\tnop\n\tnop");
    } while ((count > 0) && (count -= 2, 1));
}
