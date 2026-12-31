extern int D_00249168;
extern int D_0024916C;
extern void func_125F90(int channel, int id);
extern void func_126DD0(int channel);

void gfxRemoveDmaInterruptHandlers_Metropolis(void)
{
    volatile unsigned int *status = (volatile unsigned int *)0x1000E010;

    if (*status & 0x20000)
        *status = 0x20000;
    func_125F90(1, D_00249168);
    func_125F90(15, D_0024916C);
    func_126DD0(1);
    D_00249168 = 0;
    D_0024916C = 0;
}
