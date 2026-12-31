extern unsigned int *D_00249150;
extern void memCopyBlock16_Metropolis(void *, void *, int);

void func_004C1498(unsigned int a0, void *src, unsigned int count)
{
    D_00249150[0] = count | 0x10000000U;
    D_00249150[1] = 0;
    D_00249150[2] = 0x01000404U;
    D_00249150[3] = a0 | (count << 16) | 0x6C000000U;
    D_00249150 += 4;
    memCopyBlock16_Metropolis(D_00249150, src, count << 4);
    D_00249150 = (unsigned int *)((char *)D_00249150 + (count << 4));
}
