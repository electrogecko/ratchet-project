// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_quadword.h"

/* Return 1 if already zero, 2 on expiration, or 0 while counting down. */

int vaFastDecTimeShort_Metropolis(short *timer)
{
    register UyaQuadword ticks __asm__("$1");
    register UyaQuadword result __asm__("$2");
    register int value __asm__("$1");
    register int status __asm__("$2");

    __asm__ ("lh %0,%1" : "=r"(ticks) : "m"(*timer));
    __asm__ ("addi %0,$0,1" : "=r"(result));

    if ((long)ticks != 0) {
        /* Clamp before decrementing so even a negative timer expires at zero. */
        ticks = __builtin_pmaxw(ticks, result);
        __asm__ ("addi %0,%1,-1" : "=r"(value) : "r"(ticks));
        __asm__ ("addi %0,$0,0" : "=r"(result));
        *timer = value;
        if (value <= 0) {
            __asm__ ("addi %0,$0,2" : "=r"(result));
            __asm__ (".p2align 3" : "+r"(result));
        }
    }
    /* Expose the low word of the packed result register to the caller. */
    __asm__ ("" : "=r"(status) : "0"(result));
    return status;
}
