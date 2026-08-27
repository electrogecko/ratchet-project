/* Unnamed range predicate and global float scalers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern float D_001D5A74;
extern float D_001D5A78;
extern float D_001D5A7C;
extern float D_001D5A80;

int func_004174E8(const unsigned char *record)
{
    return (unsigned int)(*(const unsigned short *)(record + 0xAA) - 0x1ABA) < 8;
}

float func_00451AE8(float value)
{
    return D_001D5A74 * value;
}

float func_00451B20(float value)
{
    return D_001D5A78 * value;
}

float func_00451B58(float value)
{
    return D_001D5A7C * value;
}

float func_00451B68(float value)
{
    return D_001D5A80 * value;
}
