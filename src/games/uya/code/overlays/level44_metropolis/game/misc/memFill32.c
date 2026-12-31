// shelf-compile-profile: g8_opt_stack_nosched12_nodelay_storeloop_ps2eeas

/* The first store is unconditional. A partial final unit is written in full. */

void memFill32_Metropolis(unsigned int *out, unsigned int value, int bytes)
{
    do {
        *out = value;
        __asm__ ("addi %0,%0,-4" : "+r"(bytes));
        __asm__ ("addi %0,%0,4" : "+r"(out));
        if (bytes <= 0)
            break;

        *out = value;
        __asm__ ("addi %0,%0,-4" : "+r"(bytes));
        __asm__ ("addi %0,%0,4" : "+r"(out));
    } while (bytes > 0);
}
