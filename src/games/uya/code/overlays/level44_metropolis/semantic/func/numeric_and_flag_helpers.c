/* Unnamed numeric conversion and byte-flag helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

float func_003E7CF0(int sampleCount, float span)
{
    return -span / (float)(sampleCount - 1);
}

/* Retail receives the signed fixed-point word in the raw f12 lane, converts it
 * with cvt.s.w, seeds ACC to -127, then uses madd.s with 2^-23. */
float func_00451C48(int rawFixedWordFromF12)
{
    return (float)rawFixedWordFromF12 * 0.00000011920928955078125f - 127.0f;
}

void func_00483068(unsigned char *record, int enabled)
{
    unsigned int flags = record[0xBE];
    if (enabled != 0)
        flags |= 4;
    else
        flags &= 0xFB;
    record[0xBE] = (unsigned char)flags;
}
