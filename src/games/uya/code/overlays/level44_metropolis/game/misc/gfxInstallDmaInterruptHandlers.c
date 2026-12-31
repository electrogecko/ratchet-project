// shelf-compile-profile: g8_opt_stack_ps2eeas_g8
extern int D_00249168;
extern int D_0024916C;
extern void func_004C1C48(void);
extern void func_004C1D48(void);
extern int D_00125F70(int, void (*)(void), int);
extern void D_00126E38(int);

void gfxInstallDmaInterruptHandlers_Metropolis(void)
{
    if (D_00249168 == 0 && D_0024916C == 0)
    {
        volatile int *reg = (volatile int *)0x1000E010;
        if ((*reg & 0x20000) == 0)
        {
            *(int *)0x1000E010 = 0x20000;
        }
        D_00249168 = D_00125F70(1, func_004C1C48, 0);
        D_0024916C = D_00125F70(15, func_004C1D48, 0);
        D_00126E38(1);
    }
}
