extern unsigned char D_1A4560[];
extern int D_0024057C;
extern int D_00240578;

void func_00465748(void)
{
    unsigned char *state = D_1A4560;

    D_0024057C &= ~0x20;
    if (*(int *)(state + 8) == 2) {
        if (!*(int *)(state + 0x14)) {
            D_00240578 = 7;
        } else if (*(int *)(state + 0x10)) {
            *(int *)(state + 0x10) = 0;
            D_00240578 = 11;
        } else {
            D_00240578 = 11;
        }
    }
}
