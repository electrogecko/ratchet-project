// shelf-compile-profile: g8_opt_stack_vu0_ps2eeas
// shelf-hoist-only: D_001DCD74

extern unsigned *D_0024860C, *D_002485FC, *D_00248608;
extern int D_00248600, D_001DCD74;
extern void memFill32_Metropolis(unsigned *out, unsigned value, int bytes);

unsigned func_0046A878(int count, unsigned *storage)
{
    register unsigned *entries __asm__("$3") = storage;

    D_002485FC = entries;
    D_00248608 = entries;
    D_0024860C = entries + count;
    D_00248600 = 0;
    D_001DCD74 = 0;
    memFill32_Metropolis(entries, 0, count * 4);

    /* The next region begins on a 64-byte boundary. */
    return ((unsigned)D_0024860C + 63) & ~63U;
}
