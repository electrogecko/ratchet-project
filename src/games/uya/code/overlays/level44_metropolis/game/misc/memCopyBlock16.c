// shelf-compile-profile: g8_opt_stack_nosched12_nodelay_ps2eeas

#include "metropolis_quadword.h"

/* The retail loop always copies at least one aligned 16-byte block. */

void memCopyBlock16_Metropolis(void *destination, const void *source, int count)
{
    register UyaQuadword *out __asm__("$4") = destination;
    register const UyaQuadword *src __asm__("$5") = source;
    register int bytes __asm__("$6") = count;

    do {
        register UyaQuadword value __asm__("$3") = *src;

        __asm__ ("addi %0,%0,16" : "+r"(src));
        __asm__ ("addi %0,%0,16" : "+r"(out));
        __asm__ ("addi %0,%0,-16" : "+r"(bytes));
        out[-1] = value;
        __asm__ (".p2align 3" : "+r"(bytes) : : "memory");
    } while (bytes > 0);
}
