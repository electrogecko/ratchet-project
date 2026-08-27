/* Unnamed checksum, predicates, and small initializers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char *D_001D7340;

/* func_00452478  12 instructions
 * contract : (bytes,length) -> int; sums byte pairs until signed length-2 is nonpositive
 * confidence: exact -- unconditional first pair, two-byte stride, branch test, and delay add are proven
 * matchable: NO -- retail uses handwritten trapping add/addi instructions
 * hazard: always reads a two-byte pair and rounds odd lengths up, so zero, negative, or odd lengths read beyond the nominal range; a sufficiently large sum can also trap on signed overflow
 * reach: callers and their length constraints have not yet been audited; reach remains unproven
 */
int func_00452478(const unsigned char *bytes, int length)
{
    int sum = 0;
    do {
        unsigned int first = bytes[0];
        unsigned int second = bytes[1];
        bytes += 2;
        sum += (int)first;
        length -= 2;
        sum += (int)second;
    } while (length > 0);
    return sum;
}

void func_004690A8(unsigned int index)
{
    if (index < 3) {
        unsigned char *record = D_001D7340 + 0x20000 + index * 8;
        *(int *)(record + 0x4DE0) = 0;
        *(int *)(record + 0x4DE4) = 0;
    }
}

int func_0046AE50(const unsigned char *record, int relativeBase)
{
    unsigned char *classRecord = *(unsigned char * const *)(record + 0x24);
    int slot = *(const short *)(classRecord + 0x2E);
    if (slot == 0)
        return 0;
    return *(unsigned char *)(classRecord + relativeBase + slot * 0x10 + 1) != 0xFF;
}

void func_004878E8(int enabled, unsigned char *recordOrNull)
{
    if (recordOrNull != 0 && enabled != 0 &&
            *(short *)(recordOrNull + 0x0A) == 2)
        *(short *)(recordOrNull + 0x0A) = 3;
}

void func_00537FB0(unsigned char *record, int value)
{
    int i;
    *(int *)(record + 0x368) = value;
    for (i = 0; i < 10; ++i)
        record[0x312 - i * 0x50] = 0xFF;
    *(short *)(record + 0x36C) = 0;
}
