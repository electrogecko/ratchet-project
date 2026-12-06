/* Unnamed numeric series, lookup, and mode helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char D_249A80[];
extern int D_001A4568;
extern int D_001D4CEC;
extern int D_001D4CE8;
extern int D_00240578;

float func_003E7CB0(int count, float baseStep, float deltaStep)
{
    int pairProduct = (count - 1) * count;
    float linear = (float)count * baseStep;
    float quadratic = (float)pairProduct * deltaStep * 0.5f;
    return linear + quadratic;
}

int func_00438E68(int column, const unsigned char *recordOrNull)
{
    int group;
    int offset;
    if (recordOrNull == 0)
        return 0;
    group = recordOrNull[0x54C] * 4 + recordOrNull[0x557];
    offset = group * 0x80 + column * 0x10;
    return D_249A80[offset] != 0;
}

void func_00465920(void)
{
    if (D_001A4568 != 2) {
        D_001D4CE8 = 4;
        return;
    }
    if ((D_001D4CEC & 0x806) != 0)
        D_00240578 = 12;
}

void func_00465BA8(void)
{
    if (D_001A4568 != 2) {
        D_001D4CE8 = 4;
        return;
    }
    if ((D_001D4CEC & 0x12) != 0)
        D_00240578 = 15;
}
