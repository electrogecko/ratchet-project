/* Unnamed small record initialization and conditional-store helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct FuncRecordQword128 {
    unsigned long long lo;
    unsigned long long hi;
} FuncRecordQword128;

void func_00476400(unsigned char *record, int value10, int value14,
    float value1C)
{
    *(int *)(record + 0x10) = value10;
    *(FuncRecordQword128 *)(record + 0x00) = (FuncRecordQword128){0, 0};
    *(int *)(record + 0x14) = value14;
    *(float *)(record + 0x1C) = value1C;
    *(int *)(record + 0x20) = 0;
}

void func_00486038(int value, int *destinationOrNull)
{
    if (destinationOrNull != 0)
        *destinationOrNull = value;
}

void func_00487B30(int value, unsigned char *destinationOrNull)
{
    if (destinationOrNull != 0)
        *(int *)(destinationOrNull + 0x14) = value;
}

/* func_004E4FF8  6 instructions
 * contract : (record) -> void; copies the +0xa0 vector to +0x1dc0 and sets two state words to one
 * confidence: exact -- lq/sq offsets and store order are proven
 * matchable: NO -- retail uses R5900 128-bit integer lq/sq
 */
void func_004E4FF8(unsigned char *record)
{
    FuncRecordQword128 value = *(FuncRecordQword128 *)(record + 0xA0);
    *(int *)(record + 0x234C) = 1;
    *(FuncRecordQword128 *)(record + 0x1DC0) = value;
    *(int *)(record + 0x2348) = 1;
}
