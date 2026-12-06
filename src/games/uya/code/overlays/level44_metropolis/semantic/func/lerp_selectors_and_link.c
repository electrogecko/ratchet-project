/* Unnamed lerp, fallback selectors, and linked-record insertion
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

float func_004363D0(float from, float to, float fraction)
{
    return from * (1.0f - fraction) + to * fraction;
}

int func_004A03E8(const unsigned char *record)
{
    int preferred = *(const int *)(record + 0x10);
    return preferred != 0 ? preferred : *(const int *)(record + 0x0C);
}

int func_004A0588(const unsigned char *record)
{
    int preferred = *(const int *)(record + 0x10);
    return preferred != 0 ? preferred : *(const int *)(record + 0x0C);
}

int func_004DFAC8(unsigned char *owner, int *record)
{
    int count;
    *record = *(int *)(owner + 0x18);
    *(int **)(owner + 0x18) = record;
    count = *(int *)(owner + 0x14) - 1;
    *(int *)(owner + 0x14) = count;
    return count;
}
