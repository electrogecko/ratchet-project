// shelf-compile-profile: g8_opt_stack_nosched12_nodelay_storeloop_ps2eeas

#include "metropolis_quadword.h"

/* The first store is unconditional. A partial final unit is written in full. */

void memClearBlock16_Metropolis(UyaQuadword *out, int bytes)
{
    do {
        clearQuadword(out);
        __asm__ ("addi %0,%0,-16" : "+r"(bytes));
        __asm__ ("addi %0,%0,16" : "+r"(out));
        if (bytes <= 0)
            break;

        clearQuadword(out);
        __asm__ ("addi %0,%0,-16" : "+r"(bytes));
        __asm__ ("addi %0,%0,16" : "+r"(out));
    } while (bytes > 0);
}
