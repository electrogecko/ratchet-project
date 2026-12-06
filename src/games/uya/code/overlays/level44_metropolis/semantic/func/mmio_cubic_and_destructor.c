/* Unnamed MMIO fatal check, cubic interpolation, and destructor wrapper
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

extern unsigned char D_245D90[];
extern void func_0(void);
extern void cppOperatorDeleteNoop_Metropolis(void *object);

/* func_00469800  14 instructions
 * contract : () -> void; returns when MMIO bit 0x100 is clear, otherwise tail-jumps to func_0
 * confidence: exact -- absolute status address, mask, nop schedule, and zero target are proven
 * matchable: NO -- volatile C cannot encode the fixed MMIO schedule and absolute tail jump
 * hazard: status bit 0x100 transfers control to address-zero symbol func_0 rather than returning
 * reach: depends on external hardware state and remains unproven
 */
void func_00469800(void)
{
    volatile unsigned int *status = (volatile unsigned int *)0x1000D400;
    if ((*status & 0x100) != 0)
        func_0();
}

float func_00475208(float f12, float f13, float f14, float f15, float f16)
{
    float f1 = f12 - f13;
    float f0 = f15 - f14;
    float f3 = f16 * f16;
    f14 = f14 - f12;
    f0 = f0 - f1;
    {
        float f2 = f3 * f16;
        f14 = f14 * f16;
        f1 = f1 - f0;
        f0 = f0 * f2;
        f1 = f1 * f3;
    }
    f0 = f0 + f1;
    f0 = f0 + f14;
    return f0 + f13;
}

void func_004DC900(unsigned char *object, int flags, float valueF13)
{
    *(float *)(object + 0x00) = valueF13;
    *(unsigned char **)(object + 0x08) = D_245D90;
    if ((flags & 1) != 0)
        cppOperatorDeleteNoop_Metropolis(object);
}
