/* Unnamed bitfield, font-wrapper, and state helpers
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char D_25BA00[];
extern unsigned char D_1A4560[];
extern int D_001D4CE8;

extern void vaFontPrintWindowFunc_Metropolis(float x, float scale,
    unsigned int color, const void *text, int length, int alignMode,
    int flags, float lineHeight, float clip);

/* func_00445E28  11 instructions
 * contract : () -> int; returns -1 for a negative source, otherwise bits 5-6
 * confidence: exact -- source word, signed branch, mask, and shift are proven
 * matchable: NO -- retail body explicitly uses handwritten trapping addi encodings
 */
int func_00445E28(void)
{
    int value = *(int *)(D_25BA00 + 0x1C);
    return value < 0 ? -1 : (value & 0x60) >> 5;
}

void func_00456808(unsigned int color, const void *text, int length,
    int alignMode, float lineHeight, float clip)
{
    vaFontPrintWindowFunc_Metropolis(1.0f, 1.0f, color, text, length,
        alignMode, (int)0x80000000U, lineHeight, clip);
}

void func_00465890(void)
{
    *(int *)(D_1A4560 + 0x10) = 0;
    if (*(int *)(D_1A4560 + 0x164) < 0) {
        *(int *)(D_1A4560 + 0x168) = 0;
        *(int *)(D_1A4560 + 0x164) = 3;
    }
    D_001D4CE8 = 10;
}

void func_004C6128(unsigned char *record, int x, int y)
{
    float *pair = *(float **)(record + 0x28);
    pair[0] = (float)x;
    pair[1] = (float)y;
}
