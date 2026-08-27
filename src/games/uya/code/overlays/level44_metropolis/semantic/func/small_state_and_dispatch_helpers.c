/* Unnamed small state, address, and dispatch helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int D_00249200;
extern int D_001DD974;

void func_00489130(unsigned char *record)
{
    void (*callback)(unsigned char *) =
        *(void (**)(unsigned char *))(record + 0x3C);
    callback(record);
}

int func_004A0330(int *record)
{
    record[0] = 8;
    return 1;
}

int func_004A05C8(unsigned char *record)
{
    *(int *)(record + 0x08) = 0;
    return 0;
}

void func_004C3D00(void)
{
    D_00249200 = 0;
    D_001DD974 = 0;
}

unsigned char *func_004CBA30(unsigned char *base, int index)
{
    return base + index * 0x618;
}
