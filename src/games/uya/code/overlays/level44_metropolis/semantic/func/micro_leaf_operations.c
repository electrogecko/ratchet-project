/* Unnamed two- and three-instruction micro-leaves
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct FuncQword128 {
    unsigned long long lo;
    unsigned long long hi;
} FuncQword128;

int func_004E1D40(void)
{
    return 0;
}

int func_004E1D58(void)
{
    return 0;
}

int func_00483088(const unsigned char *record)
{
    return record[0xBE] & 4;
}

/* func_004C4038  3 instructions
 * contract : (dst,src) -> void; copies one complete aligned 128-bit value
 * confidence: exact -- lq source and sq return-delay destination are proven
 * matchable: NO -- retail uses R5900 128-bit integer lq/sq
 */
void func_004C4038(FuncQword128 *dst, const FuncQword128 *src)
{
    FuncQword128 value = *src;
    *dst = value;
}

int func_004C8528(unsigned char *record, int value)
{
    unsigned int old = record[0x28];
    record[0x28] = (unsigned char)value;
    return (int)old;
}
