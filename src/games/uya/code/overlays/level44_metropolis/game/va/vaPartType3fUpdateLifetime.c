// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern int vaFastDecTimeShort_Metropolis(short *timer);
extern void vaDeletePart_Metropolis(void *part);

void func_00492F70(unsigned char *part)
{
    if (vaFastDecTimeShort_Metropolis((short *)(part + 0xA)))
        vaDeletePart_Metropolis(part);
}
