extern unsigned int *D_00249150;
extern char D_001A4250[], D_00241330[];
extern void memCopy_Metropolis(void *, void *, int);

void func_004C1848(void)
{
    D_00249150[0] = 0x30000009U;
    D_00249150[1] = (unsigned int)D_001A4250;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000009U;
    D_00249150 += 4;
    D_00249150[0] = 0x10000003U;
    D_00249150[1] = 0;
    D_00249150[2] = 0;
    D_00249150[3] = 0x50000003U;
    D_00249150 += 4;
    memCopy_Metropolis(D_00249150, D_00241330, 0x30);
    D_00249150 = (unsigned int *)((char *)D_00249150 + 0x30);
}
