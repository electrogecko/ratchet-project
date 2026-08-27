/* Unnamed two-instruction word getters
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern int D_001DA5C0;
extern int D_001DA5F0;
extern int D_001DA680;

int func_004A0178(const unsigned char *record)
{
    return *(const int *)(record + 0x08);
}

int func_004C5598(const unsigned char *record)
{
    return *(const int *)(record + 0x00);
}

int func_004C55A0(const unsigned char *record)
{
    return *(const int *)(record + 0x04);
}

int func_004DC048(void)
{
    return D_001DA5C0;
}

int func_004DCAD0(void)
{
    return D_001DA5F0;
}

int func_004DF518(void)
{
    return D_001DA680;
}

int func_004E1568(const unsigned char *record)
{
    return *(const int *)(record + 0x90);
}

int func_0052F420(const unsigned char *record)
{
    return *(const int *)(record + 0x2D0);
}
