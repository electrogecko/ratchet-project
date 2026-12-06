#include "uya_overlay_types.h"

void func_004C8520(unsigned char *record, int value)
{
    *(int *)(record + 0x80) = value;
}

#include "uya_overlay_types.h"

int func_004C8528(unsigned char *record, int value)
{
    unsigned int old = record[0x28];
    record[0x28] = (unsigned char)value;
    return (int)old;
}
