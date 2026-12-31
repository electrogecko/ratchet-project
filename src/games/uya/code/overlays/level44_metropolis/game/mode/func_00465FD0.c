extern unsigned char D_1A4560[];
extern int D_0024057C;
extern int D_00240578;

void func_00465FD0(void)
{
    unsigned char *state = D_1A4560;

    D_0024057C &= ~4;
    if (*(int *)(state + 0x15C) == 2 && *(int *)(state + 0x164) < 0) {
        if (*(int *)(state + 0x16C)) {
            D_0024057C |= 0x40;
            D_00240578 = 22;
        } else {
            D_00240578 = 2;
        }
    }
}
