/* Unnamed bulk child-state and layout helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

void func_003E6880(unsigned char *owner, int value)
{
    unsigned char *group = *(unsigned char **)(owner + 0x68);
    int count = *(int *)(group + 0x2FC);
    int i;
    for (i = 0; i < count; ++i) {
        unsigned char *entry = *(unsigned char **)(group + 0x310 + i * 4);
        unsigned char *child = *(unsigned char **)(entry + 0x68);
        child[0x33E] = 1;
        *(int *)(child + 0x26C) = value;
    }
}

void func_004B7F80(int value, unsigned char *recordOrNull)
{
    if (recordOrNull == 0)
        return;
    *(int *)(recordOrNull + 0x00) = value;
    if (value == 0) {
        recordOrNull[0x10] = 0;
        *(int *)(recordOrNull + 0x1C) = 0;
        *(int *)(recordOrNull + 0x40) = 0;
    } else if (recordOrNull[0x10] == 1) {
        recordOrNull[0x10] = 2;
    }
}

void func_004DD810(unsigned char *dst, const float *corners, float valueF12)
{
    *(float *)(dst + 0x48) = valueF12;
    *(float *)(dst + 0x10) = corners[0] + (corners[2] - corners[0]) * 0.5f;
    *(float *)(dst + 0x14) = corners[1] + (corners[3] - corners[1]) * 0.5f;
}
