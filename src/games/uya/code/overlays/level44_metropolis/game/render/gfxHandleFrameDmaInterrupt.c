// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
// shelf-hoist-only: g_gfxFrameDmaBusyMask_Metropolis

extern volatile int g_gfxFrameDmaBusyMask_Metropolis;

int func_004C1C48(void)
{
    volatile unsigned int *control = (volatile unsigned int *)0x10009000;
    volatile unsigned int *count = (volatile unsigned int *)0x10009030;
    unsigned int status = *control;
    unsigned int tag = status & 0x03FF0000;

    if (*count && (status & 12)) {
        if ((status & 0x70000000) == 0x70000000) {
            g_gfxFrameDmaBusyMask_Metropolis &= ~31;
        } else {
            if (tag & 0x02000000) {
                switch (tag) {
                case 0x02010000: g_gfxFrameDmaBusyMask_Metropolis &= ~2; break;
                case 0x02020000: g_gfxFrameDmaBusyMask_Metropolis &= ~4; break;
                case 0x02040000: g_gfxFrameDmaBusyMask_Metropolis &= ~8; break;
                case 0x02080000: g_gfxFrameDmaBusyMask_Metropolis &= ~16; break;
                }
            }
            {
                register volatile unsigned int *dest __asm__("$2") = control;
                register unsigned int value __asm__("$3") = status | 0x100;

                /* Keep the control address and new value in separate registers. */
                __asm__ ("" : : "r"(dest), "r"(value));
                *dest = value;
            }
        }
    }
    __asm__ volatile ("sync\n\tei" ::: "memory");
    return 0;
}
