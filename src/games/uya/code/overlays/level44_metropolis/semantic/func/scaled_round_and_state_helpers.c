/* Unnamed scaled-rounding and small state helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"
#include <math.h>

extern unsigned char D_24A040[];
extern float D_001D5A70;
extern float D_001D5A74;
extern float D_001D5A78;
extern unsigned char D_0024057C;
extern int D_00240578;

int func_00434510(const unsigned char *record)
{
    int index = *(const int *)(record + 0x94);
    return *(int *)(D_24A040 + index * 0x460 + 0x24C) == 0x1D;
}

static int funcScaledRound(int value, float scale)
{
    return (int)lrintf((float)value * scale + 0.5f);
}

int func_00451AC0(int value)
{
    return funcScaledRound(value, D_001D5A70);
}

int func_00451AF8(int value)
{
    return funcScaledRound(value, D_001D5A74);
}

int func_00451B30(int value)
{
    return funcScaledRound(value, D_001D5A78);
}

void func_004656D0(void)
{
    if ((D_0024057C & 1) == 0)
        D_00240578 = 4;
}

void func_0047C6C8(int owner, unsigned char *record)
{
    if (*(int *)(record + 0x14C) == 0) {
        *(int *)(record + 0x144) = owner;
        *(int *)(record + 0x14C) = 1;
        *(short *)(record + 0x140) = 0;
        *(short *)(record + 0x142) = 0;
        *(int *)(record + 0x148) = 0;
    }
}
