/* Unnamed two-instruction record setters
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

void func_004C6220(unsigned char *record, int value)
{
    *(int *)(record + 0x3C) = value;
}

void func_004C6228(unsigned char *record, int value)
{
    *(int *)(record + 0x38) = value;
}

void func_004C84D8(unsigned char *record, int value)
{
    *(int *)(record + 0x2C) = value;
}

void func_004C8520(unsigned char *record, int value)
{
    *(int *)(record + 0x80) = value;
}

void func_004C8588(unsigned char *record, int value)
{
    *(int *)(record + 0x84) = value;
}

void func_004C85D0(unsigned char *record, int value)
{
    *(int *)(record + 0x20) = value;
}

/* The value is the independent f12 lane, not an integer register bit pattern. */
void func_004C85D8(unsigned char *record, float value)
{
    *(float *)(record + 0x24) = value;
}
