/* shelf-compile-profile: o1 */
#include "uya_overlay_types.h"

void func_004AC9F8(unsigned char *record, int value8C, int value90,
    int value94, int value98)
{
    *(int *)(record + 0x98) = value98;
    *(int *)(record + 0x8C) = value8C;
    *(int *)(record + 0x90) = value90;
    *(int *)(record + 0x94) = value94;
}
