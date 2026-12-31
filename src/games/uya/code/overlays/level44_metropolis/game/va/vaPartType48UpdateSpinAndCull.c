// shelf-compile-profile: g8_opt_stack_eeas_loop6_g0

extern void vaDeletePart_Metropolis(void *part);

void func_00493F70(unsigned char *part)
{
    part[8] += part[0x38];
    if (*(float *)(part + 0xC) <= 0.0f) {
        *(float *)(part + 0xC) = 0.0f;
        vaDeletePart_Metropolis(part);
    }
}
