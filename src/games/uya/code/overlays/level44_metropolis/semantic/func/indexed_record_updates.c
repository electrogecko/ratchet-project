/* Unnamed indexed 0x460-byte record updates
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char D_24A040[];

void func_0042F090(int index, int value)
{
    unsigned char *record = D_24A040 + index * 0x460;
    unsigned char *object = *(unsigned char **)(record + 0x50);
    if (*(short *)(object + 0x86) == 0) {
        unsigned char *child = *(unsigned char **)(object + 0x70);
        *(int *)(child + 0x258) = value;
    }
}

void func_0043A450(int index)
{
    unsigned char *record = D_24A040 + index * 0x460;
    unsigned char *object = *(unsigned char **)(record + 0x124);
    if (object != 0) {
        unsigned char *classRecord = *(unsigned char **)(object + 0x24);
        *(int *)(object + 0x98) = *(int *)(classRecord + 0x10);
    }
}
