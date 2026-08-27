/* Unnamed small mode-state and timer helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char D_1A4560[];
extern int D_00240578;
extern int D_0024057C;
extern int D_001A4568;
extern int D_00249204;

extern int vaFastDecTimeInt_Metropolis(int *timer);

static void funcSetModePairToMinusOneAndState6(void)
{
    *(int *)(D_1A4560 + 0x168) = -1;
    D_00240578 = 6;
    *(int *)(D_1A4560 + 0x164) = -1;
}

void func_004656F8(void)
{
    funcSetModePairToMinusOneAndState6();
}

void func_00465720(void)
{
    funcSetModePairToMinusOneAndState6();
}

void func_00465EF0(void)
{
    if ((D_0024057C & 0x40) == 0)
        D_00240578 = 4;
}

void func_00465F60(void)
{
    if (D_001A4568 != 2)
        D_00240578 = 4;
}

void func_00487C48(unsigned char *record, int value)
{
    int old = *(int *)(record + 0x568);
    *(int *)(record + 0x568) = value;
    if (value > old) {
        *(int *)(record + 0x350) = 0;
        *(int *)(record + 0x34C) = 0;
    }
}

void func_004A7578(void)
{
    if (*(int *)(D_1A4560 + 0x164) < 0) {
        *(int *)(D_1A4560 + 0x168) = 0;
        *(int *)(D_1A4560 + 0x164) = 0x20;
    }
}

int func_004C3C00(void)
{
    return vaFastDecTimeInt_Metropolis(&D_00249204);
}
