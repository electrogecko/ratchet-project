// shelf-compile-profile: g8_opt_stack_ps2eeas_g8

extern char *D_00248370, *D_00248374;
extern void hudScratchInitAllocator_Metropolis(void);

void *hudScratchAllocAligned_Metropolis(int size)
{
    register char *p __asm__("$2");

    if (!D_00248370)
        hudScratchInitAllocator_Metropolis();

    /* Retail tests the raw size before rounding the cursor advance. */
    if (D_00248374 - D_00248370 >= size) {
        char *old = D_00248370;

        size = (size + 15) & ~15U;
        D_00248370 += size;
        p = old;
        __asm__("" : : : "memory");
    } else {
        p = 0;
        __asm__("" : : : "memory");
    }
    return p;
}
