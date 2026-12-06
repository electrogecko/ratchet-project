#include "uya_overlay_types.h"

void func_004C6220(unsigned char *record, int value)
{
    *(int *)(record + 0x3C) = value;
}

#include "uya_overlay_types.h"

void func_004C6228(unsigned char *record, int value)
{
    *(int *)(record + 0x38) = value;
}
