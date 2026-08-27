/* Unnamed small initializers and a fault-preserving 128-bit probe
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct FuncProbe128 {
    unsigned long long lo;
    unsigned long long hi;
} FuncProbe128;

extern int D_001A4570;
extern int D_001D4CE8;

/* func_003E7550  5 instructions
 * contract : (src) -> void; reads one aligned 128-bit value and writes it to a transient stack slot
 * confidence: exact -- balanced 0x10-byte frame and lq/sq addresses are proven
 * matchable: NO -- retail uses R5900 128-bit integer lq/sq
 */
void func_003E7550(const FuncProbe128 *src)
{
    volatile FuncProbe128 probe = *src;
    (void)probe;
}

void func_00410030(unsigned char *record, int value)
{
    unsigned char *child = *(unsigned char **)(record + 0x68);
    *(short *)(child + 0x0E) = (short)value;
    *(short *)(child + 0x0C) = 4;
}

void func_004655E0(void)
{
    D_001A4570 = 0;
    D_001D4CE8 = 4;
}

/* The fifth integer lane is live in t0. */
void func_004AC9F8(unsigned char *record, int value8C, int value90,
    int value94, int value98)
{
    *(int *)(record + 0x98) = value98;
    *(int *)(record + 0x8C) = value8C;
    *(int *)(record + 0x90) = value90;
    *(int *)(record + 0x94) = value94;
}

void func_004C84E8(unsigned char *record)
{
    volatile float previous = *(float *)(record + 0x18);
    (void)previous;
    record[0x28] = 1;
    *(int *)(record + 0x18) = 0;
}
