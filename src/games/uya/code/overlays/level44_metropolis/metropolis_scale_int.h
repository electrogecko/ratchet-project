#ifndef UYA_METROPOLIS_SCALE_INT_H
#define UYA_METROPOLIS_SCALE_INT_H

/* The EE accumulator supplies 0.25 + 0.25 before the scaled integer.
 * Keep the console's conversion to a word for negative values too. */
static inline int scaleToWord(int value, const float *factor)
{
    register unsigned int biasBits __asm__("$1") = 0x3E800000u;
    register float scale __asm__("$f2") = *factor;
    register float scaled __asm__("$f1");
    register float quarter __asm__("$f3");
    int result;

    __asm__ ("mtc1 %1,%0" : "=f"(scaled) : "r"(value));
    __asm__ ("mtc1 %1,%0" : "=f"(quarter) : "r"(biasBits));
    __asm__ ("cvt.s.w %0,%0" : "+f"(scaled));
    __asm__ ("adda.s %2,%2\n\t"
             "madd.s %0,%0,%1" : "+f"(scaled) : "f"(scale), "f"(quarter));
    __asm__ ("cvt.w.s %0,%0" : "+f"(scaled));
    __asm__ ("mfc1 %0,%1" : "=r"(result) : "f"(scaled));
    return result;
}

#endif
