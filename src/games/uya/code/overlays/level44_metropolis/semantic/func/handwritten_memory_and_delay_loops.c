/* Hand-written memory primitives and fixed delay loops
 * (Task 13, semantic reconstruction -- not linked). */
#include "uya_overlay_types.h"

typedef struct FuncRawQword {
    unsigned char lane[16];
} FuncRawQword;

/* fastBusyWait_Metropolis  10 instructions
 * contract : consume one delay-loop pass for each positive two-count step
 * confidence: high
 * matchable: NO -- hand-written trapping addi and six scheduled nops
 * risks    : timing is platform/compiler dependent in semantic C
 *
 * ## DECREMENTS BY TWO AFTER EACH FIXED NOP-LIKE DELAY BODY
 */
void fastBusyWait_Metropolis(int count)
{
    volatile int remaining = count;
    do {
        remaining -= 2;
    } while (remaining > 0);
}

/* memFill32_Metropolis  10 instructions
 * contract : fill ceil(max(size,1)/4) words, always writing at least one
 * confidence: high
 * matchable: NO -- hand-written trapping pointer/count updates
 * risks    : destination alignment and capacity are trusted
 *
 * ## FILLS WORDS IN A DO-WHILE LOOP WITH A MANDATORY FIRST STORE
 */
void memFill32_Metropolis(void *dst, unsigned int value, int size)
{
    unsigned int *cursor = (unsigned int *)dst;
    do {
        *cursor++ = value;
        size -= 4;
    } while (size > 0);
}

/* memClearBlock16_Metropolis  10 instructions
 * contract : clear ceil(max(size,1)/16) qwords, always clearing at least one
 * confidence: high
 * matchable: NO -- hand-written trapping updates and aligned R5900 sq
 * risks    : destination must be qword-aligned in retail
 *
 * ## CLEARS QWORDS IN A DO-WHILE LOOP WITH A MANDATORY FIRST STORE
 */
void memClearBlock16_Metropolis(void *dst, int size)
{
    FuncRawQword *cursor = (FuncRawQword *)dst;
    FuncRawQword zero = {{0}};
    do {
        *cursor++ = zero;
        size -= 16;
    } while (size > 0);
}

/* memCopyBlock16_Metropolis  10 instructions
 * contract : copy ceil(max(size,1)/16) qwords, always copying at least one
 * confidence: high
 * matchable: NO -- hand-written trapping updates and aligned R5900 lq/sq
 * risks    : both pointers must be qword-aligned; overlapping behavior is forward-copy
 *
 * ## COPIES QWORDS FORWARD WITH A MANDATORY FIRST TRANSFER
 */
void memCopyBlock16_Metropolis(void *dst, const void *src, int size)
{
    FuncRawQword *out = (FuncRawQword *)dst;
    const FuncRawQword *in = (const FuncRawQword *)src;
    do {
        *out++ = *in++;
        size -= 16;
    } while (size > 0);
}

/* delayLoop255Iterations_Metropolis  10 instructions
 * contract : execute the fixed delay body 255 times
 * confidence: high
 * matchable: NO -- the observable contract is instruction timing
 * risks    : semantic C preserves iteration count, not retail cycle count
 *
 * ## RUNS A FIXED 255-ITERATION BUSY-WAIT
 */
void delayLoop255Iterations_Metropolis(void)
{
    volatile int remaining;
    for (remaining = 255; remaining > 0; --remaining) {
    }
}
