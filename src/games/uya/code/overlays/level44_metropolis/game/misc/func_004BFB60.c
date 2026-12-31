// shelf-compile-profile: g8_opt_stack_noczd_ps2eeas_g8
// shelf-hoist-only: D_001D9710 D_001D9704 D_001D9708 D_001D9700
extern unsigned int D_001D9710;
extern unsigned int D_001D9704;
extern unsigned int D_001D9708;
extern unsigned int D_001D9700;

unsigned int func_004BFB60(unsigned int size, unsigned int align)
{
    unsigned int aligned = (size + 0x3F) & ~0x3FU;
    unsigned int addr;
    unsigned int rem;
    if (D_001D9710 < D_001D9704)
    {
        if (D_001D9710 + aligned > D_001D9704)
        {
            D_001D9710 = D_001D9704;
        }
    }
    if (D_001D9710 >= D_001D9704)
    {
        addr = (D_001D9710 - D_001D9704) + D_001D9708;
    }
    else
    {
        addr = D_001D9710 + D_001D9700;
    }
    rem = addr % align;
    if (rem != 0)
    {
        rem = align - rem;
        addr += rem;
    }
    D_001D9710 += aligned + rem;
    return addr;
}
