// shelf-compile-profile: g8_opt_stack_nosched12_ps2eeas

#include "metropolis_quadword.h"

/* Despite the historical symbol name, this combines two inputs with OR and advances forward. */

void memCopyReverseBlock16_Metropolis(void *destination, const void *left, const void *right, int count)
{
    register UyaQuadword *out __asm__("$4") = destination;
    register const UyaQuadword *a __asm__("$5") = left;
    register const UyaQuadword *b __asm__("$6") = right;
    register int bytes __asm__("$7") = count;

    do {
        register UyaQuadword x __asm__("$2") = *a;
        register UyaQuadword y __asm__("$3");

        __asm__ ("addi %0,%0,16" : "+r"(a));
        y = *b;
        __asm__ ("addi %0,%0,16" : "+r"(b));
        __asm__ ("addi %0,%0,16" : "+r"(out));
        __asm__ ("addi %0,%0,-16" : "+r"(bytes));
        x = __builtin_por(x, y);
        /* The original transfer targets the hardwired vf0 register. */
        __asm__ volatile ("qmtc2 $0,vf0");
        out[-1] = x;
    } while (bytes > 0);
}
