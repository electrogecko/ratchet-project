// shelf-compile-profile: g8_opt_stack_eeas_loop6_g8
extern unsigned char D_00247E80[];
extern unsigned char D_003974C0[];
extern void memClearBlock16_Metropolis(void *dst, int size);

void levelClearRuntimeBss_Metropolis(void)
{
    if ((((unsigned int)(D_003974C0 - D_00247E80) & 0xF) == 0) && (((unsigned int)D_00247E80 & 0xF) == 0))
    {
        memClearBlock16_Metropolis(D_00247E80, (int)(D_003974C0 - D_00247E80));
    }
    else
    {
        int i;
        for (i = 0; i < (int)(D_003974C0 - D_00247E80); i++)
        {
            D_00247E80[i] = 0;
        }
    }
}
